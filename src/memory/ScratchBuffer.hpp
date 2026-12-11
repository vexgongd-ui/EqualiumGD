#pragma once
#include <cstddef>
#include <vector>

namespace equalium::memory {
    /// Reusable scratch vector: capacity is reserved once, acquire() only clears.
    /// Not thread-safe; the returned reference is valid until the next acquire().
    template <class T>
    class ScratchBuffer {
    public:
        explicit ScratchBuffer(size_t capacity) { m_v.reserve(capacity); }
        std::vector<T>& acquire() { m_v.clear(); return m_v; }
    private:
        std::vector<T> m_v;
    };
}
