// SPDX-License-Identifier: MPL-2.0
#pragma once

#include <chrono>
#include <cmath>
#include <cstdint>
#include <optional>

struct FpsMeter {
    using Clock=std::chrono::steady_clock;
    Clock::time_point last;
    uint64_t frames;

    std::optional<unsigned> sample(Clock::time_point now,uint64_t total) {
        double seconds=std::chrono::duration<double>(now-last).count();
        if (seconds<.5) return {};
        auto fps=unsigned(std::round(double(total-frames)/seconds));
        last=now;
        frames=total;
        return fps;
    }
};
