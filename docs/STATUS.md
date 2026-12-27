# Phase 5: prototype status (not final submission)

| Assignment requirement | Current state |
|---|---|
| Four distinct regions in a shared world | Initial layout rendered |
| Residential interior | Enclosed procedural pineapple with sliding door, furnished living/sleeping/kitchen corners, windows, lamp and TV toggle; additional homes remain exterior-only |
| Krusty Krab interior | Enclosed barrel roof, procedural sign, dining hall and plaza, service counter, kitchenette, animated refrigerator and interactive grill/register/light |
| Amusement park and coral | Ferris wheel with seats, fish carousel, swing, plank paths, animated coral flowers and jellyfish; enclosed ticket/control booth with sliding door, desk and screen; pause/resume preserves phase |
| Harbor | Pier, three submarines, buoys, control office; actual vehicle steering and interior cabin missing |
| Rocket / sine wave | Trajectory implemented and logic tested; rendering smoke-tested |
| Terrain | Flat procedural sand, peripheral rocks; varied terrain and trenches pending |
| Free roam / orbit / driver's seat | First two implemented in app code; third is placeholder viewpoint; interactive runtime not tested |
| Transparency | Restaurant windows and bubbles; sorting and glass refinement pending |
| Mirrors / reflective surfaces | Pending |
| Collision | World boundary, restaurant and pineapple wall/door/furniture tests, park ride zones and booth wall/door/desk; other colliders pending |
| Interactions | Restaurant and pineapple doors, restaurant light/grill/fridge/register, home lamp and TV, launch, secondary light and rides; runtime input tests pending |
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
1. Polish pineapple and restaurant visuals; polish park and complete harbor interiors.
2. Make actual vehicle driving and full collision system work. Separate the zones into OOP classes.
3. Add reflective surfaces, additional textures, point and spot lighting, varied terrain, complete decoration and visual polish.
4. Test the FreeGLUT app on Windows and record actual screenshots/demo. Confirm academic use and complete source/AI disclosures.

## V0.2 verification (Linux)
- Release CMake build with BB_BUILD_APP=OFF: 2/2 CTest suites, 14 existing assertions and 18 new home checks passed. Existing assertions remain active in Release.
- GLX / Mesa 4.5 compatibility renderer compiled and rendered five views without GL errors, including entrance and home interior.
- Interactive FreeGLUT / Windows remains untested; binary previews not yet uploaded.
- Home layout and render implementation are educational AI-assisted contributions; instructor approval and student-authored design remain required.

## V0.3 verification (Linux)
- Release CMake build with BB_BUILD_APP=OFF: 3/3 CTest suites passed (14 world assertions, 18 home checks, 21 restaurant checks).
- GLX / Mesa compatibility renderer: 10 views rendered without OpenGL errors, including restaurant entrance, dining hall, kitchen and wider exterior.
- FreeGLUT interactive runtime / Windows still not tested. Static collision footprints do not model the swept door or fridge door. Visual polish and other regions remain pending. Binary previews are not yet uploaded to GitHub.
- AI-assisted educational geometry, tests and code are disclosed in THIRD_PARTY_NOTICES.md.

## V0.4 verification (Linux)
- Release CMake with BB_BUILD_APP=OFF: 4/4 CTest suites passed (14 world assertions, 18 home checks, 21 restaurant checks, 19 park checks; 72 total).
- GLX / Mesa 4.5 compatibility (llvmpipe): 14 camera views rendered without OpenGL errors, including wheel, carousel, booth entrance and interior. Visual review identified a plant obscuring the booth entrance; removed it and repeated tests and rendering.
- Interactive FreeGLUT and Windows build remain untested (missing development headers locally). Binary screenshots remain local. Ride passenger view, exact moving-geometry collision, and decorative collision are not implemented; ride footprint collision is conservative. No claim of final visual quality or submission readiness.

## V0.5 verification (Linux)
- Harbor: yellow submarine now has throttle, reverse, steering, rise/dive, speed and propeller state, bounded navigation and conservative collision with the pier and two other vessels. Driver camera follows submarine position and heading; cockpit has procedural instrument panel and steering wheel. Furnished dock office and approximate office wall/desk collision added.
- Release CMake with BB_BUILD_APP=OFF: 5/5 CTest suites passed (87 total checks, including 15 harbor checks).
- GLX / Mesa 4.5 compatibility llvmpipe: 18 views rendered without OpenGL errors, including dock office, harbor and cockpit before/after movement. Visual review performed; previews remain local.
- FreeGLUT interactive input and Windows build remain untested. Cockpit front viewing aperture is open, not glazed; navigation colliders ignore altitude and do not cover all props. Office entrance has no movable door. Visual polish remains pending. This is not a final submission.
