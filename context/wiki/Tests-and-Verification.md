# Tests and Verification

Inspected source revision: 0db4d19b8ba409657a83f7acd1060a0b979780eb. Verification date: 2026-11-29. GCC 16.0.1 experimental, -std=c++26; runtime assertions enabled.

## Existing tests actually executed

| Program | Result | Coverage boundary |
| --- | --- | --- |
| test/test_templates.C | Passed | Existing storage/template experiment |
| test/test_select_indices.C | Passed | Zero/one/multiple matches; exact selected columns |
| test/test_projection.C | Passed | One column; reordered multi-column values |
| test/test_cartesian_product.C | Passed | Historical single-column 1×5 |
| test/test_cartesian_product_2.C | Passed | 2×5 sizes; full 2×3 values with duplicates |
| test/test_union.C | Passed | Column count and first-vector row count |
| test/test_difference.C | Passed | First-vector remaining row count |
| bin/main.C + lattice_storage.C | Built and ran | Legacy executable smoke test |

Each test was independently compiled into a temporary directory, then executed. For example:

```sh
g++-16 -std=c++26 test/test_projection.C -o /tmp/ra-projection
/tmp/ra-projection
```

Current Makefile targets are all, test_template, test_select_indices, test_projection, test_cartesian, test_union and test_difference. They compile executables; they do not run a unified suite. The coroutine target refers to an unavailable/malformed source name and is not a supported verified command.

## Separate diagnostic probes

Temporary probes outside tracked source confirmed:
- Projection of a missing attribute compiles and produces an empty column.
- Union of swapped same-typed named attributes compiles and copies the wrong positional values.
- Union of id:int and id:string fails its type static_assert.
- Difference of left {1,1} and right {1} returns empty, confirming non-bag subtraction.

These probes establish limitations, not full correctness. They were not added to the test suite. Runtime tests including test-local functions renamed the included main; the compiler warned about that renamed function's missing explicit return. The probe entry points did not call it.

No comprehensive property-based tests, nuXmv model, sanitizer campaign, assembly inspection or benchmark was performed for this review. Missing coverage includes empty inputs, three-table composition, full union/difference values and invalid-schema diagnostics. See operator pages for exact scope.
