# Relational Algebra

Each page distinguishes the mathematical target, current API, physical execution, verified tests and limitations.

| Operator | Purpose | Current location |
| --- | --- | --- |
| [Selection](Selection) σ | Keep rows satisfying a condition | Library |
| [Projection](Projection) π | Keep chosen attributes | Library, incomplete validation |
| [Cartesian Product](Cartesian-Product) × | Form all row pairs | Test prototype |
| [Union](Union) | Concatenate compatible bags | Test prototype |
| [Difference](Difference) | Subtract compatible bags | Test prototype; different current multiplicity semantics |

The current SQL-free C++ interface is experimental. The identifier select denotes the project's equality-based selection helper, not a complete SQL SELECT implementation.

Release policy and known gaps: [v0.1.0 Readiness](Release-v0.1.0). Operator names in prototypes are not promises of a stable public API.
