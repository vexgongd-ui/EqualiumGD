# Architecture (v0.1.0)

```
main.cpp                  $on_mod(Loaded): Config::init()
settings/Config           atomic cache of Geode settings, change listeners, button handlers
core/RenderManager        one-time GL capability detection, per-session fallback flags (GPU timing)
rendering/GlCaps          glGetString / extension parsing (render thread, current context)
profiler/Profiler         begin/endFrame, ring buffer (600 frames), snapshot (avg/median/p99/worst/spikes)
profiler/GpuTimer         GL_EXT_disjoint_timer_query via eglGetProcAddress (looked up with dlopen/dlsym), 4-query ring, disjoint check
profiler/Overlay          CCLabelBMFont ("chatFont.fnt") on Geode's OverlayManager, opt-in
profiler/BenchmarkLog     buffered CSV writer (16 KiB flushes)
memory/                   FixedRing (no allocation), ScratchBuffer (reserve once), residentKb (/proc/self/statm)
hooks/DirectorHook        Modify<..., CCDirector>::drawScene  -> measure, then call original exactly once
hooks/SchedulerHook       fallback (EQUALIUM_DIRECTOR_HOOK=OFF): Modify<..., CCScheduler>::update
```
**Flow:** `drawScene` hook → (disabled? `suspend()` + original) else `beginFrame()` → original `drawScene` → `endFrame()` → ring push → CSV / overlay.
**Fallbacks:** master switch off = pure pass-through; GPU timing auto-disables for the session on missing entry points or GL error; CSV open failure disables logging until re-toggled.
**Overhead:** per frame: 2 `steady_clock` reads, 2 `CLOCK_THREAD_CPUTIME_ID` reads, 2 counter reads, one ring write. No heap allocation in the frame path (snapshot uses a pre-reserved scratch buffer, overlay only every N ms, `/proc` read at most 1/s). Overhead is *not yet measured*; benchmark it (docs/BENCHMARKS.md).
