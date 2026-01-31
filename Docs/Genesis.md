# Aurum PoW — Genesis Block Specification

This document defines the **genesis block and immutable network parameters** for the Aurum PoW blockchain. Once deployed, these parameters are considered consensus-critical and cannot be altered without a hard fork approved through AIP governance.

---

## 1. Purpose of the Genesis Block

The genesis block (block height 0) serves as:

* The cryptographic root of the Aurum blockchain
* The anchor for all subsequent consensus rules
* A trust-minimized starting point with **no premine allocation**

Aurum’s genesis block does **not** create spendable coins and exists solely to initialize the chain state.

---

## 2. Network Parameters (Locked at Genesis)

| Parameter             | Value                    |
| --------------------- | ------------------------ |
| Consensus             | Proof of Work (CPU-only) |
| PoW algorithm         | RandomX-style (modified) |
| Target block time     | 120 seconds              |
| Difficulty adjustment | LWMA (per-block)         |
| Max supply            | 100,000,000 AUR          |
| Bootstrap blocks      | 1,000,000                |
| Bootstrap reward      | 1 AUR / block            |
| Privacy model         | RingCT + Stealth Address |
| Address reuse         | Not possible             |

---

## 3. Genesis Block Header

The genesis block header uses fixed, hard-coded values:

```
height: 0
previous_block_hash: 0x0000000000000000000000000000000000000000000000000000000000000000
merkle_root: H("Aurum PoW Genesis Block")
timestamp: <GENESIS_TIMESTAMP>
nonce: <GENESIS_NONCE>
```

* `GENESIS_TIMESTAMP` is chosen at launch and published publicly
* `GENESIS_NONCE` is arbitrary and has no economic meaning

The genesis block **does not require PoW validation**.

---

## 4. Genesis Coinbase Transaction

The genesis block contains a coinbase transaction with:

```
base_reward = 0
deposit_reward = 0
```

* No coins are minted at height 0
* No output is spendable
* No hidden allocation exists

This ensures that **all AUR in circulation are obtained through mining only**.

---

## 5. Transition to Bootstrap Mining

Mining begins at **block height 1**.

For:

```
1 ≤ height ≤ 1,000,000
```

Rules:

```
reward = 1 AUR
base_reward = 1 AUR
deposit_reward = 0
```

This marks the start of the public bootstrap phase.

---

## 6. Network Identifiers

The following identifiers are fixed at genesis:

| Identifier     | Description         |
| -------------- | ------------------- |
| Chain ID       | aurum-mainnet       |
| Address prefix | AUR                 |
| Unit name      | AUR                 |
| Smallest unit  | atomic (10^-12 AUR) |

These identifiers prevent replay attacks across networks.

---

## 7. Genesis Message

The genesis block embeds a human-readable message:

```
"Aurum PoW — Fair Mining From Day One"
```

This message:

* Proves intentional creation
* Anchors the chain in time
* Serves as a public audit marker

---

## 8. Immutability Guarantee

Once the genesis block hash is published:

* Consensus rules are locked
* Emission rules follow EMISSION.md
* Any deviation requires a hard fork

The genesis block is the **point of no return**.

---

**Aurum PoW — Genesis Is Law.**
