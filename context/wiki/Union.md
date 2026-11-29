# Union

## Contract

Bag union requires compatible schemas and adds multiplicities: m_(R∪S)(t)=m_R(t)+m_S(t). For the current alpha direction, columns must have the same names, types **and order**. Name-based reordering is deferred.

## Implementation and API

Status: **prototype in test; validation incomplete**.

Source: [test_union.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_union.C).

```cpp
template<typename... LeftCols, typename... RightCols>
auto union_tables(const Table<LeftCols...>& l_table,
                  const Table<RightCols...>& r_table);
template<typename SingleTable> auto UnionU1(const SingleTable& table);
template<typename Head, typename... Rest>
auto UnionU1(const Head& head, const Rest&... tail);
```

The implementation copies left columns into result, redundantly copies them again, then inserts each right vector at the beginning of its positional left counterpart. Thus physical row order is right then left for two arguments. No deduplication is performed.

## Verification

The existing test compiled and ran: two rows plus two rows produce a first vector of length four; Table::size()==2 checks columns, not rows. Exact values, all output column lengths, duplicates, empty input and three-table behavior are not asserted there.

Separate compile-only probing confirmed the type static_assert rejects id:int versus id:string. Another probe confirmed that reordered same-typed attributes are accepted but copied by position, producing mislabelled values.

## Limitations

Count checks reject differing counts. Name validation checks membership anywhere on the right, not corresponding positions; it does not enforce the current same-order contract. Types are compared at corresponding positions. Bad schemas may generate extra template errors after the first failed assertion. Requires library extraction, precise validation, removal of debug messages and redundant copying. The name/order probe is a known defect, not supported behavior.
