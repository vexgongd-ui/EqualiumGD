#include "memory/MemoryStats.hpp"
#include <cstdio>
#include <unistd.h>

namespace equalium::memory {
    size_t residentKb() {
        FILE* f = std::fopen("/proc/self/statm", "r");
        if (!f) return 0;
        unsigned long size = 0, resident = 0;
        int n = std::fscanf(f, "%lu %lu", &size, &resident);
        std::fclose(f);
        if (n != 2) return 0;
        long page = sysconf(_SC_PAGESIZE);
        return page > 0 ? static_cast<size_t>((resident * static_cast<unsigned long>(page)) / 1024UL) : 0;
    }
}
