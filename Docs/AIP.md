# Aurum Improvement Proposal (AIP)

This document defines the **governance and upgrade framework** for the Aurum PoW blockchain. It establishes a transparent, community-driven process for proposing, discussing, and activating protocol changes.

---

## 1. Purpose

The Aurum Improvement Proposal (AIP) process exists to:

* Provide a formal mechanism for protocol evolution
* Prevent unilateral or hidden changes to consensus rules
* Encourage open technical discussion
* Preserve backward compatibility where possible

All **consensus-critical changes** to Aurum must follow the AIP process.

---

## 2. Scope of AIP

An AIP is required for changes affecting:

* Consensus rules (PoW, difficulty, rewards)
* Emission parameters (EMISSION.md)
* Privacy mechanisms
* Transaction format
* Network identifiers
* Hard forks and soft forks

Non-consensus changes (UI, wallets, documentation) **do not require** an AIP.

---

## 3. AIP Types

### 3.1 Standards Track AIP

Used for changes that affect protocol behavior.

Examples:

* PoW parameter adjustment
* Privacy algorithm upgrade
* Fee market changes

---

### 3.2 Informational AIP

Used to describe guidelines, best practices, or rationale.

Examples:

* Economic analysis
* Security considerations
* Mining recommendations

---

### 3.3 Process AIP

Used to modify the AIP process itself.

---

## 4. AIP Lifecycle

### 4.1 Draft

* Authored publicly
* Assigned an AIP number
* Open for discussion

---

### 4.2 Review

* Technical review by core maintainers
* Community feedback period
* Security and economic analysis

---

### 4.3 Accepted

An AIP is accepted if:

* No unresolved technical objections remain
* Implementation exists or is planned
* Community consensus is reached

Acceptance **does not** activate the change.

---

### 4.4 Final

* Implementation merged
* Activation parameters defined
* Backward compatibility assessed

---

### 4.5 Activated

* Change activates at predefined block height
* Nodes not upgraded may fork

---

## 5. Governance Model

Aurum uses a **rough consensus** governance model:

* No on-chain voting
* No token-weighted governance
* Decisions are based on:

  * Technical merit
  * Security impact
  * Network health

Core maintainers act as **stewards**, not owners.

---

## 6. Hard Fork Policy

Hard forks are:

* Rare
* Well-documented
* Scheduled far in advance

Hard fork AIPs must include:

* Rationale
* Migration plan
* Activation height
* Rollback considerations

---

## 7. Immutability Boundaries

The following **cannot be changed** by any AIP:

* Genesis block hash
* Total supply hard cap (100,000,000 AUR)
* Bootstrap emission already mined

Any attempt to modify these constitutes a **new chain**.

---

## 8. Reference Implementation

Each Standards Track AIP must:

* Include a reference implementation
* Pass all existing test vectors
* Introduce new tests if required

---

## 9. Transparency Requirements

* All AIPs are public
* Discussion archives are permanent
* Decisions are documented

No private or emergency changes are permitted.

---

## 10. Conclusion

The AIP framework ensures that Aurum PoW evolves through open, auditable, and community-driven processes while preserving the core principles established at genesis.

---

**Aurum PoW — Upgrade by Consensus, Not by Authority.**
