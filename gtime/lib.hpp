#ifdef _WIN32
    #include <windows.h>
#endif

namespace gtime {
    using namespace gnumeric::types;

#ifdef _WIN32
    // std::chrono::steady_clock is not guaranteed to be monotonic on MinGW:
    // without _GLIBCXX_USE_CLOCK_MONOTONIC libstdc++ falls back to
    // gettimeofday(), so the clock jumps on NTP/manual adjustments.
    float64 steady() noexcept {
        static const float64 freq = []() noexcept {
            LARGE_INTEGER f {};
            QueryPerformanceFrequency(&f);
            return f.QuadPart > 0 ? (float64)f.QuadPart : 1.0;
        }();

        LARGE_INTEGER c {};
        QueryPerformanceCounter(&c);
        return (float64)c.QuadPart / freq;
    }
#else
    float64 steady() noexcept {
        return std::chrono::duration<float64>(
            std::chrono::steady_clock::now()
            .time_since_epoch()
        ).count();
    }
#endif

    struct Timer {
        float64 start;
        Timer() : start(steady()) {}
        float64 elapsed() const noexcept { return steady() - start; }
    };
}
