# Modern C++ In-Memory Relational Algebra Query Engine

**English** | [Русский](README.ru.md)

## 🎯 Manifesto and philosophy

This project is an engineering and research laboratory for a strongly typed, in-memory relational algebra engine. It draws on fundamental computer science, Alexander Stepanov's ideas on generic programming, Bjarne Stroustrup's systems pragmatism, and Bob Harper's perspective on types and static verification.

We explore the path:

**Mathematics → Types → Algorithms → Memory → Machine code**

Our goal is to understand what a relational computing machine can look like when its structure is known to the compiler.

### 🏛️ Development principles

1. **Relational algebra first.** Mathematical semantics define operations; data structures and algorithms provide their physical execution.
2. **Avoid mandatory OOP overhead.** The computational core requires no virtual hierarchies or runtime type erasure. Data and algorithms are orthogonal.
3. **Work with the hardware — “Tango & Cash.”** Storage currently uses SoA (Structure of Arrays). We investigate memory locality, caches, allocations, vectorization, and abstraction costs through measurements and generated machine code.
4. **Take types seriously.** Schemas are C++ types. Column names and value types are known at compile time; operation compatibility should be checked there wherever possible. The alpha's checks remain incomplete.
5. **Correctness before optimization.** Establish a reference implementation, then investigate alternative physical algorithms while preserving the mathematical contract.
6. **Use a formal foundation.** Finite model theory, first-order logic, relational algebra, and type theory are design tools. Property-based testing and model checking are part of the research programme.

## 🧮 Mathematical core

| Operator | Notation | Purpose |
|---|---|---|
| Selection | σ | Select tuples satisfying a condition |
| Projection | π | Select attributes |
| Cartesian product | × | Construct pairs of tuples |
| Union | ∪ | Combine relations |
| Difference | − | Subtract one relation from another |

The target model is finite **multisets of tuples (bag semantics)**: duplicate tuples and their multiplicities matter. Each operator needs a precise mathematical contract, separate from its physical implementation.

The experimental alpha does not yet implement this model completely: difference currently excludes every left-hand row that has a matching right-hand row, rather than subtracting multiplicities.

## 🏗️ Architecture

```text
Relational algebra
        ↓
Compile-time schema
        ↓
Typed C++ operators
        ↓
Physical SoA storage
        ↓
Runtime algorithms
        ↓
Hardware
```

Schemas are represented by types:

```cpp
Table<
    Column<"name", std::string>,
    Column<"age", int>
>
```

A table owns a tuple of columns; each column owns a `std::vector<T>`. Names and types participate in compilation, while values remain ordinary runtime data. Columns are expected to have equal lengths.

The current operators materialize their results. Logical operations define semantics rather than a particular physical algorithm. Streaming, coroutines, alternative algorithms, and a future planner remain research directions.

```text
lib/
├── lattice_storage/
│   └── lattice_storage.hpp
└── rel_operator/
    ├── rel_operator.hpp       # All operators
    ├── select_indices.hpp     # Selection indices and materialization
    ├── project.hpp
    ├── cartesian_product.hpp
    ├── union.hpp
    └── difference.hpp
```

Include individual operator headers or use the common header:

```cpp
#include "lib/rel_operator/rel_operator.hpp"
```

## 🚧 Current stage

[**v0.1.0-alpha.1 — experimental relational algebra core**](https://github.com/kshakirov/modern-cpp-inmemory-db/releases/tag/v0.1.0-alpha.1) is published. All five operators have library headers and executable tests. The API is experimental.

Known limitations:

- Difference uses existence-based exclusion rather than bag subtraction.
- Union and difference require matching schemas in the same column order; schema validation remains incomplete.
- Projection does not reject a missing attribute.
- Duplicate attribute names, zero-column schemas, and some empty or multi-table cases still need investigation.
- The current tests do not establish complete mathematical correctness or performance guarantees.

Next steps are to refine contracts and tests, consolidate the public API, and preserve a reference executor for later experiments. SQL, Datalog, and planning are not implemented.

## 🛠️ Build and test

The current build uses **`g++-16` and `-std=c++26`**, including `template for` expansion statements. It requires a compiler build supporting the expansion forms used here.

```sh
make all
make test
```

`make test` compiles the five operator tests. Run the checks separately:

```sh
./test/test_select_indices &&
./test/test_projection &&
./test/test_cartesian_product_2 &&
./test/test_union &&
./test/test_difference
```

## 🔬 Research programme

**Finite model theory and logic.** Study the relationship between relational algebra and first-order logic, with explicit attention to set versus bag semantics. Explore counting, aggregation, expressive power, recursion, fixed points, Datalog, and computational complexity.

**C++ and physical execution.** Investigate templates, non-type template parameters, compile-time computation, and specialization. Inspect what remains of each significant abstraction after compilation.

**Comparative analysis.** Haskell (HINQ) informs our study of laziness and query composition; Rust, ownership and abstraction costs; Go, streaming and execution models. The comparison serves our understanding of computation.

## 📚 Documentation

The [project Wiki](https://github.com/kshakirov/modern-cpp-inmemory-db/wiki) follows:

**Architecture → Relational Algebra → Finite Model Theory → Engineering → Development**

Architectural decisions live in [doc/adr](doc/adr); Wiki sources are in [context/wiki](context/wiki).
