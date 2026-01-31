# Aurum PoW — Mining & PoW Specification

This document defines the **CPU-only mining specification** for the Aurum PoW blockchain. It describes the Proof-of-Work algorithm parameters, anti-GPU/ASIC design choices, and reference mining configuration.

---

## 1. Design Goals

The mining system of Aurum PoW is designed to:

* Be **CPU-first and CPU-fair**
* Allow participation using low-end consumer hardware
* Be inefficient on GPU and ASIC hardware
* Maintain decentralization of hash power
* Remain secure under variable hashrate conditions

---

## 2. Proof-of-Work Algorithm

### 2.1 Algorithm Family

Aurum PoW uses a **RandomX-style Proof-of-Work** algorithm with protocol-level constraints to discourage non-CPU optimization.

Key characteristics:

* Memory-hard
* Branch-heavy execution
* Pseudo-random instruction flow
* Cache and RAM latency dependent

---

### 2.2 Hash Function Definition

For a given block:

```
PoW_hash = RandomX( block_header, seed )
```

Where:

* `block_header` includes all consensus-critical fields
* `seed` is derived from block height

A block is valid if:

```
PoW_hash < target_difficulty
```

---

## 3. RandomX Configuration (Consensus-Critical)

| Parameter          | Value                            |
| ------------------ | -------------------------------- |
| Dataset size       | 1 GiB                            |
| Scratchpad size    | 256 MiB                          |
| Cache size         | 16 MiB                           |
| Instruction mix    | CPU-optimized                    |
| Floating-point ops | Enabled                          |
| AES                | Software (no AES-NI requirement) |

This configuration ensures:

* GPUs are memory-bandwidth limited
* ASIC pipelines are ineffective
* CPUs with moderate RAM perform optimally

---

## 4. Seed Generation & Reseeding

### 4.1 Seed Formula

```
seed_height = floor(height / 2048) × 2048
seed = H(seed_height)
```

* The seed changes every **2048 blocks**
* Seed derivation is deterministic and consensus-critical

---

### 4.2 Rationale

* Prevents long-term hardware optimization
* Limits precomputation attacks
* Ensures fairness across hardware generations

---

## 5. Difficulty Adjustment

### 5.1 Target

```
Target block time = 120 seconds
```

---

### 5.2 Algorithm

Aurum uses **LWMA (Linearly Weighted Moving Average)** difficulty adjustment:

* Adjustment every block
* Uses last N = 60 blocks
* Rapid response to hashrate spikes or drops

---

## 6. CPU-Only Enforcement (Economic)

Aurum does **not attempt to detect GPU or ASIC hardware**.

Instead, it enforces CPU-only mining by making non-CPU hardware **economically irrational**:

* Memory access patterns penalize parallelism
* Random branching defeats SIMD execution
* Low power efficiency on GPUs

GPU/ASIC mining may be technically possible but **unprofitable**.

---

## 7. Reference Miner Configuration

Recommended defaults:

| Parameter    | Value               |
| ------------ | ------------------- |
| Threads      | Number of CPU cores |
| Huge pages   | Optional            |
| RAM required | ≥ 4 GiB             |
| OS           | Windows / Linux     |

Low-end systems (4-core, 8 GiB RAM) are expected to mine competitively.

---

## 8. Security Considerations

Mitigated attacks:

* ASIC takeover
* GPU mining farms
* Hashrate centralization
* Block withholding (economic)

Remaining risks:

* Botnet CPU mining (monitored via network heuristics)
* Cloud CPU abuse (rate-limited by cost)

---

## 9. Future Upgrades

Any change to:

* RandomX parameters
* Dataset size
* Reseed interval

Requires a **Standards Track AIP** and scheduled network upgrade.

---

## 10. Conclusion

The Aurum PoW mining design prioritizes fairness, accessibility, and decentralization by aligning economic incentives with CPU-friendly computation.

---

**Aurum PoW — One CPU, One Voice.**
