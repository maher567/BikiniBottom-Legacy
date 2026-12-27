param([switch]$SkipGraphics)
$ErrorActionPreference = 'Stop'
function Invoke-Step([scriptblock]$Step) {
    & $Step
    if ($LASTEXITCODE -ne 0) { throw "Native command failed: $LASTEXITCODE" }
}
Push-Location (Split-Path -Parent $PSScriptRoot)
try {
    if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) { throw 'CMake is missing from PATH.' }
    if (-not (Test-Path 'build-win/CMakeCache.txt')) {
        if (-not $env:VCPKG_ROOT) { $env:VCPKG_ROOT = "$HOME\vcpkg" }
        $toolchain = "$env:VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake"
        if (-not (Test-Path $toolchain)) { throw "Missing toolchain: $toolchain" }
        Invoke-Step { cmake -S . -B build-win -A x64 -DBB_BUILD_APP=ON "-DCMAKE_TOOLCHAIN_FILE=$toolchain" }
    }
    Invoke-Step { cmake --build build-win --config Release }
    Invoke-Step { ctest --test-dir build-win -C Release --output-on-failure }
    $app = '.\build-win\Release\BikiniBottom.exe'
    Invoke-Step { & $app --check-controls }
    if (-not $SkipGraphics) { Invoke-Step { & $app --smoke } }
    Write-Host 'Automated checks completed. Manual keyboard, mouse and audio test still required.'
} finally { Pop-Location }
