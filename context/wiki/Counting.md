# Counting

Status: **planned research; no counting operator implemented**.

A fixed counting quantifier such as “there exist at least k distinct x satisfying φ(x)” yields a truth value for a fixed k. A numeric counting term returns a number. They are different interfaces and should not be documented as interchangeable.

For bags, count occurrences and count distinct tuples are also different operations. A future contract must say which domain is counted, how multiplicities contribute and how the numeric type handles overflow.

First experiments should separate Boolean thresholds, scalar counts and grouped counts. See [Aggregation](Aggregation). None is currently a released API.
