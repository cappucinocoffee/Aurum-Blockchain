// Aurum PoW — Emission Logic (Digital Gold Model)
// PURE, deterministic, stateless

#include "emission.h"
#include <cstdint>

namespace aurum::consensus {

// ---- constants (from Genesis) ----
static constexpr uint64_t MAX_SUPPLY        = 100000000ULL;
static constexpr uint64_t BOOTSTRAP_BLOCKS  = 1000000ULL;
static constexpr uint64_t BOOTSTRAP_REWARD  = 1;

// Deterministic mixer (placeholder, OK for prototype)
static uint64_t mix64(uint64_t x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

uint64_t Emission::get_block_reward(
    uint64_t height,
    const std::string& prev_block_hash
) {
    // Genesis mints nothing
    if (height == 0) {
        return 0;
    }

    // ---- Bootstrap phase ----
    if (height <= BOOTSTRAP_BLOCKS) {
        return BOOTSTRAP_REWARD;
    }

    // ---- Digital gold phase ----
    // Mix height + previous block hash
    uint64_t seed = mix64(height ^ std::hash<std::string>{}(prev_block_hash));

    // Discovery chance (~30%)
    if ((seed % 100) >= 30) {
        return 0; // barren block
    }

    // Yield distribution
    uint64_t y = (seed >> 8) % 1000;

    if (y < 700) return 1;
    if (y < 900) return 2;
    if (y < 980) return 5;
    return 10;
}

bool Emission::validate_coinbase(
    const std::vector<Transaction>& txs,
    uint64_t expected_reward
) {
    if (txs.empty()) return expected_reward == 0;

    const Transaction& coinbase = txs.front();
    if (!coinbase.inputs.empty()) return false;

    uint64_t total = 0;
    for (const auto& out : coinbase.outputs) {
        total += out.amount;
    }

    return total == expected_reward;
}

} // namespace aurum::consensus
