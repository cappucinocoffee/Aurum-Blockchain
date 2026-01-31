#include <iostream>
#include <cassert>
#include <vector>
#include "Consensus/consensus.h"
#include "Consensus/block_types.h"

using namespace aurum;

// Makro sederhana untuk testing
#define ASSERT_TEST(cond, msg) \
    if (!(cond)) { std::cerr << "FAILED: " << msg << std::endl; } \
    else { std::cout << "PASSED: " << msg << std::endl; }

void test_reward_integrity() {
    Consensus consensus;
    consensus.initialize();

    // Test: Tinggi 0 (Genesis) harus 0 reward
    BlockReward genesis_reward = consensus.get_block_reward(0);
    ASSERT_TEST(genesis_reward.miner_reward == 0, "Genesis reward must be 0");

    // Test: Bootstrap phase (Blok 1 - 1,000,000)
    BlockReward boot_reward = consensus.get_block_reward(500000);
    ASSERT_TEST(boot_reward.miner_reward == 1, "Bootstrap reward must be 1 AUR");
}

void test_supply_limit() {
    Consensus consensus;
    consensus.initialize();
    uint64_t MAX_SUPPLY = 100000000ULL;

    // Test: Supply hampir penuh
    bool can_mint = consensus.check_supply_limit(MAX_SUPPLY - 1, 1);
    ASSERT_TEST(can_mint == true, "Should allow minting under cap");

    // Test: Supply melebihi limit
    bool over_mint = consensus.check_supply_limit(MAX_SUPPLY, 1);
    ASSERT_TEST(over_mint == false, "Should reject minting over cap");
}

void test_pow_validation() {
    Consensus consensus;
    // Simulasi hash valid (asumsi target sangat mudah untuk test)
    std::string valid_hash = "0000ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff";
    uint64_t easy_target = 0x0000FFFFFFFFFFFF; 

    bool is_valid = consensus.validate_proof_of_work(valid_hash, easy_target);
    ASSERT_TEST(is_valid == true, "Valid PoW should be accepted");
}

int main() {
    std::cout << "--- Menjalankan Aurum Consensus Regression Tests ---" << std::endl;
    
    test_reward_integrity();
    test_supply_limit();
    test_pow_validation();

    std::cout << "--- Semua pengujian selesai ---" << std::endl;
    return 0;
}