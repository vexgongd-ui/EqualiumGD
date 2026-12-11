#include "profiler/GpuTimer.hpp"
#include <Geode/Geode.hpp>
#include <cstdint>

#if defined(GEODE_IS_ANDROID)
#include <dlfcn.h>

#ifndef GL_TIME_ELAPSED_EXT
#define GL_TIME_ELAPSED_EXT 0x88BF
#endif
#ifndef GL_QUERY_RESULT_EXT
#define GL_QUERY_RESULT_EXT 0x8866
#endif
#ifndef GL_QUERY_RESULT_AVAILABLE_EXT
#define GL_QUERY_RESULT_AVAILABLE_EXT 0x8867
#endif
#ifndef GL_GPU_DISJOINT_EXT
#define GL_GPU_DISJOINT_EXT 0x8FBB
#endif

namespace {
    using GenFn = void (*)(GLsizei, GLuint*);
    using DelFn = void (*)(GLsizei, GLuint const*);
    using BeginFn = void (*)(GLenum, GLuint);
    using EndFn = void (*)(GLenum);
    using Getuiv = void (*)(GLuint, GLenum, GLuint*);
    using Getui64v = void (*)(GLuint, GLenum, uint64_t*);
    GenFn sGen; DelFn sDel; BeginFn sBegin; EndFn sEnd; Getuiv sGetuiv; Getui64v sGetui64v;

    // eglGetProcAddress is resolved at runtime so the mod needs no link-time dependency on libEGL.
    using GetProcFn = void* (*)(char const*);
    GetProcFn eglProc() {
        static GetProcFn fn = [] () -> GetProcFn {
            void* lib = dlopen("libEGL.so", RTLD_NOW);
            return lib ? reinterpret_cast<GetProcFn>(dlsym(lib, "eglGetProcAddress")) : nullptr;
        }();
        return fn;
    }
    template <class F> bool load(F& fn, char const* name) {
        auto get = eglProc();
        fn = get ? reinterpret_cast<F>(get(name)) : nullptr;
        return fn != nullptr;
    }
}
#endif

namespace equalium::profiler {
#if defined(GEODE_IS_ANDROID)
    bool GpuTimer::init() {
        shutdown();
        if (!load(sGen, "glGenQueriesEXT") || !load(sDel, "glDeleteQueriesEXT") ||
            !load(sBegin, "glBeginQueryEXT") || !load(sEnd, "glEndQueryEXT") ||
            !load(sGetuiv, "glGetQueryObjectuivEXT") || !load(sGetui64v, "glGetQueryObjectui64vEXT")) {
            return false;
        }
        glGetError(); // flush older errors so we only attribute our own
        sGen(N, m_ids);
        if (glGetError() != GL_NO_ERROR) return false;
        m_ready = true;
        m_checkFrames = 10; // verify our calls raise no GL error for the first frames
        return true;
    }

    void GpuTimer::shutdown() {
        if (m_ready) {
            if (m_in) sEnd(GL_TIME_ELAPSED_EXT);
            sDel(N, m_ids);
        }
        for (int i = 0; i < N; ++i) { m_ids[i] = 0; m_pending[i] = false; }
        m_cur = 0; m_in = false; m_ready = false; m_fault = false;
        m_lastMs = -1.f; m_reason = "";
    }

    void GpuTimer::begin() {
        if (!m_ready || m_fault || m_pending[m_cur]) return; // ring full -> skip this frame
        if (m_checkFrames > 0) glGetError();
        sBegin(GL_TIME_ELAPSED_EXT, m_ids[m_cur]);
        m_in = true;
    }

    void GpuTimer::end() {
        if (!m_ready || m_fault) return;
        if (m_in) {
            sEnd(GL_TIME_ELAPSED_EXT);
            m_pending[m_cur] = true;
            m_cur = (m_cur + 1) % N;
            m_in = false;
        }
        poll();
        if (m_checkFrames > 0) {
            --m_checkFrames;
            if (glGetError() != GL_NO_ERROR) { m_fault = true; m_reason = "GL error raised by timer query calls"; }
        }
    }

    void GpuTimer::poll() {
        // m_cur is the next slot to write, i.e. also the oldest slot -> iterate oldest first
        GLint disjoint = 0;
        bool checkedDisjoint = false;
        for (int k = 0; k < N; ++k) {
            int idx = (m_cur + k) % N;
            if (!m_pending[idx]) continue;
            GLuint avail = 0;
            sGetuiv(m_ids[idx], GL_QUERY_RESULT_AVAILABLE_EXT, &avail);
            if (!avail) break;
            uint64_t ns = 0;
            sGetui64v(m_ids[idx], GL_QUERY_RESULT_EXT, &ns);
            if (!checkedDisjoint) { glGetIntegerv(GL_GPU_DISJOINT_EXT, &disjoint); checkedDisjoint = true; }
            if (!disjoint) m_lastMs = static_cast<float>(static_cast<double>(ns) / 1.0e6);
            m_pending[idx] = false;
        }
    }
#else
    bool GpuTimer::init() { return false; }
    void GpuTimer::shutdown() {}
    void GpuTimer::begin() {}
    void GpuTimer::end() {}
    void GpuTimer::poll() {}
#endif
}
