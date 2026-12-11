# Node IDs

**Equalium v0.1.0 uses no Node IDs** (no dependency on `geode.node-ids`), so none are consumed or invented.

Reviewed in the supplied NodeIDs 1.22.0 (`src/PlayLayer.cpp`) for future work. These are *string node IDs* assigned at runtime by the Node IDs mod — **not object IDs**:
- `PlayLayer` child index 1 -> `main-node`; inside it a `CCLayer` -> `batch-layer`, a `CCSprite` -> `background`
- `PlayLayer` child index 3 -> `hitbox-node`; a `GJEffectManager` -> `effect-manager`
- `CCLabelBMFont`s: `debug-text`, `percentage-label` / `time-label` (platformer), `testmode-label` (editor, >= 2.206); `CCSprite` `progress-bar`
- IDs are applied in `PlayLayer::init` / `setupHasCompleted`; structure varies (platformer vs classic, editor test mode), so always null-check and depend on `geode.node-ids` in `mod.json` if used.
Individual GD objects (blocks, triggers) get no node IDs here; they are `GameObject`s identified by object ID, a separate concept.
