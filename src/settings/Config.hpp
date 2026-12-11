#pragma once
#include <atomic>

namespace equalium::settings {
    /// Cached, lock-free view of the Geode settings (read every frame from the render thread).
    class Config {
    public:
        static Config& get();
        void init();                    // read values + register listeners (call once on load)
        void refreshAll();              // re-read everything from Geode
        void restoreOriginalBehavior(); // master switch off + every extra off
        void resetToDefaults();

        bool enabled() const { return m_enabled.load(std::memory_order_relaxed); }
        bool overlay() const { return m_overlay.load(std::memory_order_relaxed); }
        bool gpuTiming() const { return m_gpuTiming.load(std::memory_order_relaxed); }
        bool csvLog() const { return m_csvLog.load(std::memory_order_relaxed); }
        int overlayIntervalMs() const { return m_intervalMs.load(std::memory_order_relaxed); }
    private:
        std::atomic<bool> m_enabled{true}, m_overlay{false}, m_gpuTiming{false}, m_csvLog{false};
        std::atomic<int> m_intervalMs{500};
    };
}
