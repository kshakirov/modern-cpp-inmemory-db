# Engineering Report — Scalar Aggregations & First Real-Data Benchmark

**Project:** Modern C++ In-Memory DB  
**Date:** 2026-12-13  
**Status:** Initial experimental report; measurements are preliminary.

## 1. Scope

First scalar aggregation experiments on a real-world CSV dataset loaded into the engine's typed, column-oriented SoA representation.

Implemented locally: **COUNT, SUM, MIN, MAX**. Checked signatures: `Count` returns `std::size_t`, `Sum<Name, T>` returns `T`, and `Min<Name, T>` / `Max<Name, T>` return `std::optional<T>`. MIN/MAX empty-input checks pass. COUNT was exercised separately; the CSV benchmark times SUM/MIN/MAX only.

Source snapshot: local working tree based on `bcccf6350b4ac3262188eb5f7998cb373bc06b6f`, with uncommitted aggregation and benchmark changes. This is not the released alpha implementation.

## 2. Semantic decisions

- `COUNT(empty) = 0`.
- `SUM(empty) = 0` (additive identity).
- `MIN(empty)` and `MAX(empty)` have no value and use `std::optional<T>`.
- `AVG(empty)` should likewise represent absence; its result type is still to be settled.
- `std::optional` describes an absent scalar result, not SQL-style NULL storage in the columnar engine.

## 3. Experimental setup

- Source: NYC Taxi CSV extract.
- Scale: **999,999 data records plus one header line** in `data/nyc-yellow-taxi-2025/trips_1M.csv` (approximately 1M rows).
- CSV SHA-256: `9adf13fd85d624cc5daa3d139bc7509eeec43580cfa3c43b0050d664e796ec52`.
- Storage: typed SoA columns backed by `std::vector`.
- Source dataset: [NYC 2025 Yellow Taxi Trip Data](https://data.cityofnewyork.us/Transportation/2025-Yellow-Taxi-Trip-Data/irx2-vgm4).
- CPU: Intel Core i7-7820HQ @ 2.90 GHz; Linux x86-64.
- Compiler: experimental GCC 16.0.1, 20260315 build.
- Verified command: `g++-16 -std=c++26 -O2 -pthread test/aggregation/test_sum.C -o /tmp/db-test-sum-review`.
- CSV parser: fast-cpp-csv-parser, commit `574a9fe4d323ba63416877a4a5fe59088d37aa34`, used only for tests/import experiments.
- Loaded fields: `VendorID` (int), `passenger_count` (int), `trip_distance` (double). SUM/MIN/MAX operate on `trip_distance`, stored as `distance`.
- Timing uses `std::chrono::steady_clock`, truncated to integer milliseconds, with results printed after measurement. Loading includes row parsing and insertion; opening the CSV and reading its header are excluded.
- Each operation is timed once per process; no controlled cache state, frequency, or repeat-trial protocol. Historical runs below do not have individually recorded compiler flags.

## 4. Measurements

| Operation | Earlier run | Later optimized run | Reported result |
| --- | ---: | ---: | ---: |
| CSV load into SoA | 4136 ms | 234 ms | ~1M records |
| SUM | 3 ms | 0 ms (integer-ms display) | 3.29076e+06 |
| MIN | 4 ms | 1 ms | 0 |
| MAX | 4 ms | 1 ms | 4020.04 |

An earlier loading run took 4103 ms, with SUM taking 4 ms. Another intermediate run reported 4136 ms loading, SUM 3 ms, MIN/MAX 4 ms.

These are historical observations supplied in the draft, not a controlled before/after comparison. A review run with the command above produced load 216 ms, SUM 0 ms, MIN 3 ms, MAX 3 ms; the same displayed aggregate results were observed. Independent CSV validation is recorded below.

Independent validation with Python's `csv.DictReader` counted 999,999 records and found SUM approximately `3290759.75999988`, MIN `0.0`, MAX `4020.04`. SUM agrees with the C++ output at its displayed precision; this is not a bitwise floating-point equivalence check.

The observed load-time ratio is **4136 / 234 ≈ 17.7×**. This is a comparison of observed runs, **not** proof of a particular optimization's effect.

**Important:** `0 ms` is a limitation of integer-millisecond reporting; it is **not** a zero-duration operation. Timing needs higher resolution and repeated trials.

## 5. Initial interpretation

- The operators execute scans over the selected contiguous column on this dataset; the timings are preliminary observations.
- Current measurements are encouraging but insufficient to establish peak memory bandwidth, vectorization, or scaling behavior.
- CSV parsing/loading dominates elapsed time in the recorded runs.
- A batch loader may improve throughput, but batching alone does not guarantee a speedup. Reserve strategy, allocations, parsing cost, and memory copies need separate measurement.

## 6. Architectural direction

Proposed follow-up direction, not an implemented or benchmarked persistence API:

```text
CSV --(temporary import adapter)--> typed SoA --> relational operators
                                       |
                                       v
                                  Avro export

Avro import -----------------------> typed SoA
```

- CSV import is required for the engine, but the first experiment may use an existing parsing library.
- CSV export remains a future engine capability.
- **Avro OUT, then Avro IN** are the intended next persistence milestones.
- Standard Avro object container files are record-oriented; serializing SoA to Avro is a representation conversion, not a raw dump of column-vector memory.
- The CSV/Avro adapters should not determine the internal table or relational operator architecture.

## 7. Next experiments

1. Complete `AVG` and verify empty-input semantics.
2. Preserve a committed source snapshot and dataset checksum alongside the setup recorded here.
3. Repeat SUM/MIN/MAX measurements using sub-millisecond timing and multiple runs; consume results to prevent accidental elimination.
4. Measure load/parse separately from query execution, and compare input sizes (e.g., 1M, 5M, 10M).
5. Implement Avro export/import and verify SoA → Avro → SoA round-trip.
6. Investigate batch loading and allocation/memory behavior only after establishing a reproducible baseline.

## 8. Open questions

- Which compiler optimization flags produced each historical measurement?
- Was the loader changed, or only the compilation mode?
- How should numeric constraints, conversions, overflow, NaN, and reduction ordering be specified?
- How should `AVG` select its output type for integral inputs?
