# Aurum PoW — Engineering, Testnet Parameters & Public Narrative

This document consolidates **engineering structure (A)**, **testnet parameters (B)**, and **public narrative & branding (C)** into a single canonical reference for implementation and launch communication.

---

## PART A — CORE ENGINEERING SPECIFICATION

### A1. Repository Structure

Recommended GitHub repository layout:

```
/aurum-core
 ├─ src/
 │   ├─ consensus/
 │   ├─ mining/
 │   ├─ net/
 │   ├─ wallet/
 │   └─ rpc/
 ├─ include/
 ├─ tests/
 ├─ docs/
 │   ├─ WHITEPAPER.md
 │   ├─ EMISSION.md
 │   ├─ GENESIS.md
 │   ├─ AIP.md
 │   ├─ MINING.md
 │   ├─ LAUNCH.md
 │   └─ ENGINEERING.md
 └─ README.md
```

---

### A2. Language & Stack

* Core node: **C++ (Bitcoin-derived)** or **Rust (memory-safe)**
* Miner: native CPU (no OpenCL / CUDA)
* Wallet: CLI first, GUI later
* Build: deterministic, reproducible

---

### A3. Block Structure (Simplified)

Block Header fields:

* version
* prev_block_hash
* merkle_root
* timestamp
* difficulty_target
* nonce
* seed_hash

---

### A4. Transaction Anonymity

Privacy design goals:

* No address reuse enforcement
* Mandatory decoy inputs
* Ring-style signature abstraction
* Encrypted transaction graph

Exact anonymity scheme may evolve via AIP.

---

## PART B — TESTNET PARAMETERS & STRESS DESIGN

### B1. Testnet Constants

| Parameter     | Testnet Value |
| ------------- | ------------- |
| Block time    | 120s          |
| Max supply    | Unlimited     |
| Premine       | Disabled      |
| Difficulty    | Rapid LWMA    |
| Reset allowed | Yes           |

---

### B2. Faucet Rules

* Rate-limited per IP / node
* Small fixed reward
* No accumulation advantage

---

### B3. Stress Scenarios

Testnet must survive:

* Sudden 10× hashrate increase
* Near-zero hashrate period
* Large mempool congestion
* Network partitions

All behavior must remain deterministic.

---

## PART C — PUBLIC NARRATIVE & BRANDING

### C1. Core Narrative

**Aurum PoW is digital gold mining.**

* Not every block contains gold
* Not every miner finds gold
* Gold quantity varies naturally
* Work is real and continuous

This mirrors physical mining economics.

---

### C2. Positioning

| Chain     | Difference                       |
| --------- | -------------------------------- |
| Bitcoin   | Fixed reward per block           |
| Monero    | Strong privacy, uniform emission |
| Aurum PoW | Variable discovery, CPU fairness |

---

### C3. FAQ Anchors

**Why empty blocks?**
→ Like barren land in mining

**Why variable reward?**
→ Reflects natural resource distribution

**Why CPU-only?**
→ Prevents industrial capture

---

### C4. Public Ethos

* No VC allocation
* No founder reward
* No secret parameters
* Code > promises

---

## Conclusion

Aurum PoW is engineered as a **long-lived public system**, not a short-term asset. Every design choice favors decentralization, auditability, and social legitimacy.

---

**Aurum PoW — Code is Law. Mining is Truth.**
