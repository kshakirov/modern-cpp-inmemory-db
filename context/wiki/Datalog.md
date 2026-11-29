# Datalog

Status: **future stage; no rules, recursion or fixed-point executor implemented**.

The intended route is from correct finite relational operators to rules and recursive evaluation. Classical positive Datalog uses set-valued relations and reaches a least fixed point over a finite domain.

A bag-based recursive interpretation needs a separate contract: repeated derivations can grow multiplicities even when no new tuple appears. Termination under set semantics does not establish termination of unrestricted bag recursion. Negation and difference introduce further conditions and are not settled here.

Future work: choose semantics, then define rule typing, evaluation order, duplicate handling, termination assumptions and small executable tests. SQL remains a separate research direction.
