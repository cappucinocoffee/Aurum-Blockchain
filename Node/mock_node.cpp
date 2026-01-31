#include "Node/mock_node.h"
#include "Consensus/consensus.h"
#include "Consensus/block_types.h"

#include <iostream>
#include <chrono>

namespace aurum::node {

MockNode::MockNode(consensus::Consensus& consensus)
    : consensus_(consensus),
      current_height_(0),
      current_supply_(0),
      last_block_hash_("GENESIS") {
    current_difficulty_ = consensus_.initial_difficulty();
}

std::optional<consensus::BlockTemplate>
MockNode::get_block_template() {
    consensus::BlockTemplate tpl;

    tpl.header.height = current_height_ + 1;
    tpl.header.timestamp =
        static_cast<uint64_t>(std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::system_clock::now().time_since_epoch()).count());

    tpl.header.prev_block_hash = last_block_hash_;
    tpl.header.difficulty_target = current_difficulty_;
    tpl.header.nonce = 0;

    tpl.transactions.clear(); // coinbase injected internally

    return tpl;
}

bool MockNode::check_pow(const std::string& hash,
                         const consensus::DifficultyTarget& target) const {
    return consensus_.validate_proof_of_work(hash, target);
}

SubmitResult MockNode::submit_block(const consensus::Block& block) {
    // height check
    if (block.header.height != current_height_ + 1) {
        return SubmitResult::REJECTED_STALE;
    }

    // prev hash check
    if (block.header.prev_block_hash != last_block_hash_) {
        return SubmitResult::ORPHAN;
    }

    std::string hash = compute_block_hash(block.header);

    if (!consensus_.validate_proof_of_work(hash, block.header.difficulty_target)) {
        return SubmitResult::REJECTED_INVALID;
    }

    auto reward = consensus_.get_block_reward(block.header.height);

    if (!consensus_.check_supply_limit(current_supply_, reward.miner_reward)) {
        return SubmitResult::REJECTED_INVALID;
    }

    current_supply_ += reward.miner_reward;
    current_height_++;
    last_block_hash_ = hash;

    std::cout << "[MOCK NODE] Accepted block height="
              << current_height_
              << " supply=" << current_supply_ << std::endl;

    return SubmitResult::ACCEPTED;
}

} // namespace aurum::node
