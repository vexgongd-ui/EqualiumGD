#pragma once
#include <chrono>
#include <cstdint>
#include "memory/FixedRing.hpp"
#include "memory/ScratchBuffer.hpp"
#include "profiler/BenchmarkLog.hpp"
#include "profiler/GpuTimer.hpp"
#include "profiler/Overlay.hpp"
#include "profiler/Sample.hpp"

namespace equalium::profiler {
    struct Snapshot {
        uint32_t samples = 0;
        double avgFps = 0, avgFrameMs = 0, medianFrameMs = 0, p99FrameMs = 0, worstFrameMs = 0;
        double cpuMs = -1, gpuMs = -1; // -1 = not measured
        double draws = 0;
        uint32_t spikes = 0;           // frames slower than 2x the window median
        size_t rssKb = 0;
    };

    /// Render-thread-only profiler. Every number is measured; nothing is estimated.
    class Profiler {
    public:
        static Profiler& get();
        void beginFrame();   // start of CCDirector::drawScene
        void endFrame();     // end of CCDirector::drawScene
        void tickWallOnly(); // fallback path (no drawScene hook): wall time + draw counter only
        void suspend();      // Equalium disabled: tear down overlay / GPU queries / CSV
        Snapshot snapshot();
    private:
        using Clock = std::chrono::steady_clock;
        void finish(Sample const& s);
        void syncGpu(bool want);
        void refreshRss(Clock::time_point now);

        memory::FixedRing<Sample, 600> m_ring;
        memory::ScratchBuffer<float> m_scratch{600};
        GpuTimer m_gpu;
        Overlay m_overlay;
        BenchmarkLog m_csv;
        Clock::time_point m_prevBegin{}, m_lastRss{};
        bool m_havePrev = false, m_gpuActive = false, m_active = false;
        float m_interval = -1.f;
        int64_t m_cpuStartNs = 0;
        unsigned m_drawsBefore = 0;
        uint64_t m_frame = 0;
        size_t m_rssKb = 0;
    };
}
