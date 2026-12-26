# Erdős Problem #971 — exact census of least primes in residue classes, d ≤ 10⁵

**Partial result only (finite data).** This does not solve Erdős Problem
#971 and is not a prize claim.

## Problem

Let p(a,d) be the least prime congruent to a (mod d). Does there exist
c > 0 such that, for all large d, p(a,d) > (1+c)·φ(d)·log d for
≫ φ(d) many values of a (coprime to d)? (erdosproblems.com/971, checked
2026-12-24; open. Erdős proved this for an infinite sequence of d, and
the complementary statement with p(a,d) < εφ(d)log d for ≫_ε φ(d) many a.)

## What was computed

Exact p(a,d) for **every** d ≤ 100,000 and every a coprime to d
(≈ 3.04·10⁹ pairs summarized per d in `census.csv`: φ(d), max_a p(a,d),
argmax, and counts of a with p(a,d) > (1+c)φ(d)log d for
c ∈ {0, 0.1, 0.25, 0.5, 1, 2}). FNV-1a64 digest over all (d,a,p(a,d))
triples in order: `cfcc419016736dd4`.

Minimum proportions #{a : p(a,d) > (1+c)φ(d)log d}/φ(d) over d in ranges
(full table in `analysis.txt`):

| range | c=0 | c=0.1 | c=0.25 | c=0.5 | c=1 | c=2 |
|---|---|---|---|---|---|---|
| [1000, 10000] | 0.1861 (d=3150) | 0.1528 (3150) | 0.1111 (1260) | 0.0799 (1008) | 0.0250 (1386) | 0.0028 (1386) |
| [10000, 50000] | 0.2138 (11550) | 0.1879 (11550) | 0.1629 (11550) | 0.1083 (11550) | 0.0551 (10710) | 0.0136 (12558) |
| [50000, 100000] | 0.2434 (60060) | 0.2194 (60060) | 0.1833 (60060) | 0.1286 (60060) | 0.0698 (60060) | 0.0189 (66990) |

Mean proportions on [50000,100000]: 0.319 (c=0), 0.285 (c=0.1),
0.242 (c=0.25), 0.185 (c=0.5), 0.108 (c=1), 0.037 (c=2).
The worst moduli are highly composite (60060, 11550, 30030, …), as
expected. Largest ratio max_a p(a,d)/(φ(d)log d) for d ≤ 10⁵ is
20.3548 at d = 97259, a = 75352, p = 22,736,699.

In particular, for every d with 50000 ≤ d ≤ 100000, at least 21.94% of
reduced residue classes have p(a,d) > 1.1·φ(d)·log d, and at least
6.98% have p(a,d) > 2·φ(d)·log d. This is finite evidence consistent
with an affirmative answer; it proves nothing asymptotically.

## Method and exactness

For each d, primes are scanned in increasing order (sieve to 10⁸) and
the first prime in each reduced residue class is recorded; the scan
stops when all φ(d) classes are filled (the program aborts if the prime
table is exhausted — it was not; max p(a,d) = 22,736,699). Threshold
comparisons p > (1+c)φ(d)log d use double precision; the smallest
margin |p − (1+c)φ(d)log d| over the whole census is 4.44·10⁻⁵, far
above double rounding error (~10⁻¹⁰ at these sizes), so no count is
borderline. verify971.py (stdlib only) recomputes every row for
d ≤ 2000 by an independent per-residue search p = a, a+d, a+2d, …
with its own sieve, and includes negative controls (tampered
count/maxp/φ are detected).

## Reproduce

```
gcc -O2 -o census971 census971.c -lm
nice -n 10 ./census971 100000 100000000 census.csv
python3 verify971.py census.csv 2000
python3 analyze971.py census.csv
```

## Novelty check (2026-12-24)

erdosproblems.com/971 open (1 proof claim listed, no exposition);
Formal Conjectures research-open; Open Proof Network: open, 0 attempts.
OEIS A226521 (triangle of p(a,d)) b-file covers only d ≤ 15 rows
(synthesized). No census of this kind was found in Zenodo/DataCite or
December 2026 claims. Search report, not a proof of priority.

## Disclosure

Computed with AI assistance: Muse (Meta) Spark 1.3 wrote and ran the code
and checks, commissioned and authorized by David Balsa, who did not
personally verify the mathematics. No peer review. See SUBMISSION.md.

## Follow-up (2026-12-26)

See FOLLOWUP.md: an independently written parallel verifier
(`followup_verify971.cpp`) recomputes p(a,d) for every d ≤ 10^5 in
one command, compares every row of census.csv and prints per-block
checkpoint digests (log: `followup_verification.log`).
