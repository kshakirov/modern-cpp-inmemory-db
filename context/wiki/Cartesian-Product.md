# Cartesian Product

## Contract

R × S has schema LeftCols followed by RightCols, N×M rows and multiplicity m_R(r)·m_S(s) for each pair. A named result needs a policy for colliding attribute names; the prototype does not enforce one.

## Implementation and API

Status: **prototype in test**.

Current source: [test_cartesian_product_2.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_cartesian_product_2.C).

```cpp
template<typename... LeftCols, typename... RightCols>
auto join_two_tables(const Table<LeftCols...>& t1,
                     const Table<RightCols...>& t2);
template<typename SingleTable> auto JoinC1(SingleTable table);
template<typename HeadTable, typename... TailTables>
auto JoinC1(HeadTable head, TailTables... tail);
```

Despite the join names, this is Cartesian product, not predicate join. An empty result of the combined type is populated with nested column expansions and value loops. i==0/j==0 guards avoid appending the same side repeatedly for each opposite column. With valid nonempty schemas and equal column lengths, left values repeat per right row and right sequences repeat per left row. Recursive JoinC1 groups rightward and currently passes tables by value.

## Verification

The current prototype compiled and ran. It checks a 2×5 case with one left and two right columns. A 2×3 case with two columns per side asserts every resulting vector, including duplicate right rows.

The older [test_cartesian_product.C](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/test/test_cartesian_product.C) also compiled and ran: its single-column 1×5 example checks sizes and one lookup. It is historical experimental code, not a second library API.

## Limitations

Still defined in a test file, with debug output and recursive copies. No dedicated three-table or empty-input test; zero-column behavior and name collisions are unspecified. No predicate join, join planner or benchmark. Packaging should preserve the algorithm before changing its strategy.
