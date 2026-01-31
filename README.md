Aurum PoW Blockchain

Aurum is an experimental Proof-of-Work blockchain inspired by the economics of digital gold mining.

Not every block yields a reward.
Not every miner finds gold.
Scarcity is enforced by protocol, not promises.

✨ Core Principles

⛏ Digital Gold Model
Like real mining, some blocks are barren, others contain small or rare rich rewards.

🧠 CPU-Only Proof of Work
Designed to be mined on low-end CPUs.
GPU, ASIC, and FPGA mining are intentionally discouraged.

🔒 Hard Supply Cap
Maximum supply is fixed at 100,000,000 AUR and cannot be changed.

🕶 Privacy-Oriented Transactions
Transaction structures support anonymous / stealth addressing (implementation phase).

🌱 Open Governance
All consensus changes must follow the Aurum Improvement Proposal (AIP) process.

📊 Key Parameters
Parameter	Value
Consensus	Proof of Work (CPU-only)
Target Block Time	120 seconds
Max Supply	100,000,000 AUR
Bootstrap Phase	First 1,000,000 blocks
Bootstrap Reward	1 AUR per block
Mining Reward	Probabilistic (digital gold model)
Governance	Rough consensus (AIP)
🧱 Emission Model (Summary)

First 1,000,000 blocks mint exactly 1 AUR each
→ Ensures chain bootstrapping and early decentralization

After bootstrap:

~30% of blocks contain rewards

Reward size varies (small finds common, large finds rare)

Total supply strictly enforced

Full specification:
📄 EMISSION.md

📂 Repository Structure
.
├── README.md
├── AIP.md
├── EMISSION.md
├── ENGINEERING.md
├── Genesis.md
├── Launch.md
├── Mining.md
│
├── Consensus/
│   ├── consensus.h / .cpp
│   ├── difficulty.h / .cpp
│   ├── emission.h / .cpp
│   └── block_types.h / .cpp
│
├── src/
│   ├── main.cpp
│   ├── Mining/
│   │   ├── miner_node.h
│   │   └── miner_node.cpp
│   └── Node/
│       ├── node_api.h
│       └── mock_node.cpp
│
└── test/
    └── consensus_test.cpp

🧩 Architecture Overview

Consensus Layer
Defines immutable rules: difficulty, emission, validation.

Node Layer
Full node is the final authority.
Miners never enforce consensus rules.

Mining Layer
Stateless CPU miners using block templates via NodeAPI.

Governance Layer
All protocol changes require a public AIP.

⚠️ Development Status

Status: Core Skeleton (v0.1)

This repository currently provides:

Protocol architecture

Consensus logic

Emission model

Mining skeleton

Governance framework

Not yet implemented:

Real P2P networking

Persistent chain state

Wallets

Full privacy layer

Production-grade PoW hash

This is intentional.

🛡 Immutability Guarantees

The following can never be changed, even by AIP:

Genesis block hash

Total supply cap (100,000,000 AUR)

Bootstrap emission already mined

Any attempt to modify these creates a new chain, not an upgrade.

📜 Governance

Aurum uses rough consensus, not on-chain voting.

No token-weighted governance

No foundation control

No emergency patches

See:
📄 AIP.md

📄 License

MIT License (recommended for early-stage protocol research).

🧠 Philosophy

“Gold is not valuable because it is useful.
It is useful because it is hard to obtain.”

Aurum treats scarcity as a physical property of the protocol, not a policy decision.