#pragma once
// Aurum PoW — Difficulty Adjustment Interface
// Stateless, deterministic, consensus-critical

#include <vector>
#include <cstdint>

#include "block_types.h"

namespace aurum::consensus {

/**
 * Difficulty
 * ----------
 * Pure difficulty adjustment algorithm (LWMA-style).
 *
 * Rules:
 * - MUST be stateless
 * - MUST be deterministic
 * - MUST NOT access chain state directly
 * - Chain provides the sliding window of BlockHeader
 */
class Difficulty {
public:
    /**
     * Calculate next difficulty target.
     * @param window Ordered list of recent block headers (oldest -> newest)
     * @return next difficulty target (>= 1)
     */
    uint64_t calculate_next(
        const std::vector<BlockHeader>& window
    ) const;
};

} // namespace aurum::consensus
