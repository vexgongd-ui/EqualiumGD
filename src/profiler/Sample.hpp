#pragma once
#include <cstdint>

namespace equalium::profiler {
    /// One frame. cpuMs / gpuMs < 0 mean "not measured" (never an estimate).
    struct Sample {
        float wallMs;    // interval between consecutive frame starts
        float cpuMs;     // render-thread CPU time spent inside CCDirector::drawScene
        float gpuMs;     // latest completed GL_TIME_ELAPSED query (1-3 frames of latency)
        uint32_t draws;  // delta of cocos g_uNumberOfDraws during the frame
    };
}
