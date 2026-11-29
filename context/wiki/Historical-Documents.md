# Historical Documents

Current implementation facts belong to [Current Status](Current-Status). The following research documents remain available at their original page names; their older frontier, toolchain and performance claims are historical, not silently updated specifications.

- [Project Principles](first-approach): original philosophy; the inspected note ends inside a code block and is preserved unchanged.
- [What We Are Building](what_are_we_building): compile-time/runtime vision; its “immediate next problem” predates selection/projection work.
- [Relational Stand v0 — Development Strategy](Relational-Stand-v0-Development-Strategy): minimal algebra stand strategy; its status list predates current operators.
- [C++ Value Semantics, Forwarding and Zero-Overhead Insertion](C---Value-Semantics,-Forwarding-and-Zero‐Overhead-Insertion): preserved published engineering note; proposed performance properties need measurement.
- [Logical Operations and Physical Execution](Logical-Operations-and-Physical-Execution): preserved published summary of ADR 0004.
- [Inventory dated 2026-10-11](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/strategy-handoff-inventory.md): historical snapshot, not the current status matrix.

## ADR chronology (preserved)

1. [0001: Column-oriented tuple storage](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/adr/0001-column-oriented-tuple-storage.md).
2. [0002: Forward declarations and free functions](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/adr/0002-forward-declaration-and-free-functions.md). References the removed Filter experiment.
3. [0003: Physical SoA storage and virtual tuples](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/adr/0003-physical-soa-storage-and-virtual-tuple-problem.md).
4. [0004: Logical operations and physical execution](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/adr/0004-logical-operations-and-physical-execution.md).

No new architectural decision was invented for this documentation reorganization. Historical claims such as automatic SIMD, universal zero cost or all invalid schemas being rejected must not be promoted to current verified guarantees.
