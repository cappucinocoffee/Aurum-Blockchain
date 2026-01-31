#pragma once
// Aurum PoW - NodeAPI Interface
// Contract between miner and full node

#include <cstdint>
#include <optional>

#include "consensus/block_types.h"

namespace aurum::node {

enum class SubmitResult {
    ACCEPTED,
    REJECTED_INVALID,
    REJECTED_STALE,
    ORPHAN
};

class NodeAPI {
public:
    virtual ~NodeAPI() = default;

    /**
     * Returns an immutable block template.
     * Template is valid until next height change.
     */
    virtual std::optional<consensus::BlockTemplate>
    get_block_template() = 0;

    /**
     * Check whether hash satisfies difficulty target.
     * Miner does NOT know how difficulty is calculated.
     */
    virtual bool
    check_pow(const std::string& hash,
              const consensus::DifficultyTarget& target) const = 0;

    /**
     * Submit mined block to the node.
     * Node re-validates PoW and consensus rules.
     */
    virtual SubmitResult
    submit_block(const consensus::Block& block) = 0;
};

} // namespace aurum::node
