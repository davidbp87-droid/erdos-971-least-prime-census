# Adversarial review — Erdős #971 census

## Objections considered

1. **Residue convention.** a ranges over 1 ≤ a < d, gcd(a,d)=1; p(a,d) is
   the least prime ≡ a (mod d), which may be < d (e.g. p(1,2)=3,
   p(3,4)=3). The prime-scan records the first prime hitting each reduced
   class, exactly this definition. Rows d=2..8 checked by hand against
   OEIS A226521 triangle (3; 7,2; 5,3; 11,3,19; …) — match.
2. **Completeness of prime table.** Sieve to 10⁸; program aborts if any
   class unfilled. Max p(a,d) found is 22,736,699 < 10⁸, so every class
   was filled well inside the table. Sieve correctness: prime count
   π(10⁸) = 5,761,455 reproduced.
3. **Threshold borderline cases.** Min |p − (1+c)φ(d)log d| = 4.44·10⁻⁵
   over all comparisons; double error ~10⁻¹⁰. No count can flip.
4. **φ(d) and coprime flags.** φ by sieve; coprime flags by marking
   multiples of prime factors of d. Independent verifier recomputes φ
   via gcd counting and all fields for d ≤ 2000 — exact match.
   Negative controls detected.
5. **Interpretation.** Proportions are over reduced classes a mod d,
   matching the ≫ φ(d) formulation. Finite range only; worst-case d
   are highly composite and the minimum proportion grows with range in
   the data, but no asymptotic claim is made. A census cannot settle
   the problem; it is presented as exact finite data.

## Verdict

Finite claim stands: exact p(a,d) census for d ≤ 10⁵ with the stated
minimum/mean proportions and digest.
Class: **partial (exact finite census)**. No solver-trusted component.
