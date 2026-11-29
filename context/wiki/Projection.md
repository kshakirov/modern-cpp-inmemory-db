# Projection

## Contract

π_A(R) has the requested attributes A in the requested order. Projection preserves every input row; tuples that become equal are not deduplicated. The result multiplicity sums the multiplicities of source tuples that project to the same values.

## Implementation and API

Status: **implemented in library; schema validation incomplete**.

Source: [project.hpp](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/rel_operator/project.hpp).

```cpp
template<typename... ColsA, typename... ColsB>
Table<ColsA...> project(const Table<ColsA...>& projection,
                       const Table<ColsB...>& source);
```

The first argument is a table-shaped schema exemplar; its data is ignored. Nested template for loops compare columnName() in if constexpr. A matching source vector is copied into the corresponding result column. Inputs are read through const references.

## Verification

[test_projection.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_projection.C) compiled and ran. It asserts exact id values and exact age/name values in reordered output columns. It also calls select, but does not pass that selection result into project; this is not an end-to-end pipeline test.

An isolated probe confirmed: requesting an absent attribute compiles and leaves its result vector empty.

## Limitations

Missing targets are not rejected, so result columns can have inconsistent row counts. Matching names with incompatible vector types cause assignment diagnostics, not a dedicated contract check. Duplicate names and empty schemas are not validated. No projection view, copy-elision performance claim or measured specialization result. Duplicate-preservation follows the copy algorithm but has no dedicated projection test yet.
