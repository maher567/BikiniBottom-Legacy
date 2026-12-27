# Phase 2: prototype status (not final submission)

| Assignment requirement | Current state |
|---|---|
| Four distinct regions in a shared world | Initial layout rendered |
| Residential interior | Enclosed procedural pineapple with sliding door, furnished living/sleeping/kitchen corners, windows, lamp and TV toggle; additional homes remain exterior-only |
| Krusty Krab interior | Tables, counter, basic kitchen shapes and animated door; roof intentionally incomplete for visibility |
| Amusement park and coral | Animated Ferris wheel/carousel and coral; ticket booth interior still missing |
| Harbor | Pier, three submarines, buoys, control office; actual vehicle steering and interior cabin missing |
| Rocket / sine wave | Trajectory implemented and logic tested; rendering smoke-tested |
| Terrain | Flat procedural sand, peripheral rocks; varied terrain and trenches pending |
| Free roam / orbit / driver's seat | First two implemented in app code; third is placeholder viewpoint; interactive runtime not tested |
| Transparency | Restaurant windows and bubbles; sorting and glass refinement pending |
| Mirrors / reflective surfaces | Pending |
| Collision | World boundary, restaurant wall/door and pineapple wall/door/furniture tests; other colliders pending |
| Interactions | Restaurant and pineapple doors, home lamp and TV, launch, secondary light and rides; runtime input tests pending |
| Lighting | Two directional fixed-function lights, fog and home point light; spotlights pending |
| Texture / modeling | Procedural sand and geometric objects; additional textures and detailing pending |
| OOP | Initial Scene class and State struct; separate zone classes planned |
| Display lists (optional) | One coral display list |
| Area-dependent audio (optional) | Pending |
| Final report / 5-minute demo / 10 screenshots | Pending; three actual preliminary screenshots in the original local archive |
| Disclosure | THIRD_PARTY_NOTICES.md; generated code not suitable for undisclosed submission |

## Verification log (local Phase 1)
- CMake configured with BB_BUILD_APP=OFF and built world_tests.
- CTest: 1/1 test suite passed (14 assertions in the test executable).
- g++ compiled the renderer and GLX smoke harness.
- Xvfb / Mesa llvmpipe OpenGL 4.5 compatibility context: 3 renders without GL errors. The source uses only legacy fixed-function operations.
- FreeGLUT headers and development packages absent in this runtime; application build and user interaction remain unverified. No Windows build claimed.

## Repository import
- Source and text documentation imported from v0.1. The three original PNG previews remain in the local ZIP archive, pending binary upload or regeneration.

## Next priorities
1. Polish pineapple interior and exterior; complete restaurant and remaining zone interiors.
2. Make actual vehicle driving and full collision system work. Separate the zones into OOP classes.
3. Add reflective surfaces, additional textures, point and spot lighting, varied terrain, complete decoration and visual polish.
4. Test the FreeGLUT app on Windows and record actual screenshots/demo. Confirm academic use and complete source/AI disclosures.

## V0.2 verification (Linux)
- Release CMake build with BB_BUILD_APP=OFF: 2/2 CTest suites, 14 existing assertions and 18 new home checks passed. Existing assertions remain active in Release.
- GLX / Mesa 4.5 compatibility renderer compiled and rendered five views without GL errors, including entrance and home interior.
- Interactive FreeGLUT / Windows remains untested; binary previews not yet uploaded.
- Home layout and render implementation are educational AI-assisted contributions; instructor approval and student-authored design remain required.
