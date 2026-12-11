# Benchmarking

1. Settings → enable **Benchmark CSV Log** (optionally **Profiling Overlay**, **GPU Timing**). Close other apps, fix brightness, charge/thermal state, 60 Hz/refresh mode.
2. Play the same level segment (practice mode, same route) for >= 60 s. Repeat 3x; discard the first run (shader/asset warm-up).
3. CSV: `<mod save dir>/benchmarks/equalium-<unix>.csv`; columns `frame,wall_ms,cpu_ms,gpu_ms,draws,rss_kb` (`-1` = not measured). Header lines start with `#`.
4. Compare: mean FPS = 1000 / mean(wall_ms); report median, p99, worst, and count of frames > 2x median. Use pandas/Excel.
5. **Baseline vs Equalium:** Equalium has no optimizations yet, so today only *overhead* is comparable: run with Equalium **disabled** (the hook is a pass-through) using an external FPS tool, then enabled with logging. Do not claim improvements without logs from both runs.

Scenarios to cover: static-heavy, moving-heavy, shader-heavy, trigger-heavy, particle-heavy, extremely dense levels.
**Visual equivalence:** screenshot the same frame/practice checkpoint with the mod on and off and diff; today no rendering is altered, so differences would indicate a bug.
**Measurement caveats:** `cpu_ms` = render-thread CPU time inside `drawScene` (includes game logic run by the scheduler). `gpu_ms` is a timer-query result from 1-3 frames earlier and is unreliable on some tile-based GPUs. `draws` counts only draws that increment cocos' counter.

**Draw counter caveat (unverified):** `draws` is the per-frame delta of cocos' global `g_uNumberOfDraws`. Where cocos resets that counter inside the frame is not confirmed from the supplied headers, so treat `draws` as indicative until you check that values look plausible (non-zero and roughly stable in a static scene). Wall time, CPU time and RSS do not depend on it.
