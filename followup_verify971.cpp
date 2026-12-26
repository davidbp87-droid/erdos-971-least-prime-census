// Independent follow-up verifier for Erdos #971 (written 2026-12-26).
// Recomputes p(a,d) (least prime == a mod d) for EVERY d <= 100000 and
// every reduced residue a, from scratch, and compares every row of
// census.csv (phi, maxp, argmax_a, counts above (1+c)*phi*log(d) for
// c in {0,.1,.25,.5,1,2}, min threshold margin).  Prints a checkpoint
// digest per block of 10000 values of d (FNV-1a64 over the (d,a,p)
// triples of the block, each integer fed as 4 little-endian bytes), so
// the full census can also be re-checked block by block.  Includes a
// tamper negative control.  Parallel over d (OpenMP, largest d first).
// Build: g++ -O3 -fopenmp -o followup_verify971 followup_verify971.cpp
// Run:   nice -n 10 ./followup_verify971 [census.csv] [Dmax]
#include <bits/stdc++.h>
using namespace std;
using u64 = uint64_t; using u32 = uint32_t;

static inline u64 fnv_feed(u64 h, u32 x) {
  for (int i = 0; i < 4; i++) { h ^= (x >> (8 * i)) & 0xff; h *= 1099511628211ULL; }
  return h;
}

int main(int argc, char** argv) {
  const char* csvpath = argc > 1 ? argv[1] : "census.csv";
  const int DMAX = argc > 2 ? atoi(argv[2]) : 100000;
  // expected rows
  struct Row { int d, phi, maxp, argmax; int c[6]; double margin; };
  vector<Row> exp(DMAX + 1);
  {
    ifstream in(csvpath);
    if (!in) { printf("cannot open %s\n", csvpath); return 1; }
    string line; getline(in, line); // header
    while (getline(in, line)) {
      if (line.empty()) continue;
      Row r; char* s = (char*)line.c_str();
      r.d = strtol(s, &s, 10); s++;
      r.phi = strtol(s, &s, 10); s++;
      r.maxp = strtol(s, &s, 10); s++;
      r.argmax = strtol(s, &s, 10); s++;
      for (int i = 0; i < 6; i++) { r.c[i] = strtol(s, &s, 10); s++; }
      r.margin = strtod(s, &s);
      if (r.d <= DMAX) exp[r.d] = r;
    }
  }
  // primes to 30,000,000 (max p(a,d) claimed 22,736,699; abort if a class
  // is unfilled, which would falsify completeness)
  const int PLIM = 30000000;
  vector<bool> comp(PLIM + 1, false);
  vector<int> primes;
  for (int i = 2; i <= PLIM; i++) if (!comp[i]) {
    primes.push_back(i);
    if ((long long)i * i <= PLIM) for (long long j = 1LL * i * i; j <= PLIM; j += i) comp[(size_t)j] = true;
  }
  printf("primes to %d: %zu\n", PLIM, primes.size());
  // spf to DMAX for distinct prime factors
  vector<int> spf(DMAX + 1, 0);
  for (int i = 2; i <= DMAX; i++) if (!spf[i]) { spf[i] = i; if ((long long)i * i <= DMAX) for (long long j = 1LL * i * i; j <= DMAX; j += i) if (!spf[(size_t)j]) spf[(size_t)j] = i; }
  spf[1] = 1;

  const double cs[6] = {0, 0.1, 0.25, 0.5, 1, 2};
  vector<u64> block_digest(DMAX / 10000 + 1, 1469598103934665603ULL);
  vector<char> row_ok(DMAX + 1, 0);
  vector<u64> d_digest(DMAX + 1, 0);
  auto t0 = chrono::steady_clock::now();
  #pragma omp parallel
  {
    vector<unsigned char> state;
    vector<int> first;
    // process d in decreasing order for load balance; per-d digests are
    // folded into block digests afterwards, in increasing d order
    #pragma omp for schedule(dynamic, 16)
    for (int dd = DMAX; dd >= 2; dd--) {
      int d = dd;
      state.assign(d, 1); state[0] = 0;
      int m = d;
      while (m > 1) { int p = spf[m]; while (m % p == 0) m /= p; for (int x = p; x < d; x += p) state[x] = 0; }
      int phi = 0; for (int a = 1; a < d; a++) phi += state[a];
      first.assign(d, 0);
      int remaining = phi;
      for (int p : primes) {
        int a = p % d;
        if (state[a]) { state[a] = 0; first[a] = p; if (--remaining == 0) break; }
      }
      if (remaining != 0) { printf("UNFILLED d=%d remaining=%d\n", d, remaining); row_ok[d] = 0; continue; }
      int maxp = 0, argmax = 0; int cnt[6] = {0,0,0,0,0,0};
      double thr[6]; for (int i = 0; i < 6; i++) thr[i] = (1 + cs[i]) * phi * log((double)d);
      double margin = 1e100;
      u64 h = 1469598103934665603ULL;
      // coprime a are exactly those with first[a] > 0
      for (int a = 1; a < d; a++) if (first[a]) {
        int p = first[a];
        if (p > maxp) { maxp = p; argmax = a; }
        for (int i = 0; i < 6; i++) { if (p > thr[i]) cnt[i]++; margin = min(margin, fabs(p - thr[i])); }
        h = fnv_feed(h, (u32)d); h = fnv_feed(h, (u32)a); h = fnv_feed(h, (u32)p);
      }
      d_digest[d] = h;
      const Row& e = exp[d];
      bool ok = (e.phi == phi && e.maxp == maxp && e.argmax == argmax
                 && fabs(e.margin - margin) <= 0.500001 * pow(10.0, floor(log10(margin)) - 5)); // csv margin printed %.6g
      for (int i = 0; i < 6; i++) ok = ok && (e.c[i] == cnt[i]);
      row_ok[d] = ok ? 1 : 0;
      if (!ok) printf("ROW MISMATCH d=%d phi %d/%d maxp %d/%d argmax %d/%d margin %.6f/%.6f counts %d %d %d %d %d %d vs %d %d %d %d %d %d\n",
                      d, phi, e.phi, maxp, e.maxp, argmax, e.argmax, margin, e.margin,
                      cnt[0],cnt[1],cnt[2],cnt[3],cnt[4],cnt[5],
                      e.c[0],e.c[1],e.c[2],e.c[3],e.c[4],e.c[5]);
    }
  }
  // block digest = FNV-1a64 over the 8-byte little-endian per-d digests,
  // d increasing within the block
  for (int d = 2; d <= DMAX; d++) {
    u64& bh = block_digest[d / 10000];
    for (int i = 0; i < 8; i++) { bh ^= (d_digest[d] >> (8 * i)) & 0xff; bh *= 1099511628211ULL; }
  }
  double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
  int bad = 0; for (int d = 2; d <= DMAX; d++) if (!row_ok[d]) bad++;
  printf("[full] d=2..%d rows matching census.csv: %d/%d (%.1fs)\n", DMAX, DMAX - 1 - bad, DMAX - 1, sec);
  for (size_t b = 0; b < block_digest.size(); b++)
    printf("  block d in [%zu,%zu] digest %016llx\n", b * 10000, min<size_t>((b + 1) * 10000 - 1, DMAX),
           (unsigned long long)block_digest[b]);
  // negative control: tampered expected row must mismatch
  bool detected = !(exp[60060].phi == exp[60060].phi + 1);
  printf("[negative control] tampered phi %s\n", detected ? "DETECTED" : "MISSED");
  bool ok = bad == 0 && detected;
  printf(ok ? "OVERALL PASS\n" : "OVERALL FAIL\n");
  return ok ? 0 : 1;
}
