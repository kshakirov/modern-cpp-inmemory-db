# Difference

## Contract and actual behavior

Target bag difference: m_(R−S)(t)=max(0,m_R(t)−m_S(t)). Schemas should match by count, names, types and, for the current alpha direction, order.

Status: **prototype in test; partially correct relative to the bag target**.

Current behavior is existence-based exclusion: keep a left tuple only if no equal tuple occurs on the right. One right occurrence removes **all** equal left occurrences. This is not EXCEPT ALL / bag subtraction, and it is not a fully set-valued EXCEPT either: unmatched duplicate left tuples remain duplicated.

The owner accepts documenting this existing behavior as experimental alpha debt rather than changing the algorithm during Wiki work.

## Implementation and API

Source: [test_difference.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_difference.C).

```cpp
template<typename... LeftCols, typename... RightCols>
auto union_tables(const Table<LeftCols...>& l_table,
                  const Table<RightCols...>& r_table);
template<typename SingleTable> auto DifferenceD1(const SingleTable& table);
template<typename Head, typename... Rest>
auto DifferenceD1(const Head& head, const Rest&... tail);
```

The binary helper is still named union_tables and conflicts with the union prototype if extracted unchanged. It copies left data twice. For every left row and column, it gathers matching right row indices into a set. It intersects the per-column sets within each left-row group using a separate output set. A nonempty intersection records the **left** row index. Recorded indices are erased from every result vector in descending order.

Recursive DifferenceD1 means R−(S−T), not (R−S)−T. Difference is not associative. Two inputs are the only tested interface.

## Verification

The existing test compiled and ran: three left rows and three right rows leave a first column of length one. It does not assert the remaining values or the second column.

A separate runtime probe confirmed the multiplicity discrepancy: left {1,1}, right {1} returns empty, whereas bag difference must return {1}.

## Limitations

Explicit type compatibility checking has not been carried over into this prototype; comparisons constrain compilability incidentally. Positional name/count assertions exist, with inaccurate diagnostics. Zero-column tables fail at get<0>; empty row inputs are not covered by the checked-in test. Debug output, redundant copies, unverified exception behavior and general input-length assumptions remain. [Roadmap](Roadmap) records the work without silently changing semantics.
