# Execution Model

Current execution is synchronous and materializing. Runtime vectors supply the data; compiler-generated typed code performs the loops. There is no general query interpreter or lazy query pipeline.

Responsibilities:
- Storage owns column values.
- Schema mechanisms resolve names and positions at compile time.
- Operators select, copy, repeat, append or erase runtime values.
- Tests instantiate operators and inspect selected results.

Selection builds row indices, then appends selected cells into an empty table. Projection copies chosen whole vectors. Cartesian product repeats column values to form all row pairs. Union copies left data and prepends right data. Difference copies left data, finds matching right rows and erases selected left positions in reverse order.

The same mathematical operator may have multiple physical algorithms. [ADR 0004](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/doc/adr/0004-logical-operations-and-physical-execution.md) records this distinction: preserve a reference implementation; defer planning and cost-based strategy selection. Views, masks, compaction alternatives and fusion remain research.

Only selection and projection are exposed in operator headers at the inspected revision. Other implementations are test-local; see [Current Status](Current-Status).
