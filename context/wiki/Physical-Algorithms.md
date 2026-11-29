# Physical Algorithms

Status: **reference implementations plus deferred research**.

[ADR 0004](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/adr/0004-logical-operations-and-physical-execution.md) separates semantics from physical execution. Selection currently constructs selected rows in an empty result; copying and compacting is a candidate alternative, not an implemented automatic choice.

Research questions:
- Index vector versus masks; materialization versus views.
- Selectivity, allocation volume, contiguous scans and branch behavior.
- Sorting, including multi-key sort; sorted versus hashed access.
- AoS versus SoA, arenas, chunked storage and tuple views.
- Batched execution, SIMD, pipeline fusion and generated machine code.

No arena, chunked table, sorting operator, physical planner or cost model exists in the inspected code. A contiguous vector is not evidence that all operations vectorize or are cache-optimal. Preserve the reference, measure, state a hypothesis, then compare algorithms under the same semantic contract.
