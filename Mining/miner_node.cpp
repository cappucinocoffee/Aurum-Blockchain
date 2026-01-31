#include "miner_node.h"
#include "Consensus/block_types.h"

#include <chrono>
#include <iostream>
#include <thread>

namespace aurum::mining {

MinerNode::MinerNode(node::NodeAPI& node_api, uint32_t threads)
    : node(node_api),
      thread_count(threads),
      stop_flag(false) {}

MinerNode::~MinerNode() {
    stop();
}

void MinerNode::start() {
    if (!workers.empty()) return; // prevent double start

    stop_flag.store(false);
    for (uint32_t i = 0; i < thread_count; ++i) {
        workers.emplace_back(&MinerNode::worker_loop, this, i);
    }
}

void MinerNode::stop() {
    stop_flag.store(true);
    for (auto& t : workers) {
        if (t.joinable()) t.join();
    }
    workers.clear();
}

void MinerNode::worker_loop(uint32_t worker_id) {
    while (!stop_flag.load()) {
        auto block_opt = node.get_block_template();
        if (!block_opt.has_value()) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            continue;
        }

        Block block = *block_opt;

        // 🔒 wajib: hitung merkle root
        block.header.merkle_root =
            compute_merkle_root(block.transactions);

        uint64_t nonce = worker_id;

        while (!stop_flag.load()) {
            block.header.nonce = nonce;
            nonce += thread_count;

            std::string hash = compute_block_hash(block.header);

            // 🔒 difficulty HARUS dari node / consensus
            if (node.check_pow(hash, block.header.difficulty_target)) {
                auto result = node.submit_block(block);
                handle_submit_result(result, block.header.height);
                break;
            }
        }
    }
}

} // namespace aurum::mining
