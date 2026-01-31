# Aurum PoW — Testnet & Mainnet Launch Checklist

This document defines the **official launch procedure** for Aurum PoW, covering testnet, audits, community validation, and mainnet genesis. It is intended to minimize launch risk and ensure transparency.

---

## 1. Pre-Testnet Phase (Internal)

### 1.1 Code Freeze (Alpha)

* Core consensus rules finalized
* Emission logic locked to `EMISSION.md`
* Mining parameters locked to `MINING.md`
* Genesis parameters locked to `GENESIS.md`

No feature additions beyond this point.

---

### 1.2 Internal Validation

* Unit tests for:

  * Block validation
  * Difficulty adjustment
  * Emission edge cases
* Deterministic build verification
* Reproducible genesis hash

---

## 2. Public Testnet Phase

### 2.1 Testnet Genesis

* Separate genesis block
* Distinct network magic
* Separate address prefix
* Unlimited test coins (no real value)

Genesis hash is published publicly.

---

### 2.2 Testnet Objectives

Testnet must validate:

* Target block time (120s)
* Difficulty responsiveness
* CPU-only mining behavior
* Network stability
* Transaction anonymity layer

---

### 2.3 Community Participation

* Open-source miner release
* Open-source node release
* Public issue tracker
* Testnet faucet

Testnet runs for **minimum 30 days**.

---

## 3. Bug Bounty & Review

### 3.1 Bug Bounty Window

* Duration: 14–30 days
* Focus areas:

  * Consensus bugs
  * Emission exploits
  * Mining manipulation
  * Network partition attacks

Rewards are paid in **testnet tokens only**.

---

### 3.2 External Review

* Independent code review encouraged
* Community-reviewed pull requests
* No private fixes

---

## 4. Mainnet Readiness Criteria

Mainnet launch is permitted only if:

* No unresolved critical bugs
* Stable difficulty behavior
* Emission matches specification exactly
* Testnet uptime > 99%
* Community sign-off period completed

---

## 5. Genesis Snapshot & Mainnet Parameters

### 5.1 Mainnet Genesis

* Fixed timestamp
* Fixed nonce
* Published genesis hash
* Embedded message (human-readable)

Genesis block is immutable.

---

### 5.2 Premine Distribution

* First 1,000,000 miners receive exactly **1 coin**
* Distribution enforced at protocol level
* No developer allocation
* No hidden addresses

---

## 6. Mainnet Launch Sequence

1. Publish final source code
2. Publish deterministic build instructions
3. Publish genesis hash
4. Announce block height zero timestamp
5. Release official binaries
6. Open P2P seed nodes

---

## 7. Post-Launch Monitoring

### 7.1 First 10,000 Blocks

* Continuous monitoring
* Public metrics dashboard
* Emergency communication channel

---

### 7.2 Emergency Policy

* Critical bugs → emergency AIP
* Emergency fixes must be public
* Any rollback requires social consensus

---

## 8. Long-Term Maintenance

* All protocol changes via AIP
* Regular testnet resets for future upgrades
* Backward compatibility prioritized

---

## 9. Launch Philosophy

Aurum PoW prioritizes **correctness over speed**.

Delaying launch is always preferable to launching with flawed consensus.

---

**Aurum PoW — Launch Once. Launch Right.**
