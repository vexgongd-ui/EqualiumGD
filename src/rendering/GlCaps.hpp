#pragma once
#include <string>

namespace equalium::rendering {
    struct GlCaps {
        std::string vendor, renderer, version;
        int maxTextureSize = 0;
        bool disjointTimerQuery = false; // GL_EXT_disjoint_timer_query
        bool queried = false;
    };
    /// Must be called on the render thread with a current GL context.
    GlCaps queryGlCaps();
}
