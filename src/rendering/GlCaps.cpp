#include "rendering/GlCaps.hpp"
#include <Geode/Geode.hpp>
#include <cstring>

namespace equalium::rendering {
    static std::string glStr(GLenum e) {
        auto p = glGetString(e);
        return p ? std::string(reinterpret_cast<char const*>(p)) : std::string();
    }
    // whole-word search in the space-separated extension list
    static bool hasExt(std::string const& list, char const* name) {
        size_t len = std::strlen(name), pos = 0;
        while ((pos = list.find(name, pos)) != std::string::npos) {
            bool startOk = pos == 0 || list[pos - 1] == ' ';
            bool endOk = pos + len == list.size() || list[pos + len] == ' ';
            if (startOk && endOk) return true;
            pos += len;
        }
        return false;
    }

    GlCaps queryGlCaps() {
        GlCaps c;
        c.vendor = glStr(GL_VENDOR);
        c.renderer = glStr(GL_RENDERER);
        c.version = glStr(GL_VERSION);
        GLint maxTex = 0;
        glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTex);
        c.maxTextureSize = maxTex;
        c.disjointTimerQuery = hasExt(glStr(GL_EXTENSIONS), "GL_EXT_disjoint_timer_query");
        c.queried = true;
        return c;
    }
}
