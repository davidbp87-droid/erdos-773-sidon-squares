# Results #773 (2026-12-26)

Explicit Sidon subsets of {1^2,...,N^2} (roots listed in witnesses.json):

- S(150) >= 55
- S(200) >= 66
- S(300) >= 84
- S(400) >= 100
- S(500) >= 115
- S(1000) >= 170

No exact value is claimed. a(78) was not determined: exhaustive DFS,
candidate-filtering DFS, prefix-bound DFS and MILP (HiGHS) searches for a
36-set in roots 1..78 were inconclusive within budget. Heuristic search for
S(100)>=43 reached collision cost 1 repeatedly but found no witness; no
claim is made for N=100.
