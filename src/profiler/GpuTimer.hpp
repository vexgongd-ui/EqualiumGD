#pragma once

namespace equalium::profiler {
    /// GL_EXT_disjoint_timer_query wrapper (render thread only). Entry points are resolved at
    /// runtime through eglGetProcAddress; init() returns false when anything is missing.
    class GpuTimer {
    public:
        bool init();
        void shutdown();
        void begin();
        void end();
        float lastMs() const { return m_lastMs; }
        bool faulted() const { return m_fault; }
        char const* faultReason() const { return m_reason; }
    private:
        void poll();
        static constexpr int N = 4;
        unsigned m_ids[N] = {};
        bool m_pending[N] = {};
        int m_cur = 0;
        bool m_in = false, m_ready = false, m_fault = false;
        int m_checkFrames = 0;
        float m_lastMs = -1.f;
        char const* m_reason = "";
    };
}
