#pragma once

#include "Types.hpp"
#include <chrono>

namespace saab {

class Timer {
public:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = std::chrono::duration<f64>;

    Timer() : m_startTime(Clock::now()), m_lastTime(m_startTime) {}

    // Get time since timer creation (in seconds)
    f64 elapsed() const {
        return Duration(Clock::now() - m_startTime).count();
    }

    // Get time since last delta() call (in seconds)
    f64 delta() {
        TimePoint now = Clock::now();
        f64 dt = Duration(now - m_lastTime).count();
        m_lastTime = now;
        return dt;
    }

    // Peek at delta without updating lastTime
    f64 peekDelta() const {
        return Duration(Clock::now() - m_lastTime).count();
    }

    // Reset the timer
    void reset() {
        m_startTime = Clock::now();
        m_lastTime = m_startTime;
    }

    // Get current timestamp
    static f64 now() {
        static TimePoint appStart = Clock::now();
        return Duration(Clock::now() - appStart).count();
    }

private:
    TimePoint m_startTime;
    TimePoint m_lastTime;
};

// Frame timing statistics
struct FrameStats {
    f64 frameTime = 0.0;      // Total frame time
    f64 updateTime = 0.0;     // Time spent in update
    f64 renderTime = 0.0;     // Time spent in render
    f64 fps = 0.0;            // Frames per second
    i32 ticksThisFrame = 0;   // Fixed updates this frame

    // Rolling average
    static constexpr i32 SAMPLE_COUNT = 60;
    f64 frameSamples[SAMPLE_COUNT] = {};
    i32 sampleIndex = 0;

    void recordFrame(f64 time) {
        frameSamples[sampleIndex] = time;
        sampleIndex = (sampleIndex + 1) % SAMPLE_COUNT;

        f64 sum = 0.0;
        for (i32 i = 0; i < SAMPLE_COUNT; ++i) {
            sum += frameSamples[i];
        }
        frameTime = sum / SAMPLE_COUNT;
        fps = frameTime > 0.0 ? 1.0 / frameTime : 0.0;
    }
};

} // namespace saab
