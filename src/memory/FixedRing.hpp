#pragma once
#include <array>
#include <cstddef>

namespace equalium::memory {
    /// Fixed-capacity ring buffer. Storage is part of the object: pushing never allocates.
    template <class T, size_t N>
    class FixedRing {
    public:
        void push(T const& v) {
            m_data[m_head] = v;
            m_head = (m_head + 1) % N;
            if (m_size < N) ++m_size;
        }
        size_t size() const { return m_size; }
        /// i = 0 is the oldest element
        T const& at(size_t i) const {
            size_t start = (m_size < N) ? 0 : m_head;
            return m_data[(start + i) % N];
        }
        void clear() { m_head = 0; m_size = 0; }
    private:
        std::array<T, N> m_data{};
        size_t m_head = 0;
        size_t m_size = 0;
    };
}
