# Erdős #773 — Sidon subsets of the first N squares: improved lower bounds

Let S(N) (also a(N)) be the largest size of a Sidon subset of
{1^2, 2^2, ..., N^2}, all pair sums x^2+y^2 with x<=y distinct.
Erdős asked whether S(N)=N^{1-o(1)}.

## Claim (finite, explicit witnesses)

- S(150) >= 55
- S(200) >= 66
- S(300) >= 84
- S(400) >= 100
- S(500) >= 115
- S(1000) >= 170

Roots are in `results/witnesses.json`. Each witness is checked directly from
the definition by `verify.py` (pair sums) and independently by
`verify_second.py` (differences of squares), with negative controls
(1^2+8^2=4^2+7^2 collision; duplicated root). No exact value, no asymptotic
claim, and no claim for a(78) or S(100) is made.

## Prior work and novelty caveats (honest declaration)

This problem is NOT untouched. Located prior work, searches dated
2026-12-26 (not priority proofs):

- OEIS A390813: published b-file ends at a(68)=32. Pending OEIS draft by
  Stefan Creadore (24 Nov 2026) gives a(69..76)=32,33,33,33,34,34,35,35,
  certificates in github.com/Eldergenix/a390813-certificates.
- teorth GitHub issue 2026-12-24 claims a(77)=35 with exhaustive searches;
  no claim of a(78) was located on 2026-12-26.
- Erdős Problem a Day has prior #773 material, including exact values to
  a(71) conditional on the OEIS prefix and a VERIFIED submission reviewed
  2026-12-21 (Tyler Holland) claiming a fixed power saving
  F(N)<N^{1-10^{-120}} for large N, disproving N^{1-o(1)} as formalised.
  Hence the preference "no Erdős Problem a Day submission" FAILS here.
- SciNet-listed investigation (Roman Labs, 2026-07-27) gave certified lower
  bounds S(100)>=42, S(150)>=54, S(200)>=65, S(300)>=80. The witnesses here
  improve the last three by +1, +1 and +4 respectively, and add N=400,500,
  1000 values for which no prior bound was located in the dated search.
  A recursive/heuristic bound may exist without being indexed; novelty is
  therefore stated only relative to sources located on 2026-12-26.

## Method

Min-conflicts local search (`search_min_conflicts.c`): start from a greedy
low-collision set of K roots in 1..N, repeatedly replace a root involved in
a pair-sum collision by the replacement minimising new collisions (with
noise/tie-breaking), restarting as needed. Collision cost 0 is a witness.
Search was run with `nice -n 10`. Verification does not depend on the
search: the JSON witnesses alone prove the bounds.

## Reproduce

    python3 verify.py
    python3 verify_second.py

Both print PASS. Clean-copy check was run from a fresh copy of this
directory (see results/clean_copy.txt).

## Disclosure

David Balsa <davidbp87@gmail.com> authorised this work but did not
personally check the mathematics. AI assistance: Muse (Meta) Spark 1.3.
No peer review. Intended repository: erdos-773-sidon-squares under
github.com/davidbp87-droid. Not published/emailed at packaging.
