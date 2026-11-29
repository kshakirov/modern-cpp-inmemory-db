# Physical Storage (SoA)

Source: [storage header](https://github.com/kshakirov/modern-cpp-inmemory-db/blob/0db4d19b8ba409657a83f7acd1060a0b979780eb/lib/lattice_storage/lattice_storage.hpp).

A Table owns a std::tuple of Column objects; each Column owns a std::vector<T>. A logical row with index r consists of column[0][r], column[1][r], and so on. It is not stored as a persistent tuple object.

insert_row(Args&&...) uses std::apply and forwarding to append to each column. Column::insert currently accepts its value by value. This is ordinary heap-backed vector storage, not an arena or a chunked layout.

All columns must have equal lengths for row-based operations. Public column vectors allow callers to break that assumption. Insertion has no transaction/rollback mechanism if a later column insertion throws.

Important API detail: Table::size() currently returns the number of columns, not rows. Tests using it must not be described as row-count checks. For a nonempty schema, experiments obtain row count from the first column's vector.

SoA makes homogeneous column scans possible; it does not prove optimal cache behavior or SIMD execution. Sorting, arenas, AoS comparison and allocation measurement are [Physical Algorithms](Physical-Algorithms) research.
