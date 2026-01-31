#ifndef AURUM_BLOCK_TYPES_H
#define AURUM_BLOCK_TYPES_H

#include <cstdint>
#include <vector>
#include <string>

namespace aurum::consensus {

// -------- Difficulty --------
struct DifficultyTarget {
    uint64_t value; // placeholder (future: compact / big-int)
};

// -------- Transactions --------
struct TxInput {
    std::string prev_tx_hash;
    uint32_t    output_index;
    std::string signature;
};

struct TxOutput {
    uint64_t amount;
    std::string stealth_address;
};

struct Transaction {
    uint32_t version{1};
    std::vector<TxInput>  inputs;
    std::vector<TxOutput> outputs;
    uint64_t lock_time{0};
};

// -------- Block --------
struct BlockHeader {
    uint64_t height;
    uint64_t timestamp;
    DifficultyTarget difficulty_target;
    uint64_t nonce;
    std::string prev_block_hash;
    std::string merkle_root;
};

struct Block {
    BlockHeader header;
    std::vector<Transaction> transactions;
};

// -------- Block Template --------
// Used only for mining
struct BlockTemplate {
    BlockHeader header;
    std::vector<Transaction> transactions;
};

// -------- Utilities --------
std::string sha256(const std::string& input);
std::string compute_merkle_root(const std::vector<Transaction>& txs);
std::string compute_block_hash(const BlockHeader& header);

} // namespace aurum::consensus

#endif
