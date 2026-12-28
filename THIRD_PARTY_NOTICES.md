# Source and AI disclosures

- The C++ source, procedural texture, project structure, initial scene geometry, tests, and documentation in this initial version were generated with ChatGPT assistance. The screenshots are actual output from the renderer, not AI-generated concept images.
- No code was copied directly from the previously discussed public GitHub projects; they remain study references only. No complete ready-made buildings or models were imported.
- External runtime/build dependencies (not vendored here): OpenGL / GLU (system implementations), FreeGLUT (https://github.com/freeglut/freeglut; see the upstream license), CMake (https://cmake.org/). The Linux rendering harness also uses X11 and GLX. Preserve the relevant upstream notices if redistributing any dependency.
- Concept inspiration: cartoon underwater town shown on page 4 of the course assignment, including pineapple house and Krusty Krab. SpongeBob-related names and visual concepts belong to their respective rights holders; this is an educational prototype, not an official product.
- The academic assignment prohibits undisclosed ready-made, copied or AI-generated code, and requires students to design and implement the regions themselves. Disclose the AI assistance, ask the instructor whether this starter is permitted, and independently implement and understand the final required designs. Do not submit this prototype as original student work.

## V0.2
AI-assisted educational additions: pineapple geometry and interior layout, door animation and interaction, point light, television state, collision rules, tests and documentation. No external models or copied source introduced. Student-authored implementation and instructor acceptance are still necessary.

## V0.3
AI-assisted educational additions: procedural restaurant architecture, sign lettering, kitchen and dining geometry, interactive appliance and lighting states, collision footprints, tests and documentation. No external models or copied source introduced. Instructor acceptance and student-authored design remain required.

## V0.4
AI-assisted educational additions: procedural park paths, wheel, carousel, swing, booth geometry, animated flowers and jellyfish, door safety, ride phase state, collision footprints and tests. No external models or copied code introduced. Instructor approval and student-authored implementation remain necessary.

## V0.5
AI-assisted educational additions: harbor office, cockpit geometry, submarine movement, driver view, conservative collision rules, tests, and Windows instructions. No external models or copied code introduced. Instructor approval and student-authored implementation remain necessary.

## V0.6
AI-assisted educational additions: planar mirror using legacy stencil and clipping, cockpit glass, orbital camera controls, swept leaf collision and walking substeps, tests and documentation. No copied external code or imported models. Instructor approval and student-authored implementation remain necessary.

## V0.7
AI-assisted educational additions: procedural height field and ripple texture, footpaths, teapot landmark, seabed decorations and animated plants, fixed-function spotlight, tests and documentation. No external models or copied code introduced. Instructor approval and student-authored implementation remain necessary.

## V0.8
AI-assisted educational additions: original procedural ambient tones, zone selector and audio controller, Windows system audio integration, static display-list caching, visual regression and audio tests. No imported recordings or copied external code. Windows winmm is a system dependency. Instructor approval and student-authored implementation remain necessary.

## V0.9
AI-assisted educational additions: procedural backdrop, animated caustic approximation and contact patches, visual function checks and application smoke mode. No imported textures, models or copied source. Instructor approval and student-authored implementation remain necessary.

## V1.0-RC1
AI-assisted educational changes: controller, Windows input adapter, interaction fixes and tests, documentation and validation script. No external models or copied source added. Academic use requires instructor approval, accurate disclosure and student-authored design. Report draft is not an attestation of student authorship.

## V1.0-RC2
AI-assisted educational additions: rocket tracking and launch indicators, register counter and animated drawer, curtains, local point lights, patrol boat, driver mouse look, tests and assignment audit. No external models or copied source. These additions remain subject to instructor approval and student-authored design requirements.

## V1.0-RC3
AI-assisted educational additions: disk/AABB and height-overlap collision, door closing sweep, scenery colliders and floor sampling, eye-space sorted glass, expanded mirror geometry, procedural wood texture, lighting adjustments, tests and documentation. No copied external source or imported model or texture. Instructor approval and actual student-authored design remain necessary.

## V1.0-RC4
AI-assisted educational additions: procedural PCM mixer, state-driven sound events, WinMM waveOut streaming and diagnostic, terrain triangle interpolation, trench decoration and colliders, patrol collision guard and tests. No imported recordings or external models. WinMM is a Windows system dependency. Student-authored design and instructor approval remain necessary.

## V1.0
AI-assisted changes: city-wide conservative flight volumes, external driver view, roof texture and facade/booth trim, flight tests, report and CI evidence scripts. No imported complete models or audio. The project remains an AI-assisted educational implementation; disclose it and complete actual student-authored work with instructor approval. The Ubuntu/Windows CI toolchain and Python report tools are build-time dependencies, not runtime game libraries.

## Delivery and code guide
Runtime dependencies: C++ standard library / MSVC runtime, FreeGLUT (window/input), OpenGL (fixed-function rendering), GLU (projection/view), and Windows WinMM (waveOut audio). CMake and vcpkg are build/dependency tools. Python/Pillow/Markdown/WeasyPrint are evidence/report tools. Dependency license notices from the actual vcpkg installation are included by the packaging script. Application-specific geometry, collision, controls, sound synthesis, tests, comments and documentation are AI-assisted; linking external libraries does not turn them into student-authored code. Do not remove or conceal disclosure. No claim is made that code was imported from unrelated GitHub repositories.
