# Compile-Time Schema

Source: [lattice_storage.hpp](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/lattice_storage/lattice_storage.hpp).

```cpp
Table<Column<"id", int>, Column<"name", std::string>>
```

- FixedString holds a structural string usable as a non-type template argument.
- Column<Name,T> associates a name with a vector element type.
- Table<Cols...> fixes the ordered tuple of column types.
- Column::columnName() is static constexpr and exposes the name as string_view.
- find_column_index<Name,0,Cols...>::value maps a name to a compile-time tuple position.
- std::get<I> provides typed positional access.

The missing-name sentinel is size_t(-1); diagnostic quality is not a dedicated validated interface. Duplicate names are not rejected globally. [Projection](Projection) currently searches by name; its missing-column behavior needs an explicit guard. [Union](Union) checks name membership but copies positionally. [Difference](Difference) checks names positionally.

Compatibility contracts and actual enforcement must therefore be documented per operator. A runtime integer cannot in general select a heterogeneous std::tuple element as a single fixed return type.
