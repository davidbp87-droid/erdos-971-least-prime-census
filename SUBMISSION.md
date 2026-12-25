# Submission — Erdős Problem #971 (partial, exact finite census)

Repository: https://github.com/davidbp87-droid/erdos-971-least-prime-census

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** Muse (Meta) Spark 1.3 wrote and ran the code and the
checks, commissioned and authorized by David Balsa. David Balsa authorized
this work and did not personally verify the mathematics. No peer review;
no professional mathematician has checked this.

## Claim (partial result; does not solve #971)

Exact p(a,d) (least prime ≡ a mod d) for every d ≤ 100,000 and every
reduced residue a, summarized per d in census.csv (φ(d), max p(a,d),
counts above (1+c)φ(d)log d for c ∈ {0,0.1,0.25,0.5,1,2});
FNV-1a64 over all (d,a,p(a,d)) triples: cfcc419016736dd4.

Minimum proportions on 50000 ≤ d ≤ 100000: c=0: 0.2434; c=0.1: 0.2194;
c=0.25: 0.1833; c=0.5: 0.1286; c=1: 0.0698 (all at d=60060);
c=2: 0.0189 (d=66990). So e.g. every d in that range has ≥21.94% of
reduced classes with p(a,d) > 1.1φ(d)log d. Largest
max_a p(a,d)/(φ(d)log d) = 20.3548 at d=97259.

Method, exactness (min threshold margin 4.44·10⁻⁵), reproduction,
novelty check and adversarial review: README.md, ADVERSARIAL.md.
Code census971.c; independent stdlib verifier verify971.py (d ≤ 2000,
negative controls).

Finite evidence only; the asymptotic question remains open.

— David Balsa <davidbp87@gmail.com>
