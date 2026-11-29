# Finite Model Theory

Status: **mathematical background and planned research**.

The engine currently evaluates a small collection of typed relational operations. It is not a model checker or a Datalog interpreter.

Classical finite relational structures interpret relation symbols as sets of tuples over a finite domain. This project targets bags instead, so multiplicity-sensitive operators need an explicit extension of classical set semantics. Do not transfer set identities to bag implementations without checking them.

- [First-Order Logic](First-Order-Logic): logical reference point.
- [Counting](Counting): distinguish threshold quantifiers from numeric counts.
- [Aggregation](Aggregation): planned grouped computations.
- [Datalog](Datalog): future recursion and fixed-point evaluation.

These pages describe the intended questions, not executable features. [Mathematical Model](Mathematical-Model) and operator pages govern current claims.
