#ifndef AURUM_MOCK_NODE_H
#define AURUM_MOCK_NODE_H

#include <optional>
#include <string>

#include "Node/node_api.h"
#include "Consensus/consensus.h"
#include "Consensus/block_types.h"

namespace aurum {

/**
 * MockNode
 * --------
 * Lightweight node implementation for testing miner + consensus
 * without P2P networking or persistent storage.
 */
class MockNode : public NodeAPI {
public:
    explicit MockNode(Consensus& consensus);

    // NodeAPI interface
    std::optional<Block> get_block_template() override;
    SubmitResult submit_block(const Block& block) override;

private:
    Consensus& consensus_;

    uint64_t current_height_;
    uint64_t current_supply_;
    uint64_t current_difficulty_ = 1; // mock difficulty

    std::string last_block_hash_;
};

} // namespace aurum

#endif // AURUM_MOCK_NODE_H