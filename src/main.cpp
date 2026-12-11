#include <Geode/Geode.hpp>
#include "settings/Config.hpp"

using namespace geode::prelude;

$on_mod(Loaded) {
    equalium::settings::Config::get().init();
    log::info("Equalium {} loaded (profiler + diagnostics; no render-path optimizations)",
        Mod::get()->getVersion().toVString());
}
