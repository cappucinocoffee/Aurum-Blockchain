/**
 * Aurum PoW — Core Node Implementation
 * Wires together consensus, mining, and node modules.
 */

#include <iostream>
#include <chrono>
#include <thread>
#include <memory>

// Mengimpor komponen yang telah diperbaiki
#include "Consensus/consensus.h"
#include "Consensus/block_types.h"
#include "Mining/miner_node.h"
#include "Node/node_api.h"

// Placeholder untuk module yang belum diimplementasikan sepenuhnya
// #include "net/p2p.h"
// #include "wallet/wallet.h"

using namespace aurum;

/**
 * MockNode adalah implementasi konkret dari NodeAPI (diperlukan agar MinerNode bisa bekerja)
 * Berdasarkan referensi file mock_node.cpp yang Anda kirimkan.
 */
class MockNodeImpl : public node::NodeAPI {
private:
    Consensus& consensus_;
    uint64_t current_height_ = 0;
    uint64_t current_supply_ = 0;
    std::string last_block_hash_ = "0000000000000000000000000000000000000000000000000000000000000000";

public:
    MockNodeImpl(Consensus& c) : consensus_(c) {}

    std::optional<Block> get_block_template() override {
        Block block;
        block.header.height = current_height_ + 1;
        block.header.timestamp = static_cast<uint64_t>(std::time(nullptr));
        block.header.prev_block_hash = last_block_hash_;
        block.header.difficulty_target = 1000; // Contoh target kesulitan
        
        block.transactions.clear();
        block.miner_reward = 0;
        block.is_gold_block = false;
        
        return block;
    }

    node::SubmitResult submit_block(const Block& block) override {
        std::string hash = compute_block_hash(block.header);
        
        // Validasi melalui mesin konsensus
        if (!consensus_.validate_proof_of_work(hash, block.header.difficulty_target)) {
            return node::SubmitResult::REJECTED_INVALID;
        }

        BlockReward reward = consensus_.get_block_reward(block.header.height);
        
        if (!consensus_.check_supply_limit(current_supply_, reward.miner_reward)) {
            return node::SubmitResult::REJECTED_INVALID;
        }

        current_supply_ += reward.miner_reward;
        current_height_ = block.header.height;
        last_block_hash_ = hash;

        std::cout << "[NODE] Blok diterima! Tinggi: " << current_height_ 
                  << " | Total Supply: " << current_supply_ << " AUR" << std::endl;

        return node::SubmitResult::ACCEPTED;
    }
};

int main(int argc, char* argv[]) {
    std::cout << "--- Aurum PoW Core Node Dimulai ---" << std::endl;

    // 1. Inisialisasi Aturan Konsensus (Genesis, Emission, Difficulty)
    Consensus consensus;
    if (!consensus.initialize()) {
        std::cerr << "Gagal inisialisasi konsensus!" << std::endl;
        return 1;
    }

    // 2. Inisialisasi API Node (Menggunakan implementasi Mock)
    MockNodeImpl node_service(consensus);

    // 3. Inisialisasi Miner (CPU-only) dengan 4 thread
    // MinerNode sekarang menggunakan referensi NodeAPI dan jumlah thread
    mining::MinerNode miner(node_service, 4);
    
    std::cout << "[MAIN] Menjalankan miner dengan 4 thread..." << std::endl;
    miner.start();

    // 4. Main Loop (Menjaga aplikasi tetap berjalan)
    std::cout << "[MAIN] Node berjalan. Tekan Ctrl+C untuk berhenti." << std::endl;
    
    try {
        while (true) {
            // Di sini Anda bisa menambahkan polling untuk network (P2P) jika sudah ada
            // net.poll(); 
            
            std::this_thread::sleep_for(std::chrono::seconds(5));
        }
    } catch (...) {
        std::cout << "[MAIN] Mematikan node..." << std::endl;
    }

    // Berhenti dengan aman
    miner.stop();

    return 0;
}