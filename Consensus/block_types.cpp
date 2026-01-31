#include "block_types.h"

#include <sstream>
#include <iomanip>
#include <functional>

namespace aurum {

// ---------------- Hash util (placeholder) ----------------
std::string sha256(const std::string& input) {
    std::hash<std::string> h;
    std::stringstream ss;
    ss << std::hex << h(input);
    return ss.str();
}

// ---------------- Merkle root ----------------
std::string compute_merkle_root(const std::vector<Transaction>& txs) {
    if (txs.empty()) {
        return sha256("");
    }

    std::string combined;
    for (const auto& tx : txs) {
        combined += tx.txid;
    }
    return sha256(combined);
}

// ---------------- Block hash ----------------
std::string compute_block_hash(const BlockHeader& header) {
    std::stringstream ss;
    ss << header.height
       << header.timestamp
       << header.difficulty_target
       << header.nonce
       << header.prev_block_hash
       << header.merkle_root;

    return sha256(ss.str());
}

// ---------------- Block history helper ----------------
std::vector<Block> Block::get_history(uint32_t window) const {
    std::vector<Block> history;
    history.reserve(window);

    const Block* current = this;
    for (uint32_t i = 0; i < window && current != nullptr; ++i) {
        history.push_back(*current);
        // Placeholder: belum ada chain linking
        break;
    }

    return history;
}

} // namespace aurum
