// Wraps CCDirector::drawScene. Symbol verified present in the SDK's android64 libcocos2dcpp.so
// stub (_ZN7cocos2d10CCDirector9drawSceneEv). The hook only measures: it always calls the
// original function exactly once, with unchanged arguments and ordering.
#if defined(EQUALIUM_DIRECTOR_HOOK)
#include <Geode/Geode.hpp>
#include <Geode/modify/CCDirector.hpp>
#include "profiler/Profiler.hpp"
#include "settings/Config.hpp"

using namespace geode::prelude;

struct EqualiumDirector : Modify<EqualiumDirector, CCDirector> {
    void drawScene() {
        auto& prof = equalium::profiler::Profiler::get();
        if (!equalium::settings::Config::get().enabled()) {
            prof.suspend();
            CCDirector::drawScene();
            return;
        }
        prof.beginFrame();
        CCDirector::drawScene();
        prof.endFrame();
    }
};
#endif
