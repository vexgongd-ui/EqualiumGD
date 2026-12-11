# Optimizations: status

| Area | Status | Why |
|---|---|---|
| Profiler (wall/CPU/GPU/draws/RSS) | **Implemented** | Only APIs verified in the SDK zip (see COMPATIBILITY) |
| Allocation-free frame path (ring/scratch) | **Implemented** (Equalium's own code only) | Does not speed up the game itself |
| Render batching | **Not implemented** | Needs GD render classes (bindings) + proof of identical blend/stencil/order |
| Geometry cache | **Not implemented** | Same |
| GL state-change reduction | **Not implemented** | Needs a verified hook point on `ccGL*`/batch-node draws; cocos already caches some state (to be verified in the binary, not assumed) |
| Move/rotate/follow trigger processing | **Not implemented** | Lives in GJBaseGameLayer / GJEffectManager; bindings required |
| Shader/effect optimizations | **Not implemented** | Same |

No toggles exist for unimplemented features on purpose.

## Phase-4 plan (do this once GD bindings for 2.2081 are available)
1. Profile first: run Slaughterhouse-style levels with the CSV logger; compare `cpu_ms` (logic+submit) vs `gpu_ms`. If CPU-bound, look at trigger/move processing; if GPU-bound, at overdraw/blend, not CPU batching.
2. Read the real `PlayLayer` / `GJBaseGameLayer` member and method declarations from the bindings (never guess); list candidate hooks.
3. For each candidate: write a differential test (same level, same seed, compare object transforms / framebuffer hash per N frames) *before* enabling by default.
4. Ship each module behind an *Experimental* toggle, default off, with fallback to the original function.
