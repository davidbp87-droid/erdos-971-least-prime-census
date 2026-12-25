#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #971 census.
Recomputes p(a,d) for d<=DLIM by per-residue search p=a+k*d with a sieve
primality table (different method from census971.c prime-marking), and
compares every CSV field. Includes negative controls.
Usage: verify971.py final971.csv [DLIM]
"""
import sys, csv, math
from math import gcd, log

def sieve(n):
    bs = bytearray(b"\x01") * (n + 1)
    bs[0:2] = b"\x00\x00"
    for i in range(2, math.isqrt(n) + 1):
        if bs[i]:
            bs[i*i::i] = b"\x00" * len(bs[i*i::i])
    return bs

def row_for(d, isprime):
    phi = sum(1 for a in range(1, d) if gcd(a, d) == 1)
    cs = [0, 0.1, 0.25, 0.5, 1.0, 2.0]
    counts = [0]*6; maxp = 0; argmax = -1
    base = phi * log(d)
    for a in range(1, d):
        if gcd(a, d) != 1: continue
        p = a
        while not isprime[p]:
            p += d
            assert p < len(isprime), f"prime table too small d={d} a={a}"
        if p > maxp: maxp, argmax = p, a
        for i, c in enumerate(cs):
            if p > (1 + c) * base: counts[i] += 1
    return [d, phi, maxp, argmax] + counts

def check(csvpath, dlim):
    isprime = sieve(10_000_000)
    rows = {int(r["d"]): r for r in csv.DictReader(open(csvpath))}
    fields = ["d","phi","maxp","argmax_a","c0","c01","c025","c05","c1","c2"]
    for d in range(2, dlim + 1):
        exp = row_for(d, isprime)
        got = [int(rows[d][f]) for f in fields]
        if exp != got:
            print(f"MISMATCH d={d} expected {exp} got {got}")
            return False
    print(f"PASS rows d=2..{dlim} match independent recomputation")
    return True

def negative_controls(csvpath):
    rows = list(csv.DictReader(open(csvpath)))
    # tamper a count in a temp copy: checker logic must detect
    import tempfile, os
    for field in ["c0", "maxp", "phi"]:
        bad = [dict(r) for r in rows[:200]]
        bad[100][field] = str(int(bad[100][field]) + 1)
        with tempfile.NamedTemporaryFile("w", suffix=".csv", delete=False, newline="") as fh:
            w = csv.DictWriter(fh, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(bad)
            path = fh.name
        ok = check(path, 150)
        os.unlink(path)
        print(f"negative control tamper {field}: {'DETECTED' if not ok else 'NOT DETECTED (BAD)'}")
        if ok: return False
    return True

if __name__ == "__main__":
    csvpath = sys.argv[1]; dlim = int(sys.argv[2]) if len(sys.argv) > 2 else 2000
    ok = check(csvpath, dlim)
    ok = negative_controls(csvpath) and ok
    print("OVERALL", "PASS" if ok else "FAIL")
    sys.exit(0 if ok else 1)
