#pragma once
// Aurum PoW - Protocol-aware Miner Node
// FINAL HEADER

#include <atomic>
#include <cstdint>
#include <thread>
#include <vector>

namespace aurum {

namespace node {
    class NodeAPI;
    enum class SubmitResult;
}

namespace mining {

/**
 * MinerNode
 * ----------
 * Protocol-aware CPU miner.
 * - Does NOT calculate reward
 * - Does NOT enforce consensus
 * - Does NOT validate blocks
 *
 * Responsibilities:
 * - Request block template from full node
 * - Perform PoW via hash engine
 * - Submit mined block
 * - Handle accept / reject / orphan responses
 */
class MinerNode {
public:
    MinerNode(node::NodeAPI& node_api, uint32_t threads);
    ~MinerNode();

    // Start mining threads
    void start();

    // Stop mining threads
    void stop();

private:
    // Worker loop executed by each CPU thread
    void worker_loop(uint32_t worker_id);

    // Handle submit result from node
    void handle_submit_result(
        node::SubmitResult result,
        uint64_t height
    );

private:
    node::NodeAPI& node;
    uint32_t       thread_count;

    std::atomic<bool> stop_flag;
    std::vector<std::thread> workers;
};

} // namespace mining
} // namespace aurum
