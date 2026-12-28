[CmdletBinding()]
param(
    [string]$EvidenceZip,
    [string]$EvidenceDirectory,
    [string]$OutputDirectory = [Environment]::GetFolderPath('Desktop'),
    [string]$BuildDirectory = 'build-win',
    [switch]$NoBuild,
    [switch]$AllowMissingEvidence
)
$ErrorActionPreference = 'Stop'
function Check-Native($Name) {
    if ($LASTEXITCODE -ne 0) { throw "$Name failed (exit $LASTEXITCODE)." }
}
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
Push-Location $root
$work = Join-Path ([IO.Path]::GetTempPath()) ('BikiniBottom-delivery-' + [Guid]::NewGuid().ToString('N'))
try {
    $sha = (git rev-parse HEAD).Trim()
    Check-Native 'git rev-parse'
    $changes = git status --porcelain --untracked-files=no
    Check-Native 'git status'
    if ($changes) { throw 'Commit or discard tracked changes first: the ZIP exports the committed source.' }
    if (-not $OutputDirectory) { $OutputDirectory = $root }
    New-Item -ItemType Directory -Force $OutputDirectory | Out-Null
    $OutputDirectory = (Resolve-Path $OutputDirectory).Path
    $build = [IO.Path]::GetFullPath((Join-Path $root $BuildDirectory))
    if (-not $NoBuild) {
        if (-not (Test-Path (Join-Path $build 'CMakeCache.txt'))) {
            if (-not $env:VCPKG_ROOT) { $env:VCPKG_ROOT = Join-Path $HOME 'vcpkg' }
            $tc = Join-Path $env:VCPKG_ROOT 'scripts/buildsystems/vcpkg.cmake'
            if (-not (Test-Path $tc)) { throw "Missing vcpkg toolchain: $tc" }
            cmake -S . -B $build -A x64 -DBB_BUILD_APP=ON "-DCMAKE_TOOLCHAIN_FILE=$tc"
            Check-Native 'CMake configure'
        }
        cmake --build $build --config Release
        Check-Native 'CMake build'
        ctest --test-dir $build -C Release --output-on-failure
        Check-Native 'CTest'
    }
    $release = Join-Path $build 'Release'
    $exe = Join-Path $release 'BikiniBottom.exe'
    if (-not (Test-Path $exe)) { throw "Executable not found: $exe" }
    & $exe --check-controls
    Check-Native 'Control checks'
    New-Item -ItemType Directory -Force $work | Out-Null
    $stage = Join-Path $work 'BikiniBottom-V1.0'
    $sourceZip = Join-Path $work 'source.zip'
    git archive --format=zip -o $sourceZip HEAD
    Check-Native 'git archive'
    Expand-Archive -LiteralPath $sourceZip -DestinationPath $stage
    $runtime = Join-Path $stage 'Run'
    New-Item -ItemType Directory -Force $runtime | Out-Null
    Copy-Item -LiteralPath $exe -Destination $runtime
    Get-ChildItem -LiteralPath $release -Filter '*.dll' -File | Copy-Item -Destination $runtime
    # vcpkg app-local deployment normally copies freeglut and other non-system DLLs.
    if (-not (Get-ChildItem $runtime -Filter '*glut*.dll' -File)) {
        throw 'FreeGLUT runtime DLL missing. Check vcpkg app-local deployment in build-win/Release.'
    }
    $licenses = Join-Path $stage 'licenses'
    New-Item -ItemType Directory -Force $licenses | Out-Null
    # Copy dependency notices from the same vcpkg installation used by the build.
    $cache = Join-Path $build 'CMakeCache.txt'
    $installed = $null
    if (Test-Path $cache) {
        $entry = Get-Content $cache | Where-Object { $_ -match '^VCPKG_INSTALLED_DIR:[^=]+=' } | Select-Object -First 1
        if ($entry) { $installed = ($entry -split '=', 2)[1] }
    }
    if (-not $installed) {
        $vcpkgRoot = $env:VCPKG_ROOT
        if (-not $vcpkgRoot) { $vcpkgRoot = $env:VCPKG_INSTALLATION_ROOT }
        if (-not $vcpkgRoot) { $vcpkgRoot = Join-Path $HOME 'vcpkg' }
        $installed = Join-Path $vcpkgRoot 'installed'
    }
    $share = Join-Path $installed 'x64-windows/share'
    $bin = Join-Path $installed 'x64-windows/bin'
    if (Test-Path $share) {
        Get-ChildItem $share -Directory | ForEach-Object {
            $notice = Join-Path $_.FullName 'copyright'
            if (Test-Path $notice) { Copy-Item $notice (Join-Path $licenses ($_.Name + '.txt')) }
        }
    }
    if (-not (Test-Path (Join-Path $licenses 'freeglut.txt'))) {
        throw 'FreeGLUT copyright file not found. Set VCPKG_ROOT to the installation used for this build.'
    }
    # Keep compiler/runtime prerequisites explicit; never copy arbitrary System32 DLLs.
    @'
Windows x64: if Windows reports MSVCP140.dll/VCRUNTIME140.dll missing,
install Microsoft Visual C++ Redistributable (x64) from the official Microsoft link:
https://aka.ms/vc14/vc_redist.x64.exe
OpenGL/GLU and WinMM are Windows system components. Update graphics drivers if needed.
FreeGLUT notices are in licenses/. Visual Studio and CMake are not required to run the prebuilt EXE.
'@ | Set-Content -Encoding UTF8 (Join-Path $stage 'WINDOWS_RUNTIME.txt')
    if (-not $EvidenceDirectory -and -not $EvidenceZip) {
        $defaultZip = Join-Path $HOME 'Downloads/v1-current-evidence.zip'
        if (Test-Path $defaultZip) { $EvidenceZip = $defaultZip }
    }
    if ($EvidenceZip) {
        $EvidenceDirectory = Join-Path $work 'evidence'
        Expand-Archive -LiteralPath $EvidenceZip -DestinationPath $EvidenceDirectory
    }
    if ($EvidenceDirectory) {
        $ev = (Resolve-Path $EvidenceDirectory).Path
        $pdf = Join-Path $ev 'docs/FINAL_REPORT_AR.pdf'
        $shots = Join-Path $ev 'screenshots/final'
        if (-not (Test-Path $pdf) -or -not (Test-Path $shots)) { throw 'Evidence must contain docs/FINAL_REPORT_AR.pdf and screenshots/final/.' }
        $count = @(Get-ChildItem $shots -Filter '*.jpg' -File).Count
        if ($count -lt 10) { throw "Evidence has only $count screenshots." }
        $proof = Join-Path $shots 'SOURCE_COMMIT.txt'
        if (-not (Test-Path $proof)) { throw 'Evidence source commit missing.' }
        $evidenceSha = (Get-Content $proof -Raw).Trim()
        if ($evidenceSha -ne $sha) { throw "Evidence is from $evidenceSha but source is $sha. Download matching Actions artifact." }
        Copy-Item $pdf (Join-Path $stage 'docs/FINAL_REPORT_AR.pdf') -Force
        New-Item -ItemType Directory -Force (Join-Path $stage 'screenshots') | Out-Null
        Copy-Item -LiteralPath $shots -Destination (Join-Path $stage 'screenshots') -Recurse -Force
    } elseif (-not $AllowMissingEvidence) {
        throw 'Download v1-current-evidence.zip from the matching GitHub Actions run (or pass -EvidenceZip). It contains the Arabic PDF and screenshots.'
    } else {
        Write-Warning 'Incomplete evidence package: only the checked-in technical PDF is included.'
    }
    @'
@echo off
cd /d "%~dp0Run"
BikiniBottom.exe
if errorlevel 1 pause
'@ | Set-Content -Encoding Ascii (Join-Path $stage 'START.cmd')
    @"
Source commit: $sha
Built runtime: Windows x64 Release
Evidence included: $([bool]$EvidenceDirectory)
Run START.cmd or Run\BikiniBottom.exe after extracting the entire ZIP.
Actual student contribution record, instructor approval and real demo video must be completed separately.
"@ | Set-Content -Encoding UTF8 (Join-Path $stage 'PACKAGE_INFO.txt')
    $zip = Join-Path $OutputDirectory ("BikiniBottom-V1.0-" + $sha.Substring(0,8) + '.zip')
    if (Test-Path $zip) { throw "ZIP already exists: $zip. Move or rename it before exporting again." }
    Compress-Archive -LiteralPath $stage -DestinationPath $zip -CompressionLevel Optimal
    Write-Host "Delivery ZIP: $zip"
    Get-FileHash -Algorithm SHA256 $zip | Format-List
} finally {
    Pop-Location
    if (Test-Path $work) { Remove-Item -LiteralPath $work -Recurse -Force }
}
