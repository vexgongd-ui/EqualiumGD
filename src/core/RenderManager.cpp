#include "core/RenderManager.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace equalium::core {
    RenderManager& RenderManager::get() { static RenderManager r; return r; }

    void RenderManager::ensureInitialized() {
        if (m_init) return;
        m_init = true;
        m_caps = rendering::queryGlCaps();
        log::info("GL vendor='{}' renderer='{}' version='{}' maxTexture={} timerQuery={}",
            m_caps.vendor, m_caps.renderer, m_caps.version, m_caps.maxTextureSize, m_caps.disjointTimerQuery);
    }

    void RenderManager::faultGpuTiming(char const* why) {
        if (!m_gpuFaulted.exchange(true)) {
            log::warn("GPU timing disabled for this session: {}", why);
        }
    }
}
