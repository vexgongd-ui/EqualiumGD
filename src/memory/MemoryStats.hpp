#pragma once
#include <cstddef>

namespace equalium::memory {
    /// Resident set size of this process in KiB (from /proc/self/statm). 0 on failure.
    /// This is a measurement of the whole process, not just Equalium.
    size_t residentKb();
}
