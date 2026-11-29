# Current Status

Authoritative current-status page for **0db4d19b8ba409657a83f7acd1060a0b979780eb**, inspected 2026-11-29. This snapshot does not automatically track later code changes.

| Feature | Source | Test | Verified status and debt |
| --- | --- | --- | --- |
| Storage/schema | [lattice_storage.hpp](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/lattice_storage/lattice_storage.hpp) | test_templates.C | Working prototype; public vectors; size() counts columns |
| Selection | [select_indices.hpp](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/rel_operator/select_indices.hpp) | test_select_indices.C | Library; existing value tests pass |
| Projection | [project.hpp](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/rel_operator/project.hpp) | test_projection.C | Library; value tests pass; missing target not rejected |
| Cartesian product | [test_cartesian_product_2.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_cartesian_product_2.C) | Same file | Multi-column prototype; duplicate/value test passes |
| Union | [test_union.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_union.C) | Same file | Prototype; size test passes; positional copy/name-membership mismatch |
| Difference | [test_difference.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_difference.C) | Same file | Prototype; size test passes; existence exclusion, not bag subtraction |
| Planner, sorting, arenas | — | — | Planned research |
| Counting, aggregation, Datalog | — | — | Planned research |

Test links and actual execution records: [Tests and Verification](Tests-and-Verification). Passing the current tests does not establish all advertised mathematical contracts.

The source worktree is being packaged separately by the owner. Do not describe those in-progress changes as verified here. [v0.1.0 Readiness](Release-v0.1.0) accepts experimental limitations explicitly; the release has not been published by this documentation task.
