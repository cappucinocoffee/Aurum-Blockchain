Contributing to Aurum PoW

Thank you for your interest in contributing to Aurum PoW.

Aurum is an experimental Proof-of-Work blockchain focused on scarcity, auditability, and long-term stability.
Because of this, contributions are welcomed — but not all changes are treated equally.

Please read this document carefully before submitting any contribution.

🧭 Guiding Principles

All contributions must respect the following principles:

Consensus first
Consensus rules are sacred. Convenience is not.

Determinism over performance
A slower deterministic system is preferred over a faster ambiguous one.

Clarity over cleverness
Readable, auditable code beats micro-optimizations.

No hidden changes
Any consensus-impacting change must be explicit and reviewable.

📌 What You Can Contribute
✅ Welcome Contributions

Bug fixes

Code cleanup and refactoring (non-consensus)

Test improvements

Documentation improvements

Performance optimizations outside consensus

Tooling (scripts, CI, benchmarks)

⚠️ Restricted Contributions (Require AIP)

The following require an Aurum Improvement Proposal (AIP):

Changes to consensus rules

Emission logic

Difficulty adjustment

Transaction format

Privacy mechanisms

Hard fork / soft fork logic

See: AIP.md

Pull requests that change consensus behavior without an AIP will be rejected.

🧱 Code Structure Rules

Consensus code must be isolated

No logging

No networking

No randomness

No system time access

Miners must never enforce consensus

Miners submit blocks

Nodes decide validity

Node is the final authority

Violations of these rules will block a merge.

🧪 Testing Requirements

All new features must include tests

All existing tests must pass

Consensus changes must include:

Deterministic test vectors

Clear before/after behavior

🧾 Commit Guidelines

Use clear, descriptive commit messages

One logical change per commit

Avoid mixing refactors with behavior changes

Example:

consensus: fix difficulty adjustment overflow

🔍 Code Review Process

Open a pull request

Explain what and why, not just how

Address review comments publicly

Consensus-affecting changes require extra review time

There are no emergency merges.

🛑 What Will Not Be Accepted

Obfuscated code

Undocumented magic constants

Consensus shortcuts

Closed-source dependencies

“Temporary” hacks in consensus code

⚖️ License

By contributing, you agree that your contributions are licensed under the same license as this project (MIT License).

🧠 Final Note

Aurum is designed to last.

If a change makes the protocol more complex, more fragile, or harder to audit —
it is probably the wrong change.

Aurum PoW — Build Slowly. Break Nothing.