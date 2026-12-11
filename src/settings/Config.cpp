#include "settings/Config.hpp"
#include <Geode/Geode.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/ui/Notification.hpp>

using namespace geode::prelude;

namespace equalium::settings {
    namespace {
        constexpr char const* kKeys[] = {"enabled", "overlay", "overlay-interval-ms", "gpu-timing", "csv-log"};
    }

    Config& Config::get() { static Config c; return c; }

    void Config::refreshAll() {
        auto* m = Mod::get();
        m_enabled = m->getSettingValue<bool>("enabled");
        m_overlay = m->getSettingValue<bool>("overlay");
        m_gpuTiming = m->getSettingValue<bool>("gpu-timing");
        m_csvLog = m->getSettingValue<bool>("csv-log");
        m_intervalMs = static_cast<int>(m->getSettingValue<int64_t>("overlay-interval-ms"));
    }

    void Config::init() {
        refreshAll();
        listenForSettingChanges<bool>("enabled", [this](bool v) { m_enabled = v; });
        listenForSettingChanges<bool>("overlay", [this](bool v) { m_overlay = v; });
        listenForSettingChanges<bool>("gpu-timing", [this](bool v) { m_gpuTiming = v; });
        listenForSettingChanges<bool>("csv-log", [this](bool v) { m_csvLog = v; });
        listenForSettingChanges<int64_t>("overlay-interval-ms", [this](int64_t v) { m_intervalMs = static_cast<int>(v); });

        // ListenerHandle is destroyed immediately unless leak()ed (see Geode/loader/Event.hpp).
        ButtonSettingPressedEventV3(Mod::get(), "actions").listen([this](auto buttonKey) {
            if (buttonKey == "restore-original") {
                restoreOriginalBehavior();
                Notification::create("Equalium disabled: original behavior restored", NotificationIcon::Success, 1.5f)->show();
            }
            else if (buttonKey == "reset-settings") {
                resetToDefaults();
                Notification::create("Equalium settings reset", NotificationIcon::Success, 1.5f)->show();
            }
        }).leak();
    }

    void Config::restoreOriginalBehavior() {
        auto* m = Mod::get();
        m->setSettingValue<bool>("enabled", false);
        m->setSettingValue<bool>("overlay", false);
        m->setSettingValue<bool>("gpu-timing", false);
        m->setSettingValue<bool>("csv-log", false);
        refreshAll();
    }

    void Config::resetToDefaults() {
        auto* m = Mod::get();
        for (auto key : kKeys) {
            if (auto s = m->getSetting(key)) s->reset();
        }
        refreshAll();
    }
}
