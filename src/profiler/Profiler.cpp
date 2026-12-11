#include "profiler/Profiler.hpp"
#include "core/RenderManager.hpp"
#include "memory/MemoryStats.hpp"
#include "settings/Config.hpp"
#include <Geode/Geode.hpp>
#include <algorithm>
#include <ctime>

// ::g_uNumberOfDraws is declared in cocos2d's ccMacros.h (global scope, exported by libcocos2dcpp.so)

namespace equalium::profiler {
    namespace {
        int64_t threadCpuNs() {
            timespec ts{};
            clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
            return static_cast<int64_t>(ts.tv_sec) * 1000000000LL + ts.tv_nsec;
        }
        uint32_t drawDelta(unsigned before, unsigned after) {
            return after >= before ? after - before : after; // counter reset mid-frame
        }
    }

    Profiler& Profiler::get() { static Profiler p; return p; }

    void Profiler::syncGpu(bool want) {
        auto& rm = core::RenderManager::get();
        want = want && rm.gpuTimingUsable();
        if (want && !m_gpuActive) {
            m_gpuActive = m_gpu.init();
            if (!m_gpuActive) rm.faultGpuTiming("timer query entry points unavailable");
        } else if (!want && m_gpuActive) {
            m_gpu.shutdown();
            m_gpuActive = false;
        }
    }

    void Profiler::beginFrame() {
        m_active = true;
        core::RenderManager::get().ensureInitialized();
        auto now = Clock::now();
        m_interval = m_havePrev ? std::chrono::duration<float, std::milli>(now - m_prevBegin).count() : -1.f;
        m_prevBegin = now;
        m_havePrev = true;
        syncGpu(settings::Config::get().gpuTiming());
        if (m_gpuActive) m_gpu.begin();
        m_drawsBefore = ::g_uNumberOfDraws;
        m_cpuStartNs = threadCpuNs();
    }

    void Profiler::endFrame() {
        float cpuMs = static_cast<float>(threadCpuNs() - m_cpuStartNs) / 1.0e6f;
        uint32_t draws = drawDelta(m_drawsBefore, ::g_uNumberOfDraws);
        float gpuMs = -1.f;
        if (m_gpuActive) {
            m_gpu.end();
            if (m_gpu.faulted()) {
                core::RenderManager::get().faultGpuTiming(m_gpu.faultReason());
                m_gpu.shutdown();
                m_gpuActive = false;
            } else {
                gpuMs = m_gpu.lastMs();
            }
        }
        if (m_interval > 0.f) finish({m_interval, cpuMs, gpuMs, draws});
    }

    void Profiler::tickWallOnly() {
        m_active = true;
        core::RenderManager::get().ensureInitialized();
        auto now = Clock::now();
        unsigned draws = ::g_uNumberOfDraws;
        if (m_havePrev) {
            float ms = std::chrono::duration<float, std::milli>(now - m_prevBegin).count();
            if (ms > 0.f) finish({ms, -1.f, -1.f, drawDelta(m_drawsBefore, draws)});
        }
        m_prevBegin = now;
        m_havePrev = true;
        m_drawsBefore = draws;
    }

    void Profiler::finish(Sample const& s) {
        auto& cfg = settings::Config::get();
        m_ring.push(s);
        ++m_frame;
        if (cfg.csvLog() || cfg.overlay()) refreshRss(Clock::now());
        if (cfg.csvLog()) m_csv.add(m_frame, s, m_rssKb); else m_csv.close();
        m_overlay.update(*this, cfg.overlay(), cfg.overlayIntervalMs());
    }

    void Profiler::suspend() {
        if (!m_active) return;
        m_active = false;
        m_overlay.remove();
        if (m_gpuActive) { m_gpu.shutdown(); m_gpuActive = false; }
        m_csv.close();
        m_ring.clear();
        m_havePrev = false;
    }

    void Profiler::refreshRss(Clock::time_point now) {
        if (now - m_lastRss > std::chrono::seconds(1)) { m_rssKb = memory::residentKb(); m_lastRss = now; }
    }

    Snapshot Profiler::snapshot() {
        Snapshot s;
        refreshRss(Clock::now());
        s.rssKb = m_rssKb;
        size_t n = m_ring.size();
        s.samples = static_cast<uint32_t>(n);
        if (n == 0) return s;

        auto& v = m_scratch.acquire();
        double sumWall = 0, sumCpu = 0, sumGpu = 0, sumDraws = 0;
        size_t cpuN = 0, gpuN = 0;
        for (size_t i = 0; i < n; ++i) {
            auto const& x = m_ring.at(i);
            v.push_back(x.wallMs);
            sumWall += x.wallMs;
            sumDraws += x.draws;
            if (x.cpuMs >= 0) { sumCpu += x.cpuMs; ++cpuN; }
            if (x.gpuMs >= 0) { sumGpu += x.gpuMs; ++gpuN; }
        }
        s.avgFrameMs = sumWall / n;
        s.avgFps = s.avgFrameMs > 0 ? 1000.0 / s.avgFrameMs : 0;
        s.draws = sumDraws / n;
        if (cpuN) s.cpuMs = sumCpu / cpuN;
        if (gpuN) s.gpuMs = sumGpu / gpuN;

        size_t mid = n / 2, p99 = std::min(n - 1, static_cast<size_t>(n * 0.99));
        std::nth_element(v.begin(), v.begin() + mid, v.end());
        s.medianFrameMs = v[mid];
        std::nth_element(v.begin(), v.begin() + p99, v.end());
        s.p99FrameMs = v[p99];
        s.worstFrameMs = *std::max_element(v.begin(), v.end());
        for (size_t i = 0; i < n; ++i) if (m_ring.at(i).wallMs > 2.0 * s.medianFrameMs) ++s.spikes;
        return s;
    }
}
