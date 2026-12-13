# Test-only CSV dependency

Upstream: https://github.com/ben-strasser/fast-cpp-csv-parser

Pinned commit: `574a9fe4d323ba63416877a4a5fe59088d37aa34`.

License: BSD-3-Clause; see LICENSE. csv.h is copied without modifications.

Used only by tests and data-loading experiments. It is not a dependency of the
database library. A project-owned parser is planned later.

From a source file under test/, include:

```cpp
#include "../third_party/fast-cpp-csv-parser/csv.h"
```

Build CSV consumers with `g++-16 -std=c++26 -pthread ...`.
