# Equalium

Measurement-first performance toolkit for **Geometry Dash Mobile** — target **GD 2.2081**, **Geode SDK 5.11.2**, **Android 64-bit**.

> **Honest status (v0.1.0):** Equalium currently contains the *foundation*: profiler, overlay, GL capability
> detection, memory stats, benchmark CSV logging and settings. It contains **no render-path optimizations yet**
> (no batching, no geometry cache, no trigger/move-path changes). Those need the GD bindings, which were not in the
> supplied SDK zip, and they are not exposed or claimed. See [docs/OPTIMIZATIONS.md](docs/OPTIMIZATIONS.md).
> This code has **not been compiled or run on a device** by the author of this repo snapshot — see [docs/COMPATIBILITY.md](docs/COMPATIBILITY.md).

## What it does
- Frame time, FPS, median/p99/worst frame, spike count (frame > 2x median)
- `CCDirector::drawScene` main-thread CPU time (thread CPU clock)
- Optional GPU time through `GL_EXT_disjoint_timer_query` (experimental, off by default)
- Draw-call counter (cocos `g_uNumberOfDraws`) and process RSS memory
- Opt-in overlay and per-frame CSV logging
- Settings: Enable Equalium, overlay, refresh rate, GPU timing, CSV log, *Restore Original Behavior*, *Reset Settings*

Equalium never touches objects, physics, triggers, shaders, draw order or textures.

## Build (Android 64)
1. Install the Geode CLI and Android NDK per <https://docs.geode-sdk.org>.
2. Use Geode SDK **v5.11.2** (same source as `geode-5_11_2.zip`) and set `GEODE_SDK` to its folder; install its Android binaries (`geode sdk install-binaries`).
3. `geode build -p android64` from this folder. Output: `build/equalium.geode` (copy into the game's `geode/mods` folder).
4. The first configure downloads `geode-sdk/bindings` (needs internet). If `CCDirector::drawScene` is not in the bindings for android64, configure with `-DEQUALIUM_DIRECTOR_HOOK=OFF` to use the scheduler-based fallback (wall time + draws only).

## Icon
`logo.png` (package root, which is where Geode's mod UI loads it from) and `assets/equalium.png` are byte-identical copies of your supplied PNG (3464x3464). Note: shown in the Geode mod list it decodes to roughly 48 MB of texture memory; a visually identical downscale would avoid that if you accept replacing the file.

## Docs
[ARCHITECTURE](docs/ARCHITECTURE.md) · [OPTIMIZATIONS](docs/OPTIMIZATIONS.md) · [BENCHMARKS](docs/BENCHMARKS.md) · [COMPATIBILITY](docs/COMPATIBILITY.md) · [NODE_IDS](docs/NODE_IDS.md)

## License
MIT
