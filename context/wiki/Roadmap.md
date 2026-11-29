# Roadmap

## Next: package the existing reference experiments

1. Extract Cartesian product, union and difference into distinct operator headers.
2. Resolve the duplicate binary helper name union_tables and define the supported public entry points.
3. Remove debug output and redundant copying without changing algorithms silently.
4. Make headers self-contained; verify combined inclusion and a minimal consumer.
5. Add a single repeatable test command and a small operator-chain example.
6. Publish experimental alpha documentation with explicit limitations.

The owner accepted current algorithms as the starting point; this Wiki task does not fix library behavior or create a release.

## Recorded semantic and verification debt

Enforce union's same-order/name/type contract; reject invalid projection schemas; decide bag-correct difference and multi-table association. Expand tests to exact values, empty inputs, duplicates and multi-table cases. Do not silently interpret the current existence-exclusion implementation as bag difference.

## Later research

Preserve reference algorithms while investigating sorting, indexing, representations and physical cost. Counting, aggregation, formal modeling and Datalog follow explicit contracts. No timetable or completed implementation is implied.
