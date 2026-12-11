#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include "profiler/Sample.hpp"

namespace equalium::profiler {
    /// Buffered per-frame CSV writer (<save dir>/benchmarks/equalium-<unix time>.csv).
    /// Columns: frame,wall_ms,cpu_ms,gpu_ms,draws,rss_kb  (-1 = not measured)
    class BenchmarkLog {
    public:
        void add(uint64_t frame, Sample const& s, size_t rssKb);
        void close();
    private:
        bool open();
        void flush();
        std::ofstream m_file;
        std::string m_buf;
        bool m_failed = false;
    };
}
