# ADR 0005: Cursor-based SELECT and FETCH over SoA — Draft 0.2

## Date
2026-12-27

## Status
Draft — not accepted

## Goal

Retrieve SELECT results incrementally without materializing a new table.

## Proposed architecture

```text
                 Table (SoA)
                      ↓
              SELECT + Cursor
                      ↓
          TableRef + Indices + Cursor
                      ↓
                    FETCH
                      ↓
              Access to values
```

## Responsibilities

- `Table` owns the source columns.
- `SELECT` searches a source column and finds up to N matching rows.
- `Cursor` stores the continuation position.
- `ResultView` refers to the source table and selected row indices.
- `FETCH` exposes values for selected rows; it need not create physical row objects and may provide references to source values.

## First prototype

- Equality predicate on one column, using the STL.
- Default page size: 10 matches.
- Return fewer than 10 matches at end of input.
- Preserve the existing materializing SELECT.
- Portable standard C++ on macOS and Linux.
- Scenario: `AVG(fare)` for rows with `distance > 5` in NYC Taxi data.

## Invariants and lifetime

- Source values are not copied.
- Cursor is bound to a particular selection.
- ResultView and Cursor do not own the table.
- Source mutations that invalidate iterators or references may invalidate the cursor and fetched references; exact invalidation contract remains to be specified.
- An index cursor remains an alternative for future research.

## Acceptance criteria

- Repeated SELECT/FETCH calls retrieve all matches without duplicates or omissions.
- Empty result, partial page, and end-of-input cases are tested.
- FETCH accesses source values without materializing a new table.
- Existing materializing SELECT behavior remains unchanged.

## Deferred

- Multi-column predicates, projection-specific views, cursor persistence across mutations, JOIN, GROUP BY, SORT, and a general-purpose Volcano engine.

## Relationship to existing work

Issue #2 explores a vectorized lazy operator with C++20 coroutines. Draft 0.2 instead specifies a cursor-based SELECT/FETCH design for the first implementation; the relationship to Issue #2 remains open for review.
