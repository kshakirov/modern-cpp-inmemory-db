# Mathematical Model

A schema is an ordered collection of named typed attributes. A tuple assigns one value to each attribute. The logical identity of an attribute is its name and type; current union/difference experiments additionally require matching positions for reliable execution.

The target relation model is a finite bag. For tuple t, m_R(t) is its nonnegative integer multiplicity in R. Equal tuples may occur repeatedly; insertion does not deduplicate them.

- Selection retains the multiplicity of tuples satisfying its predicate.
- Projection sums multiplicities of tuples with the same projected values.
- Cartesian product multiplies input multiplicities, assuming the combined schema is well-defined.
- Bag union adds multiplicities.
- Bag difference uses max(m_R(t) − m_S(t), 0).

These are contracts, not a statement that every current operator is correct. [Difference](Difference) currently implements existence-based exclusion instead of bag subtraction.

Vectors also impose a physical row order. Some implementations preserve or choose that order, but abstract bags do not require it. Attribute-name uniqueness and equal column lengths are intended schema/storage assumptions, not comprehensive enforced invariants. Zero-column relations are not a supported tested contract.

Classical set relations differ from bags; see [Finite Model Theory](Finite-Model-Theory).
