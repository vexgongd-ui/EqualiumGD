#pragma once
#include <atomic>
#include "rendering/GlCaps.hpp"

namespace equalium::core {
    /// Central controller: one-time GL capability detection and per-session fallback state.
    /// (No optimization modules are registered yet; see docs/OPTIMIZATIONS.md.)
    class RenderManager {
    public:
        static RenderManager& get();
        /// Render thread only. Cheap after the first call.
        void ensureInitialized();
        rendering::GlCaps const& caps() const { return m_caps; }
        /// True if the device exposes the timer extension and it has not faulted this session.
        bool gpuTimingUsable() const { return m_caps.disjointTimerQuery && !m_gpuFaulted.load(); }
        void faultGpuTiming(char const* why);
    private:
        rendering::GlCaps m_caps;
        std::atomic<bool> m_gpuFaulted{false};
        bool m_init = false;
    };
}
