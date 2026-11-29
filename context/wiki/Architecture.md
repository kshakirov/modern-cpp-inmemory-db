# Architecture

The engine separates the meaning of an operation from its execution. Its current boundary is a typed C++ library plus operator experiments embedded in test programs.

```text
Mathematical contract
        ↓
FixedString → Column<Name,T> → Table<Cols...>   compile-time schema
        ↓
Concrete operator instantiation
        ↓
tuple<Column...>, each containing vector<T>     runtime data
        ↓
Materialized result relation
```

- [Mathematical Model](Mathematical-Model) defines tuples, bags and multiplicities.
- [Compile-Time Schema](Compile-Time-Schema) explains names, types and compatibility.
- [Physical Storage](Physical-Storage) owns values and the equal-length-column invariant.
- [Execution Model](Execution-Model) describes loops, copies and result construction.

Schemas do not contain database values. Template instantiation constructs specialized code; it does not execute the runtime query in advance. Source: [storage header](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/lattice_storage/lattice_storage.hpp).

There is no implemented query planner, runtime operator hierarchy, arena, index, SQL front end or Datalog engine at this revision. Their possible roles belong to research. Performance and zero-overhead claims require measurement.
