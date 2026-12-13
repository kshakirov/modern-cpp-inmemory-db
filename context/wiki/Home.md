# Modern C++ In-Memory DB

An experimental embedded C++ relational engine: schemas are known at compile time; finite data lives at runtime in typed column vectors (SoA). Bags/multisets are the target semantic model. Current implementations and experiments do not yet satisfy every target contract.

```text
Relational contract → compile-time schema → typed operator
                                            ↓
                                  runtime SoA → result
```

Start with [Current Status](Current-Status) and [v0.1.0 Readiness](Release-v0.1.0). This is a release target, not a published release.

- [Architecture](Architecture): mathematical model, schemas, storage, execution.
- [Relational Algebra](Relational-Algebra): five operator contracts and their actual implementations.
- [Finite Model Theory](Finite-Model-Theory): logical foundations and planned research.
- [Engineering](Engineering): C++26, tests, physical algorithms.
- [Experiments and Benchmarks](Experiments): measured results, setup, and limitations.
- [Development](Development): roadmap, readiness, historical research and publication.

Current English pages are authoritative for the inspected revision. Russian research notes remain accessible through [Historical Documents](Historical-Documents). See [Wiki Maintenance](Wiki-Maintenance) for source and publication rules.

Кратко: это исследовательский стенд. Проверенные возможности и ограничения собраны в Current Status; планы не выдаются за готовый код.
