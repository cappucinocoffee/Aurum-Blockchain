// Aurum PoW — Consensus Core Implementation
// Consensus-critical logic ONLY.

#include "consensus.h"
#include "emission.h"
#include "difficulty.h"
#include "block_types.h"

#include <iostream>

namespace aurum::consensus {

Consensus::Consensus() = default;

bool Consensus::initialize() {
    if (!loadGenesis()) {
        return false;
    }

    difficulty_ = Difficulty(genesis_header_);
    std::cout << "Consensus initialized" << std::endl;
    return true;
}

bool Consensus::loadGenesis() {
    genesis_header_.height = 0;
    genesis_header_.timestamp = GENESIS_TIMESTAMP;
    genesis_header_.prev_block_hash = "GENESIS";
    genesis_header_.difficulty_target = GENESIS_DIFFICULTY;
    genesis_header_.nonce = 0;
    genesis_header_.merkle_root = "";

    max_supply_ = MAX_SUPPLY;
    return true;
}

bool Consensus::validate_block(
    const Block& block,
    const Block& prev) const {

    const auto& hdr = block.header;
    const auto& prev_hdr = prev.header;

    // Height
    if (hdr.height != prev_hdr.height + 1) {
        return false;
    }

    // Timestamp monotonic
    if (hdr.timestamp <= prev_hdr.timestamp) {
        return false;
    }

    // Prev hash
    if (hdr.prev_block_hash != compute_block_hash(prev_hdr)) {
        return false;
    }

    // Merkle root
    if (hdr.merkle_root != compute_merkle_root(block.transactions)) {
        return false;
    }

    // Proof-of-Work
    std::string hash = compute_block_hash(hdr);
    if (!difficulty_.validate(hash, hdr.difficulty_target)) {
        return false;
    }

    // Emission: validate coinbase tx
    uint64_t expected = Emission::get_block_reward(hdr.height);
    if (!Emission::validate_coinbase(block.transactions, expected)) {
        return false;
    }

    return true;
}

uint64_t Consensus::get_block_reward(uint64_t height) const {
    return Emission::get_block_reward(height);
}

} // namespace aurum::consensus
