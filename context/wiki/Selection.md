# Selection

## Contract

σ_P(R) has the same schema as R. Its multiplicity is m_R(t) when P(t) holds and zero otherwise. The current predicate is equality of one named column to a supplied value. Selected source order is preserved physically.

## Implementation and API

Status: **implemented in library**.

Source: [select_indices.hpp](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/rel_operator/select_indices.hpp).

```cpp
template<FixedString TargetName, typename... Cols, typename T>
RowIndices select_indices(const Table<Cols...>& table, const T& val);

template<typename... Cols>
void materialize(const Table<Cols...>& original_table,
                 Table<Cols...>& result_table, const RowIndices& indices);

template<FixedString TargetName, typename... Cols, typename T>
Table<Cols...> select(const Table<Cols...>& table, const T& val);
```

RowIndices is vector<size_t>. Repeated std::find calls collect all matching positions. materialize expands the column loop with template for and appends indexed values using at(). select creates an empty same-schema table and invokes both stages.

## Verification

[test_select_indices.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_select_indices.C) compiled and ran with assertions enabled. Covered: zero, one and two matches; indices 0 and 2 for repeated id=1; exact result values in both columns; empty materialization and one-row result.

## Limitations

No general predicate API or missing-name diagnostic contract. materialize appends to an existing result rather than clearing it; select supplies an empty result. Input column lengths and index validity matter. No measured optimized executor, planner or result view. The header's old comment saying the algorithm is left for an experiment is stale.
