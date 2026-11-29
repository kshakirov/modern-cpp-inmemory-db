# First-Order Logic

Status: **background; no FO parser/evaluator implemented**.

Relational atoms describe membership; conjunction combines conditions and existential quantification hides witnesses. Over classical set relations, selection, projection and product provide a useful executable counterpart for parts of this reasoning. Negation/difference requires care about the domain and query fragment.

Our bag model changes how witnesses and repeated tuples contribute. Classical FO truth is Boolean and does not by itself specify output multiplicities. Translating formulas into this engine therefore needs an explicit bag contract.

Next research: write down the supported logical fragment, schema transformations and multiplicity rules before claiming an FO query language. See [Counting](Counting) and [Datalog](Datalog).
