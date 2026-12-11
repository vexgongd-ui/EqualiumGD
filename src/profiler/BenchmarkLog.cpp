#include "profiler/BenchmarkLog.hpp"
#include "core/RenderManager.hpp"
#include <Geode/Geode.hpp>
#include <cstdio>
#include <ctime>
#include <filesystem>

using namespace geode::prelude;

namespace equalium::profiler {
    bool BenchmarkLog::open() {
        std::error_code ec;
        auto dir = Mod::get()->getSaveDir() / "benchmarks";
        std::filesystem::create_directories(dir, ec);
        auto path = dir / ("equalium-" + std::to_string(std::time(nullptr)) + ".csv");
        m_file.open(path, std::ios::out | std::ios::binary);
        if (!m_file.is_open()) { m_failed = true; log::warn("Could not open benchmark log {}", path.string()); return false; }
        auto const& c = core::RenderManager::get().caps();
        m_buf.reserve(32 * 1024);
        m_buf += "# equalium " + Mod::get()->getVersion().toVString() + "\n";
        m_buf += "# renderer," + c.renderer + "\n# gl_version," + c.version + "\n";
        m_buf += "frame,wall_ms,cpu_ms,gpu_ms,draws,rss_kb\n";
        log::info("Benchmark log: {}", path.string());
        return true;
    }

    void BenchmarkLog::add(uint64_t frame, Sample const& s, size_t rssKb) {
        if (m_failed) return;
        if (!m_file.is_open() && !open()) return;
        char row[128];
        int n = std::snprintf(row, sizeof(row), "%llu,%.3f,%.3f,%.3f,%u,%zu\n",
            static_cast<unsigned long long>(frame), s.wallMs, s.cpuMs, s.gpuMs, s.draws, rssKb);
        if (n > 0) m_buf.append(row, static_cast<size_t>(n));
        if (m_buf.size() >= 16 * 1024) flush();
    }

    void BenchmarkLog::flush() {
        if (m_file.is_open() && !m_buf.empty()) { m_file.write(m_buf.data(), static_cast<std::streamsize>(m_buf.size())); m_file.flush(); }
        m_buf.clear();
    }

    void BenchmarkLog::close() {
        flush();
        if (m_file.is_open()) m_file.close();
        m_failed = false; // allow a fresh file next time the setting is enabled
    }
}
