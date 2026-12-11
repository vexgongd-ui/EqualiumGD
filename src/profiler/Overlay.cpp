#include "profiler/Overlay.hpp"
#include "profiler/Profiler.hpp"
#include <Geode/ui/OverlayManager.hpp>
#include <cstdio>

using namespace geode::prelude;

namespace equalium::profiler {
    void Overlay::remove() {
        if (m_label) { m_label->removeFromParent(); m_label = nullptr; }
    }

    void Overlay::update(Profiler& p, bool show, int intervalMs) {
        if (!show) { remove(); return; }
        auto now = std::chrono::steady_clock::now();
        if (!m_label) {
            m_label = CCLabelBMFont::create("Equalium", "chatFont.fnt");
            m_label->setAnchorPoint({0.f, 1.f});
            m_label->setAlignment(kCCTextAlignmentLeft);
            m_label->setScale(0.45f);
            auto win = CCDirector::sharedDirector()->getWinSize();
            m_label->setPosition({20.f, win.height - 4.f});
            m_label->setID("overlay"_spr);
            OverlayManager::get()->addChild(m_label, 100000);
            m_last = {};
        }
        if (now - m_last < std::chrono::milliseconds(intervalMs)) return;
        m_last = now;

        auto s = p.snapshot();
        char cpu[40], gpu[40];
        if (s.cpuMs >= 0) std::snprintf(cpu, sizeof cpu, "%.2f ms", s.cpuMs); else std::snprintf(cpu, sizeof cpu, "n/a");
        if (s.gpuMs >= 0) std::snprintf(gpu, sizeof gpu, "%.2f ms", s.gpuMs); else std::snprintf(gpu, sizeof gpu, "n/a");
        char buf[320];
        std::snprintf(buf, sizeof buf,
            "Equalium (measured, last %u frames)\n"
            "FPS %.1f  frame %.2f ms\n"
            "p99 %.2f  worst %.2f  spikes %u\n"
            "CPU drawScene %s  GPU %s\n"
            "draws %.0f  RSS %.0f MB",
            s.samples, s.avgFps, s.avgFrameMs, s.p99FrameMs, s.worstFrameMs, s.spikes,
            cpu, gpu, s.draws, static_cast<double>(s.rssKb) / 1024.0);
        m_label->setString(buf);
    }
}
