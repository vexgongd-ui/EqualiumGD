#pragma once
#include <chrono>
#include <Geode/Geode.hpp>

namespace equalium::profiler {
    class Profiler;
    /// Opt-in text overlay attached to Geode's OverlayManager (adds ~1 label draw call).
    class Overlay {
    public:
        void update(Profiler& p, bool show, int intervalMs);
        void remove();
    private:
        geode::Ref<cocos2d::CCLabelBMFont> m_label;
        std::chrono::steady_clock::time_point m_last{};
    };
}
