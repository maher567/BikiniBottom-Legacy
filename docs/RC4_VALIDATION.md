# RC4 verification and acceptance
## Audio
- Replaced PlaySound with WinMM waveOut streaming on a dedicated worker. The previous silent-failure path and lack of event effects motivated the redesign; the user's exact Windows failure was not reproduced.
- Three reusable PCM buffers, independent mixing and event masks, original synthesized ambient sound for five zones, rocket launch/flight/return, sale, switches, doors, fridge, grill, curtains, ride and steps, submarine engine. B mutes/unmutes. Startup sound and title error/status.
- 22,050 Hz mono synthesis, duplicated samples/channels into 44,100 Hz stereo PCM output. The preview waveform is not a recording of Windows playback. The actual application uses no external assets.
- --audio-test exercises the Windows output path and prints processed buffers and error code. The user must hear the output and report its status. The non-Windows backend is intentionally silent.

## Exploration and collision
- 0 enters the western trench, W explores, 4–7 return. Player height uses the same two triangles per 2-unit cell as the renderer. Bounds extended to x=-65 on the west. Anchored rocks and navigation markers have conservative colliders.
- Patrol uses a separate simulation phase, checks player circle against an approximate hull rectangle with height overlap, and stops before overlap during ordinary movement. It resumes when clear. Not a general moving rigid-body solver.
- Depth color, rock/coral clusters and marker lamps improve the western environment.

## Verification evidence
- Linux Release BB_BUILD_APP=OFF: 13/13 CTest suites. 263 named checks = 224 prior + 23 mixer + 16 exploration. 60 control checks unchanged.
- GLX Mesa llvmpipe compatibility: 43/43 views without GL errors. Cache/direct RGB changed fraction 0.0000856481, mean 0.00368519.
- Local source/test hashes matched staged Git blobs. Windows native playback and input are not validated here. The new diagnostic reports processed output buffers, not physical speaker audibility.
- Final acceptance: native Windows play test for all interactions, audible output, academic approval and student-authored design, final PDF, actual demo and current screenshots, libraries/licenses. No claim of perfect collisions, full physics or a completed academic submission.
