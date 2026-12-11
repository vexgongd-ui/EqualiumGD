# Equalium
Measurement-first performance toolkit for Geometry Dash Mobile (2.2081, Android 64-bit).

- Frame time, FPS, 99th-percentile and worst frame, spike count
- `drawScene` main-thread CPU time (measured with the thread CPU clock)
- Optional GPU time via `GL_EXT_disjoint_timer_query` (device permitting)
- Draw-call counter (cocos `g_uNumberOfDraws`) and process memory (RSS)
- Benchmark CSV logging

Equalium does **not** change rendering, physics, triggers or objects.
