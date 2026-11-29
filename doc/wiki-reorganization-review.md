# Wiki reorganization review — 2026-11-29

## Scope and evidence

Documentation only. Source reviewed: `0db4d19b8ba409657a83f7acd1060a0b979780eb` (dev, fast-forward pull reported up to date). Work is isolated on `docs/wiki-architecture`; the owner's concurrent operator packaging is not included or described as completed.

Live Wiki reviewed at `2ddd64102e780aa60cf9823e3c52b2aa15a0746d`. It contained six pages. The main repository had four page copies and a new input task; it was not a complete or automatically published Wiki mirror. Source-of-truth and old-to-new mapping are documented in [Wiki Maintenance](../context/wiki/Wiki-Maintenance.md).

Inspected Sclerotix Wiki's kernel.md for responsibility-based explanation. No HTTP architecture or guarantees were transferred.

## Deliverable

28 new/updated current pages, including Home and _Sidebar, plus three verbatim imports from the published Wiki. Existing principles, vision, local strategy file and ADRs remain unchanged. GitHub-compatible flat page slugs are used consistently. Current Status is the only current implementation matrix.

Sections: Architecture; Relational Algebra; Finite Model Theory; Engineering; Development. Future topics are marked research/planned. English is primary; historical Russian material remains accessible.

## Verification

- Independently compiled and executed all seven existing test programs and the legacy main on GCC 16.0.1 / C++26, assertions enabled: passed.
- Temporary probes confirmed missing projection attribute, positional union reordering defect and difference multiplicity discrepancy.
- A compile-negative union probe failed the expected type static_assert.
- Checked 86 relative page links and all pinned project source paths: no broken targets.
- Existing historical note first-approach ends inside a code fence; preserved rather than silently rewriting research.
- Current README still contains outdated GCC 15/lazy execution/strong validation claims; recorded, not edited.
- GitHub release listing returned no releases during this review.
- GitHub Wiki rendering and links after publication remain unverified until an approved push.

No source, tests, build scripts, mathematical definitions or APIs were changed. Diagnostic probes are outside tracked source.

## Alpha policy and remaining work

The owner explicitly accepted current algorithms for an experimental alpha. Accordingly, the strict original “all operators bag-correct before v0.1.0” gate is superseded for this alpha. The Wiki states the gap instead of fixing code or claiming full bag correctness.

Remaining packaging checks: extract three test-local operators; resolve helper-name collision; validate combined and standalone headers; introduce a repeatable test entry point and example; update README and release notes. Known semantic debt includes union name/order validation, absent projection targets, difference multiplicities and multi-input association. These limitations must remain visible.

## Publication

The reviewed page bundle is prepared in the separate Wiki checkout. Publication is a separate git push and requires explicit owner approval per the imported task. No external Wiki write or release tag is performed by this documentation task.

Suggested review entry points: [Home](../context/wiki/Home.md), [Current Status](../context/wiki/Current-Status.md), [v0.1.0](../context/wiki/Release-v0.1.0.md). The complete inventory/mapping and publication steps are on [Wiki Maintenance](../context/wiki/Wiki-Maintenance.md).
