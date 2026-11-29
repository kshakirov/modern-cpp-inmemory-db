# v0.1.0 — Experimental Alpha Readiness

Status: **target, not published by this task**.

Scope: typed column storage, selection, projection, Cartesian product, union and difference experiments.

The owner explicitly accepted preparing an experimental alpha from the current algorithms rather than making full bag-correct difference a prerequisite now. This supersedes the stricter release gate in the imported Wiki task. It does not change the mathematical target or claim the limitations are fixed.

## Before calling the package ready

- [ ] All advertised operators live in library headers, not only test programs.
- [ ] Distinct helper names and one documented include path work together.
- [ ] Headers compile independently and a minimal consumer builds.
- [ ] The test entry point runs the advertised suite with assertions enabled.
- [ ] A small operator-chain example is checked.
- [ ] README states GCC 16/C++26 requirements and actual API.
- [ ] Limitations below are visible in release notes.
- [ ] Release tag/publication is explicitly authorized and performed.

These are a checklist, not an assertion that the current snapshot passes them.

## Accepted experimental limitations to disclose

- Difference is existence-based exclusion, not multiplicity subtraction.
- Union requires identical column order; current name validation does not fully enforce it.
- Projection does not reject a missing attribute.
- Duplicate attribute names, zero-column schemas and some empty/multi-table cases lack a supported verified contract.
- No stable ABI/API, planner, SQL, Datalog, arena or performance guarantee.
- Prototype tests do not establish complete correctness.

If a later release claims bag-correct algebra, those semantic gaps become correctness blockers. See [Current Status](Current-Status) for evidence and [Roadmap](Roadmap) for follow-up work.
