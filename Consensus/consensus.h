#ifndef AURUM_CONSENSUS_H
#define AURUM_CONSENSUS_H

#include <cstdint>
#include <vector>
#include <string>

namespace aurum {

/**
 * Consensus parameters are intentionally explicit and immutable
 * once launched. Any change requires a fork or AIP.
 */
struct ConsensusParams {
    uint32_t target_block_time;     // seconds (120s)
    uint64_t max_supply;             // 100,000,000 AUR
    uint64_t premine_amount;         // 1,000,000 AUR
    uint32_t difficulty_adjust_window;
    uint32_t max_adjust_up;          // % limit
    uint32_t max_adjust_down;        // % limit
};

/**
 * Block height–dependent reward result.
 * Some blocks may yield zero reward (goldless block).
 */
struct BlockReward {
    uint64_t miner_reward;   // coins to miner
    bool     is_gold_block;  // false = empty block (no coin)
};

/**
 * Consensus engine.
 * All validation, emission, and difficulty logic funnels through here.
 */
class Consensus {
public:
    Consensus();

    // Initialize consensus constants and genesis rules
    bool initialize();

    // --- BLOCK RULES ---

    // Calculate block reward for a given height
    BlockReward get_block_reward(uint64_t height) const;

    // Check if total supply cap is exceeded
    bool check_supply_limit(uint64_t current_supply,
                            uint64_t new_reward) const;

    // --- DIFFICULTY RULES ---

    // Compute next difficulty target
    uint64_t calculate_next_difficulty(
        uint64_t previous_difficulty,
        const std::vector<uint64_t>& recent_timestamps
    ) const;

    // --- VALIDATION ---

    // Validate PoW hash against difficulty target
    bool validate_proof_of_work(
        const std::string& block_hash,
        uint64_t difficulty_target
    ) const;

    // --- ACCESSORS ---

    const ConsensusParams& params() const;

private:
    ConsensusParams params_;

    // Internal helpers
    bool is_gold_block(uint64_t height) const;
};

} // namespace aurum

#endif // AURUM_CONSENSUS_H
