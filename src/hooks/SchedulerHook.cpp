// Fallback used when built with -DEQUALIUM_DIRECTOR_HOOK=OFF. Geode itself hooks
// CCScheduler::update(float) (loader/src/hooks/update.cpp), so this binding is known to exist.
// Provides wall frame time + draw counter only (no CPU/GPU split).
#if !defined(EQUALIUM_DIRECTOR_HOOK)
#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include "profiler/Profiler.hpp"
#include "settings/Config.hpp"

using namespace geode::prelude;

struct EqualiumScheduler : Modify<EqualiumScheduler, CCScheduler> {
    void update(float dt) {
        auto& prof = equalium::profiler::Profiler::get();
        if (equalium::settings::Config::get().enabled()) prof.tickWallOnly(); else prof.suspend();
        CCScheduler::update(dt);
    }
};
#endif
