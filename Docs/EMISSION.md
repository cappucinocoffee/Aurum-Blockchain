# Aurum PoW — Emission Specification

This document defines the **precise and auditable emission rules** for the Aurum PoW blockchain. It complements the whitepaper by specifying exact formulas, constants, and edge-case handling used in the reference implementation.

---

## 1. Global Parameters

| Parameter                 | Value           |
| ------------------------- | --------------- |
| Block time target         | 120 seconds     |
| Blocks per year (approx.) | 262,800         |
| Max supply (hard cap)     | 100,000,000 AUR |
| Bootstrap blocks          | 1,000,000       |
| Bootstrap reward          | 1 AUR / block   |
| Post-bootstrap supply     | 99,000,000 AUR  |

All arithmetic is performed using **integer math**. Fractional results are **rounded down**.

---

## 2. Emission Phases

### 2.1 Phase 1 — Bootstrap Mining

**Block height:** `1 ≤ h ≤ 1,000,000`

```
reward(h) = 1 AUR
base_reward(h) = 1 AUR
deposit_reward(h) = 0
```

Total bootstrap emission:

```
E_bootstrap = 1,000,000 AUR
```

---

### 2.2 Phase 2 — Gold Mining Era

**Block height:** `h > 1,000,000`

Total remaining supply:

```
S_remaining = 99,000,000 AUR
```

Allocation:

* Base reward allocation: `85%` → `84,150,000 AUR`
* Deposit reward allocation: `15%` → `14,850,000 AUR`

---

## 3. Base Reward Curve

### 3.1 Formula

The base reward follows a smooth exponential decay:

```
base_reward(h) = floor( R0 × exp( -k × (h - H0) ) )
```

Where:

| Symbol | Meaning                             |
| ------ | ----------------------------------- |
| `R0`   | Initial base reward after bootstrap |
| `k`    | Decay constant                      |
| `H0`   | Bootstrap end height (`1,000,000`)  |

### 3.2 Constants

```
R0 = 1.2 AUR
k  = 1.05e-7
H0 = 1,000,000
```

### 3.3 Termination Condition

If:

```
base_reward(h) < 1
```

then:

```
base_reward(h) = 0
```

---

## 4. Deposit Reward (Gold Deposit)

### 4.1 Deterministic Seed

For each block:

```
seed = H(block_header || previous_block_hash || height)
score = seed mod 1_000_000
```

The hash function `H()` is the chain’s canonical cryptographic hash.

---

### 4.2 Base Deposit Table

| Score range  | Probability | Base deposit |
| ------------ | ----------- | ------------ |
| `score == 0` | 0.0001%     | 3000 AUR     |
| `1–99`       | 0.0099%     | 300 AUR      |
| `100–999`    | 0.09%       | 30 AUR       |
| `1000–7999`  | 0.7%        | 3 AUR        |
| otherwise    | 92.2%       | 0            |

Expected value per block (pre-scaling):

```
E_deposit ≈ 1.05 AUR
```

---

### 4.3 Supply-Based Scaling

To enforce the hard cap, deposit rewards are scaled by remaining supply:

```
multiplier = remaining_supply / 99_000_000
actual_deposit = floor(base_deposit × multiplier)
```

If `actual_deposit < 1`, the deposit reward is set to `0`.

---

## 5. Supply Guardrails

Before minting any reward:

```
if minted_total + reward > MAX_SUPPLY:
    reward = MAX_SUPPLY - minted_total
```

If `reward < 0`, it is clamped to `0`.

No minting occurs once:

```
minted_total >= MAX_SUPPLY
```

---

## 6. Endgame State

When the hard cap is reached:

```
base_reward(h) = 0
deposit_reward(h) = 0
```

Miner incentives rely exclusively on:

* Transaction fees
* Optional privacy-related fees (protocol-defined)

---

## 7. Audit Notes

* All constants are defined in a single source file for visibility.
* Emission logic is deterministic and consensus-critical.
* Any modification to this file requires a network upgrade proposal (AIP).

---

**Aurum PoW — Emission Rules Are Law.**
