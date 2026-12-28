# V1.0: technical release and acceptance status

| Assignment requirement | Current state |
|---|---|
| Four distinct regions in a shared world | Initial layout rendered |
| Residential interior | Enclosed procedural pineapple with sliding door, furnished living/sleeping/kitchen corners, windows, lamp and TV toggle; additional homes (stone, shell and new teapot) remain exterior-only |
| Krusty Krab interior | Enclosed barrel roof, procedural sign, dining hall and plaza, service counter, kitchenette, animated refrigerator and interactive grill/register/light |
| Amusement park and coral | Ferris wheel with seats, fish carousel, swing, plank paths, animated coral flowers and jellyfish; enclosed ticket/control booth with sliding door, desk and screen; pause/resume preserves phase |
| Harbor | Pier, three submarines, buoys, furnished office, navigable yellow submarine with interior cockpit |
| Rocket / sine wave | Trajectory implemented and logic tested; rendering smoke-tested |
| Terrain | Procedural height field with rolling perimeter and western trench; flat walkable plateau maintained; trench not traversable |
| Free roam / orbit / driver's seat | All three modes implemented, orbit elevation and zoom added; interactive FreeGLUT runtime not tested |
| Transparency | Restaurant/home/booth windows, bubbles and cockpit windshield; global transparency sorting pending |
| Mirrors / reflective surfaces | Planar stencil reflection of the pineapple furniture, floor and door, tested in GLX; full-room reflection and Windows verification pending |
| Collision | World boundary, restaurant and pineapple wall/door/furniture tests, park ride zones and booth wall/door/desk; other colliders pending |
| Interactions | Restaurant and pineapple doors, restaurant light/grill/fridge/register, home lamp and TV, launch, secondary light and rides; runtime input tests pending |
| Lighting | Directional, home/restaurant point and rocket-platform spot lighting; fog |
| Texture / modeling | Procedural rippled sand, curved paths and decorative geometry; more materials and visual polish pending |
| OOP | Initial Scene class and State struct; separate zone classes planned |
| Display lists (optional) | Active static ground and reef lists with immediate-mode fallback |
| Area-dependent audio (optional) | Five generated ambient loops, zone selection and mute implemented; Windows playback unverified |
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

## V0.6 verification (Linux)
- Release CMake build with BB_BUILD_APP=OFF: 6/6 CTest suites passed (103 total checks, including 16 new interaction checks).
- GLX / Mesa 4.5 compatibility (llvmpipe): 21 views rendered without OpenGL errors, including mirror enabled/disabled, windshield and adjusted orbit camera. Compared screenshots visually; reflected actual floor, door and furniture are visible.
- Added conservative swept rotating-door checks for restaurant and fridge, short walking substeps, additional exterior building/rocket platform/submarine footprints. Collision remains approximate and horizontal; decorative objects and complete moving geometry are not fully modeled.
- Mirror is restricted to home interior and selected geometry, with fallback surface when stencil unavailable. Cockpit glass is drawn after the environment. Global transparent sorting, lighting realism, visual polish, terrain, optional audio and interactive Windows validation remain pending. No final submission claimed.

## V0.7 verification (Linux)
- Release CMake build with BB_BUILD_APP=OFF: 7/7 CTest suites passed (114 total checks, 11 new terrain checks).
- GLX / Mesa 4.5 compatibility (llvmpipe): 24 views rendered with no OpenGL errors, including city overview, teapot and seabed perimeter. Reviewed the screenshots and corrected the teapot facade. All eight changed source/build/test files matched the locally tested Git blob hashes.
- Terrain varies outside the walking boundary only, to preserve building floor heights and existing collision behavior. Trench is scenery, not a navigable area. Teapot is exterior-only and has a conservative circular collider. Small decorative elements are not all collidable. Spotlight is fixed-function and does not provide cast shadows; realistic water caustics and full material/lighting polish remain pending.
- FreeGLUT interactive Windows build, audio, final report and video remain pending. User-side CMake was not found in the Windows shell at the last reported build attempt. Local screenshots not yet stored in repository. Instructor approval and disclosure remain necessary.

## V0.8 verification (Linux)
- Release CMake build with BB_BUILD_APP=OFF: 8/8 CTest suites passed, 129 total checks (15 new audio checks).
- GLX / Mesa llvmpipe compatibility rendering: 24/24 camera views without OpenGL errors. Cached and direct overview comparison: 375 of 4,320,000 RGB channels differed (0.00868%), mean absolute difference 0.00306 on 0–255 scale, below the regression threshold of 0.1% and mean 0.05. Not a bit-identical result. No FPS claim.
- Audio synthesis generates deterministic four-second PCM loops; zone selection uses a 0.5-second dwell. Windows PlaySound backend links winmm; Linux backend intentionally silent. No actual Windows playback test in this environment. User reported successful local setup/build workflow; exact Windows test log not supplied.
- Audio controller and zone selector are encapsulated classes; separate renderer classes for every region remain pending. Full collision, aesthetic polish, final report and demo remain pending. Academic approval and student-authored implementation still required.

## V0.9 verification (Linux)
- Release CMake with BB_BUILD_APP=OFF: 9/9 CTest suites passed; 136 accumulated named checks (7 new visual checks, plus a sampled range validation).
- GLX / Mesa 4.5 compatibility llvmpipe: 27/27 camera views without GL errors, including identical city viewpoints with visual effects off/on and a street view. Cached/direct RGB comparison remains within the earlier tolerance (0.00868% changed channels, mean absolute difference 0.00305949).
- Fixed-function screen gradient, animated seabed caustic approximation and contact patches added; no physical refraction or cast shadows. These are optional via V. Visual comparison inspected; geometry and existing behavior preserved.
- Added --smoke path to FreeGLUT executable to render three camera modes and check GL errors. This path still needs actual Windows build and execution, as does the audio backend. No FPS claim. Full 3D collision, richer art, region-specific class architecture, final screenshots in repository, final report and video remain incomplete. This is an educational prototype, not a verified final submission; instructor approval and student-authored work remain necessary.

## V1.0-RC1 verification
- User reported that cameras 1–3 changed but submarine movement and restaurant interactions were not working during manual Windows use. The earlier camera smoke did not exercise held input or routes.
- Fixed case-sensitive keyboard dispatch, added arrow aliases and foreground-only Windows virtual-key polling, rising-edge toggles, bounded time substeps, quick access to the four entrances and reset submarine. Changed restaurant door to swing inward with matching collision angle and widened interaction radii. Batched caustic quad rendering. User-visible position/speed and context hints in the title.
- Release Linux logic build (BB_BUILD_APP=OFF): 10/10 CTest suites passed, 179 named checks in total, including 43 new end-to-end controller scenarios. They exercise movement from normal entry points, open door, enter dining hall, reach register, walk around counter to kitchen, operate fridge/grill, enter house/booth/office, submarine throttle/reverse/steering/depth, repeated toggles and reset. No direct player positioning in the scenarios except through the same user shortcut commands.
- GLX Mesa compatibility: 27/27 views rendered with no OpenGL errors; cached/direct image difference remained within tolerance. These tests do not execute the real FreeGLUT keyboard callbacks, Win32 polling or actual audio playback. The exact user-side failure cause is not conclusively reproduced. Windows manual retest and executable --check-controls / --smoke are required before acceptance.
- Report draft, user guide, demo plan and Windows validation script added. No claim of final academic readiness. Screenshots and final video still need repository upload; instructor approval and independently designed student work are mandatory. No student names or contributions invented.

## V1.0-RC2 verification
- Re-read the original four-page 2026–2027 assignment (cartoon community option). Detailed audit: REQUIREMENTS_AUDIT.md.
- Rocket rests on platform, climbs sinusoidally for 12 simulated seconds, cannot restart mid-flight, and has tracking orbit view (9), time/altitude title and status lights. R launches; 2 returns to city orbit.
- Register now has numeric demo sales display and animated drawer (J, 5 units per accepted transaction; display rolls over at 1000 units); C controls power. U animates restaurant curtains. F controls local illumination in all four interiors. Added autonomous patrol boat and additional vessel motion. Driver seat now accepts bounded mouse look separately from steering.
- Linux Release CTest: 10/10, 196 accumulated named checks (60 controller checks, 17 added). GLX Mesa compatibility: 41/41 views, no OpenGL errors. Compared views of rocket at 0/4/10 seconds, register, curtains, booth and office illumination, patrol and driver look. Checked source/test blob hashes against locally tested files. These are not a Windows runtime acceptance result. The patrol uses a simple separate path and conservative walking collision; the global collision model remains approximate.
- Submission remains incomplete: PDF and images from RC1 were local only; report markdown is updated but final PDF, at least ten current images in GitHub, actual <=5 minute demo, dependency distribution/licenses and verified student work allocation require completion. Instructor approval and actual student-authored designs required; never submit this as undisclosed original student work.

## V1.0-RC3 verification
- Circle-vs-AABB corner checks applied to building walls and furniture layouts. Moving sliding-door collision and swept closing safety added for home and booth. Added street/park lamps, bollards, benches, arch feet, buoys, cargo boxes, rope barriers with opening, and perimeter rocks to walking collision. Eye height follows sampled room floors, paths and pier height. The ground height map is not continuous across floor steps.
- Harbor navigation now tests vertical overlap with conservative obstacle volumes and prevents descending into pier or parked vessels. Horizontal clearance remains conservative, not a rotated exact submarine mesh. Patrol and other moving objects are not a full rigid-body simulation. Some decorative geometry and transparent surfaces remain approximate.
- Glass quad queue transforms panes to eye space and sorts by average depth after opaque scene, with depth writes off. Bubbles and mirror overlays are separate passes; intersecting transparent geometry is not solved exactly. Mirror adds home shell, roof and floor to furniture and door reflection; no recursive mirrors or full optical simulation. Procedural wood texture and modest specular highlights added, with lower ambient/directional intensity.
- Linux Release: 11/11 CTest suites, 224 named checks total (60 control scenarios and 28 new precision checks). GLX Mesa 4.5 compatibility llvmpipe: 41/41 views, no GL errors. Cached/direct image comparison: changed RGB-channel fraction 0.0000856481 (0.008565%), mean absolute channel difference 0.00368519. Local screenshots inspected. Source/test blob hashes match tested files.
- Native FreeGLUT application/Win32 input and audio are not validated on Windows by these tests. Final academic requirements and proof of student-authored work remain as before. No final submission claimed.

## V1.0-RC4 verification
- User reported no audible sound. Previous implementation had only low-level ambient loops and disabled itself on a PlaySound error without visible diagnostics. New independent WinMM waveOut worker uses three 1024-sample synthesis blocks, 22.05 kHz mono synthesis duplicated into 44.1 kHz stereo output, state-driven effects, continuous rocket/engine/grill signals, master mute and output error reporting. No external audio assets. Linux backend remains silent; actual Windows device test and audibility are pending. The exact cause of the original silence is not established.
- Added western trench walking, exact interpolation on the same triangulated seabed, depth color modulation, anchored rocks and markers with colliders, and bounded patrol-boat movement that pauses before a player overlap and resumes when clear.
- Linux Release BB_BUILD_APP=OFF: 13/13 suites, 263 named checks (23 new mixer and 16 exploration checks; all 60 prior control and 28 precision checks retained). GLX Mesa 4.5 compatibility llvmpipe: 43/43 views without GL errors; cached/direct comparison changed RGB channel fraction 0.0000856481, mean 0.00368519. Native WinMM/FreeGLUT runtime not tested here; --audio-test is a new user-side diagnostic, not proof of audible output.
- Collision still uses simplified volumes, audio is synthesized rather than studio recordings, and visual/academic completion remains subject to the manual acceptance and student-authorship requirements. No claim of final academic submission readiness.

## V1.0
- User confirmed audible sound and successful button tests on RC4, but submarine remained within the harbor when elevated. The hard horizontal harbor limit and altitude cap of 8 were the cause visible in source.
- Added city-wide altitude-aware flight with a 24-unit cap, 6-unit minimum outside harbor, conservative landmark envelopes and reserved rocket corridor. K external driver view, roof grain and facade trim, booth trim. Updated harbor expectations, added flight_logic and two controller assertions, expanded render harness to 46 planned views.
- Locally compiled targeted C++ navigation harness: 21/21 flight checks and 15/15 harbor checks. New city_navigation.hpp, harbor_layout.hpp and test_flight.cpp staged hashes matched local tested sources. Full project source was not available as a local checkout in this session; no new full CTest/GLX/Windows run claimed. Previous RC4 evidence (263 checks, 43 rendered views) is historical. New CI workflow supplied; results must be checked.
- Technical report PDF is checked in; Arabic report source and evidence-generation workflow included. No fabricated student names, contributions, instructor approval, current screenshots or completed demo. Actual academic acceptance remains pending.

## V1.0 delivery follow-up
GitHub Actions run 52276994945 completed successfully for commit 7e4e1c99d12fe9dcbdb64dc937a3acf9e41f64bd. Its current-evidence and Windows-build artifacts exist. The follow-up adds Arabic navigation comments (no intended simulation/render logic changes), explicit MSVC UTF-8 decoding, documentation and ZIP packaging. The new packaging workflow and script require their own verification. Manual acceptance, actual demo and student contributions/approval remain pending.
