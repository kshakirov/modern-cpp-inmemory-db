# Issue #10 — Cursor-based SELECT and FETCH over SoA — Architecture Draft 0.2

**State:** OPEN  
**URL:** https://github.com/kshakirov/modern-cpp-inmemory-db/issues/10

## Goal

Retrieve SELECT results incrementally without materializing a new table.

## Architecture

`Table (SoA) → SELECT + Cursor → (TableRef, RowIndices, Cursor) → FETCH → source values`

## Initial scope

- Equality predicate on one column, using the STL.
- Default page size: 10 matches; return fewer at end of input.
- Preserve existing materializing SELECT.
- Portable standard C++ on macOS and Linux.
- First scenario: `AVG(fare)` where `distance > 5` on NYC Taxi data.

## Responsibilities

`Table` owns columns. `SELECT` finds up to N matches. `Cursor` stores continuation position. `ResultView` refers to the source table and indices. `FETCH` exposes source values without copying or requiring physical row objects.

## Invariants and open points

The cursor is tied to a particular selection; the view and cursor do not own the table. Mutations that invalidate iterators/references may invalidate cursor and fetched references; exact contract remains open. Index cursor is deferred. Multi-column predicates, projection views, JOIN, GROUP BY, SORT and general-purpose Volcano execution are out of scope.

## Acceptance

Repeated SELECT/FETCH retrieves all matches without duplicates or omissions; empty, partial-page and end-of-input cases are tested; existing materializing SELECT remains unchanged.

## Related work

Issue #2 explores a vectorized lazy operator using C++20 coroutines. Draft 0.2 specifies cursor-based SELECT/FETCH for the first implementation; relationship remains open for review.
