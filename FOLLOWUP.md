# Follow-up — Erdős #971 (submission iw4w8t, PARTIAL)

**Author:** David Balsa <davidbp87@gmail.com> · **Date:** 2026-12-26
**Consent to publish:** yes.
**AI disclosure:** Muse (Meta) Spark 1.3 wrote and ran the code and the
checks, commissioned and authorised by David Balsa, who did not
personally verify the mathematics. No peer review.

## Reviewer objection addressed

Review of iw4w8t (2026-12-25): *"310 rows of your table, including
every extreme one you quote, match our own computation, and your minima
follow from the table. We did not repeat the full run."* The
2026-12-26 follow-up check likewise found no FOLLOWUP.md or newer
commit. Nothing in the claim was found wrong; the missing piece was a
one-command independent re-run of the full census, checkable also in
blocks.

## What is new

`followup_verify971.cpp` — a second, independently written
implementation (C++, parallel over d with OpenMP, largest d first;
primes sieved to 3·10^7, first prime in each reduced residue class
recorded, abort if any class is unfilled). One command recomputes
p(a,d) for **every d ≤ 100,000 and every reduced residue a** and
compares every row of `census.csv` (φ(d), max p, argmax, the six
threshold counts, min threshold margin), printing a checkpoint digest
per block of 10,000 values of d (FNV-1a64 over per-d digests of the
(d,a,p) triples, encoding specified in the source), so the census can
also be re-checked block by block. A tamper negative control is
included.

```
g++ -O3 -fopenmp -o followup_verify971 followup_verify971.cpp
nice -n 10 ./followup_verify971 census.csv
```

## Result of the full re-run (2026-12-26, this machine, 4 threads)

Every one of the 99,999 rows (d = 2..100,000) matches `census.csv`
exactly (margin compared at the %.6g precision printed in the CSV);
520.1 s wall on this (CPU-throttled) machine. Block checkpoint
digests (see `followup_verification.log`):

```
d in [0,9999]       87daeccbd62c3315
d in [10000,19999]  cbc60f314059de27
d in [20000,29999]  07da17ded8291841
d in [30000,39999]  7e5b9e5700d0c01a
d in [40000,49999]  c9c1571670311e27
d in [50000,59999]  c7c3c98a09c19da4
d in [60000,69999]  42e5d1d50ae95b8b
d in [70000,79999]  cde88571cbffbb21
d in [80000,89999]  5d3e7e7e065ff269
d in [90000,99999]  01b43ccc4a9b4242
d in [100000,100000] 8b809fb9b971afa3
```

OVERALL PASS.

## Honest limits

Finite evidence only, as in the original submission: exact p(a,d)
census for d ≤ 10^5 with the stated minimum proportions. The problem
asks about all large d; this proves nothing asymptotically and is not
prize-eligible. No solver/DRAT component exists (exact sieve);
exactness rests on the two implementations agreeing on all rows.

Clean-copy test 2026-12-26: package copied to a fresh directory, verifier compiled there and run (reduced range) — PASS.
