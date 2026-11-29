# Aggregation

Status: **planned research**.

Potential operations include count, sum, min/max and grouped statistics. Required decisions: grouping schema, input/output types, empty-input behavior, multiplicity treatment, numeric overflow and ordering guarantees.

The current SoA representation may support column-oriented scans, but no aggregation implementation, group index or aggregate planner has been verified. Establish a scalar reference and tests before alternatives such as batching, sorting or hashing.

[Counting](Counting) distinguishes occurrence counts from distinct counts; [Physical Algorithms](Physical-Algorithms) tracks execution research.
