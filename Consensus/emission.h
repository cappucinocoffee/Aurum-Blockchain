#pragma once
// Aurum PoW — Emission Interface
// Consensus-critical header

#include <cstdint>

namespace aurum {

class Emission {
public:
    /**
     * Get block reward at given height.
     * Deterministic & consensus-critical.
     */
    static uint64_t getBlockReward(uint64_t height);
};

} // namespace aurum
