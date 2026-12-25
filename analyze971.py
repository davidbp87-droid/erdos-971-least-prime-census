#!/usr/bin/env python3
import csv, math, sys
rows = list(csv.DictReader(open(sys.argv[1])))
print("rows", len(rows), "d range", rows[0]["d"], rows[-1]["d"])
print("max maxp", max((int(r["maxp"]), int(r["d"]), int(r["argmax_a"])) for r in rows))
print("global min margin", min(float(r["minmargin"]) for r in rows))
# max ratio maxp/(phi log d)
mr = max(rows, key=lambda r: int(r["maxp"]) / (int(r["phi"]) * math.log(int(r["d"]))))
print("max ratio maxp/(phi log d) =", int(mr["maxp"]) / (int(mr["phi"]) * math.log(int(mr["d"]))),
      "at d =", mr["d"], "a =", mr["argmax_a"], "maxp =", mr["maxp"], "phi =", mr["phi"])
for lo, hi in [(100,1000),(1000,10000),(10000,50000),(50000,100000),(1000,100000)]:
    sub = [r for r in rows if lo <= int(r["d"]) <= hi]
    print(f"range [{lo},{hi}] count {len(sub)}")
    for c in ["c0","c01","c025","c05","c1","c2"]:
        m = min(sub, key=lambda r: int(r[c]) / int(r["phi"]))
        mean = sum(int(r[c]) / int(r["phi"]) for r in sub) / len(sub)
        print(f"  {c}: minprop {int(m[c])/int(m['phi']):.6f} at d={m['d']} "
              f"({m[c]}/{m['phi']})  meanprop {mean:.6f}")
# d with smallest c01 proportion overall in top range, list 10 worst for c=0.1, d>=10000
sub = [r for r in rows if int(r["d"]) >= 10000]
worst = sorted(sub, key=lambda r: int(r["c01"]) / int(r["phi"]))[:10]
print("worst d>=10000 for c=0.1:", [(r["d"], round(int(r["c01"])/int(r["phi"]),4)) for r in worst])
worst0 = sorted(sub, key=lambda r: int(r["c0"]) / int(r["phi"]))[:10]
print("worst d>=10000 for c=0:", [(r["d"], round(int(r["c0"])/int(r["phi"]),4)) for r in worst0])
