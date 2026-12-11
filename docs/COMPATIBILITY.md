# Compatibility and verification

Targets: GD 2.2081 (`mod.json` `gd.android`), Geode 5.11.2 (`geode`), android64.

## Verified against the supplied Geode 5.11.2 zip
- SDK default GD version 2.2081 for android (CMakeLists.txt); NodeIDs 1.22.0 also targets 2.2081.
- `CCDirector::drawScene()` symbol exists in `loader/include/link/android64/libcocos2dcpp.so` (`_ZN7cocos2d10CCDirector9drawSceneEv`); `g_uNumberOfDraws` is exported; declared in `cocos/include/ccMacros.h`.
- `Modify<..., CCScheduler>::update(float)` precedent (loader/src/hooks/update.cpp); `CCDirector` modify precedent (persist.cpp).
- Settings: `title`, `info`, `button`, `bool`, `int` (min/max) types; `ButtonSettingPressedEventV3`; `listenForSettingChanges<T>`; `ListenerHandle` must be `leak()`ed.
- `OverlayManager::get()`, `Notification`, `Mod::getSaveDir()`, `Mod::getSetting()`, `SettingV3::reset()`.
- Geode loads the mod icon from `logo.png` in the package root (`loader/src/ui/GeodeUI.cpp`).
- Android GL headers include `GLES2/gl2.h` + `gl2ext.h`.

## NOT verifiable from the supplied files
- **GD bindings are not in the zip** (CMake clones `geode-sdk/bindings@main` at configure time). Whether `drawScene` is a bound/hookable `CCDirector` method for android64 is therefore confirmed only at the symbol level; build to confirm. No GD-class (`PlayLayer`, `GJBaseGameLayer`) signature was used.
- The CI action inputs (`geode-sdk/build-geode-mod`) and Geode CLI flags are from the standard template/docs, not from the zip.
- **Nothing was compiled or run** in the environment that produced this repo (no network, no NDK, no bindings). Expect to fix compile errors on first build; please send them back.

## Discrepancies / notes
- The SDK zip contains an `AGENTS.md` stating that AI-written mods are not accepted on the official Geode index. Plan GitHub distribution; check Geode's current policy before submitting.
- Icon is 3464x3464 (see README).
- `gd.android` covers both Android ABIs in Geode metadata; this project documents/builds android64 only.
