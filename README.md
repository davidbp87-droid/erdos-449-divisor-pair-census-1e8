# Erdős #449 — exact census of nearby divisor pairs r(n)/τ(n), n ≤ 10^8

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** This package was produced by Muse (Meta) Spark 1.3.
David Balsa authorized the work and its publication under his name but did
not personally check the mathematics. There has been no human peer review.

## Bottom line

Finite partial result only. This is **not** a complete solution of Erdős
problem #449, not an emerald/diamond, and not eligible for any prize
(no prize for #449 was located). The qualitative question in #449 is
already answered in the negative in the literature (see below); this
package gives an exact finite census of the quantity it asks about,
which we did not locate in the sources checked (negative search ≠
priority).

## Problem and prior work

Erdős #449 (erdosproblems.com/449): let r(n) count the pairs
d1, d2 with d1|n, d2|n and d1 < d2 < 2·d1, and τ(n) count the divisors
of n. Is it true that for every ε>0, r(n) < ε·τ(n) for almost all n?
The catalogue records this as false: for any constant K>0,
r(n) > K·τ(n) on a positive-density set of n (Kevin Ford's observation
from the negative solution of #448, via Cauchy–Schwarz with
τ⁺(n) = #{k : n has a divisor in [2^k, 2^(k+1))}; argument in
Hall–Tenenbaum, *Divisors*, §4.6). Note on the inequality as quoted
there, r(n)+τ(n) ≥ τ(n)²/τ⁺(n): with r counting unordered pairs
d1<d2<2d1 as here, the correct form is 2r(n)+τ(n) ≥ τ(n)²/τ⁺(n)
(since Σ_k c_k² = τ + 2Σ_k C(c_k,2) ≤ τ+2r for bucket counts c_k);
the census checks this corrected form for every n ≤ 10^8 (0 failures).

## Result (exact, finite)

For every 1 ≤ n ≤ 100,000,000, exact aggregates in
`data/checkpoints.jsonl` (every 10^6) and `data/results.json`:

- Σ r(n) = 3,109,549,709 (mean 31.0955);
  Σ τ(n) = 1,857,511,568 (mean 18.5751);
  Σ τ⁺(n) = 1,192,506,572 (mean 11.9251).
- r(n)=0 for 49,640,234 values (49.6402%); r(n)>0 for 50,359,766.
- #{n ≤ 10^8 : r(n) > K·τ(n)} for K=0..20:
  50359766, 11970601, 4765731, 2459376, 1347174, 889812, 569923,
  379578, 291122, 197875, 139611, 107173, 80606, 61312, 48401,
  33830, 25843, 19825, 15959, 13200, 10488.
  I.e. densities at 10^8: r>τ 11.9706%, r>2τ 4.7657%, r>5τ 0.8898%,
  r>10τ 0.1396%, r>20τ 0.010488% — all increasing with the cutoff
  (at 10^6/10^7/10^8, r>τ: 10.5302% / 11.1500% / 11.9706%;
  r>10τ: 0.0316% / 0.0990% / 0.1396%), consistent with the known
  positive-density disproof, but no density limit is claimed here.
- First n with r(n) > K·τ(n), K=0..20:
  6, 60, 360, 1260, 2520, 5040, 10080, 25200, 50400, 55440,
  110880, 110880, 166320, 277200, 332640, 554400, 720720, 720720,
  1441440, 1441440, 1441440.
- Max r(n) and max ratio r(n)/τ(n) on the range both at
  n = 73,513,440 = 2^5·3^3·5·7·11·13·17:
  r = 35,748, τ = 768, ratio = 46.546875.
  (At 10^7: max at 8,648,640, r=13,048, τ=448, ratio 29.125;
  at 10^6: 720,720, r=4,115, τ=240, ratio ≈17.1458.)

## Method and verification

- `census.c`: segmented factorization in blocks of 10^6 (checkpoint
  line appended per block, run under `nice -n 10`), divisor generation
  from the factorization, insertion sort, two-pointer count of pairs
  d1<d2<2d1. Full run to 10^8: ~74 s wall on the shared machine.
- `verify2.c` (second implementation): smallest-prime-factor sieve,
  divisor generation, O(τ²) pair count straight from the definition.
  It reproduces every aggregate exactly at N=10^6 and N=10^7
  (`data/verify2-1e7.log` vs `data/checkpoints.jsonl`).
- `verify.py`: brute-force definition to n=2000, spot values including
  n=720720 and n=73513440 from their factorizations, minimality of the
  first exceedances for K≤5 by brute force, checkpoint
  consistency/monotonicity, and 3 negative controls (mutated rows are
  rejected).
- `run.sh`: clean-copy checks (rebuilds, reruns both programs to 10^6,
  compares with the shipped checkpoint, runs `verify.py`).
  Full reproduction: `./census 100000000 1000000 data/checkpoints.jsonl`.

## Novelty check (2026-12-29, before computing and before publishing)

Checked: erdosproblems.com #449/#448 (statement, disproof, no prize
shown); Erdős Problem a Day submissions/reports for #449 (none located;
#452/#461/#468 neighbours are heavily worked in Dec 2026, #449 is not);
OEIS by definition and by initial terms
r(1..) = 0,0,0,0,0,1,0,0,0,0,0,3,0,0,1,0,0,2,0,1,… (no matching
sequence located, hence no b-file/Links to read); Zenodo/DataCite and
teorth/erdosproblems for #449 (no census located); Dec-2026 claims
(none located for #449); headline-number searches before publishing
(no duplicate census located). This is a negative search result, not
a priority claim.
