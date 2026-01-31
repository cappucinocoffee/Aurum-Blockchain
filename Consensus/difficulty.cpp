#include "difficulty.h"
#include <algorithm>
#include <cstdint>

namespace aurum::consensus {

static constexpr uint64_t TARGET_BLOCK_TIME = 120; // seconds
static constexpr uint64_t MAX_SOLVETIME = TARGET_BLOCK_TIME * 6;
static constexpr uint64_t MIN_SOLVETIME = 1;

uint64_t Difficulty::calculate_next(
    const std::vector<BlockHeader>& window
) const {
    if (window.size() < 2) {
        return 1;
    }

    double weighted_sum = 0.0;
    double weight_sum = 0.0;

    for (size_t i = 1; i < window.size(); ++i) {
        uint64_t solvetime =
            window[i].timestamp - window[i - 1].timestamp;

        solvetime = std::clamp(
            solvetime,
            MIN_SOLVETIME,
            MAX_SOLVETIME
        );

        double weight = static_cast<double>(i);
        weighted_sum += solvetime * weight;
        weight_sum += weight;
    }

    double avg = weighted_sum / weight_sum;
    double adjust = static_cast<double>(TARGET_BLOCK_TIME) / avg;

    uint64_t prev = window.back().difficulty_target.value;
    uint64_t next = static_cast<uint64_t>(prev * adjust);

    return std::max<uint64_t>(next, 1);
}

} // namespace aurum::consensus
