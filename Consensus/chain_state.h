#pragma once
// Aurum PoW — Chain State Definition
// Persistent, consensus-derived blockchain state

#include <cstdint>
#include <deque>
#include <string>
#include <vector>

#include "block_types.h"

namespace aurum::consensus {

/**
 * ChainState
 * ----------
 * Represents the minimal persistent state required
 * to validate and extend the blockchain deterministically.
 *
 * Responsibilities:
 * - Track current height
 * - Track total minted supply
 * - Track last block hash
 * - Maintain sliding window of recent block headers
 *
 * Non-responsibilities:
 * - Networking
 * - Mining
 * - Wallet balances
 */
struct ChainState {
    // Current chain height (genesis = 0)
    uint64_t height{0};

    // Total minted supply so far
    uint64_t total_supply{0};

    // Hash of the latest block
    std::string tip_hash;

    // Sliding window of recent block headers (oldest -> newest)
    std::deque<BlockHeader> difficulty_window;

    // Maximum window size for difficulty adjustment
    uint32_t difficulty_window_size{60};

    /**
     * Initialize genesis state
     */
    void initialize_genesis(const BlockHeader& genesis_header) {
        height = genesis_header.height;
        total_supply = 0;
        tip_hash.clear();
        difficulty_window.clear();
        difficulty_window.push_back(genesis_header);
    }

    /**
     * Append a new block header to the chain state
     */
    void append_block(
        const BlockHeader& header,
        const std::string& block_hash,
        uint64_t minted_reward
    ) {
        height = header.height;
        total_supply += minted_reward;
        tip_hash = block_hash;

        difficulty_window.push_back(header);
        if (difficulty_window.size() > difficulty_window_size) {
            difficulty_window.pop_front();
        }
    }

    /**
     * Get difficulty window as vector
     */
    std::vector<BlockHeader> get_difficulty_window() const {
        return std::vector<BlockHeader>(
            difficulty_window.begin(),
            difficulty_window.end()
        );
    }
};

} // namespace aurum::consensus
