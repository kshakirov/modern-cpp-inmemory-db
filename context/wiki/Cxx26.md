# C++26

The inspected code uses FixedString NTTPs, variadic templates, std::tuple, std::apply, fold expressions, if constexpr and C++26 expansion statements (template for). Runtime values remain in vectors.

Verified toolchain on 2026-11-29: GCC 16.0.1, experimental build 20260315, with -std=c++26. The Makefile selects g++-16. An arbitrary compiler advertising a C++26 mode is not enough: it must implement the expansion-statement form used over std::views::iota.

constexpr permits constant evaluation where required; if constexpr discards the unselected branch for an instantiation. static_assert enforces a compile-time condition. Ordinary assert checks runtime values only when assertions are enabled.

clangd may lag behind the compiler and misparse template for. Editor diagnostics do not replace the verified compiler. No particular newer clangd is claimed to fully support this project's range expansion.

Some headers rely on transitive includes; self-contained-header verification remains packaging debt. [Tests and Verification](Tests-and-Verification) records the actual commands.
