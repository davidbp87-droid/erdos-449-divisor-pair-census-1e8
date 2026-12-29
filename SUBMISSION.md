Subject: Erdős #449 — exact census of r(n)/τ(n) for n ≤ 10^8 (partial, finite)

Claim: PARTIAL (finite computation only; not a complete solution, no
prize eligibility). Erdős #449 asks whether r(n) < ε·τ(n) for almost
all n, where r(n) counts divisor pairs d1<d2<2d1 of n. The qualitative
answer is already known to be no (positive density of r(n) > K·τ(n)
for every K; Ford via #448, Hall–Tenenbaum §4.6). This package gives
exact finite data we did not locate elsewhere (negative search ≠
priority): for all n ≤ 10^8, Σr(n)=3,109,549,709,
#{r>τ}=11,970,601 (11.9706%), #{r>5τ}=889,812, #{r>10τ}=139,611,
#{r>20τ}=10,488, r(n)=0 for 49,640,234 values, first exceedances
r>Kτ for K=0..20, and max r and max r/τ at n=73,513,440
(r=35,748, τ=768, ratio 46.546875). Also Στ, Στ⁺ and the corrected
inequality 2r+τ ≥ τ²/τ⁺ checked for every n in range (0 failures;
the catalogue's r+τ form needs r ordered or the factor 2).
Method: segmented factorization + divisor generation + two-pointer
pair count, checkpoints every 10^6; second implementation (spf sieve,
O(τ²) definition count) agrees exactly at 10^6 and 10^7; brute-force
and negative controls in verify.py; clean-copy run.sh PASS.
Novelty checked 2026-12-29 before computing and before publishing:
erdosproblems.com #449/#448, EPAD (no #449 submission located), OEIS
by definition and initial terms (no sequence located, no b-file),
Zenodo/DataCite, teorth, Dec-2026 claims — no duplicate census located.
Repository: https://github.com/davidbp87-droid/erdos-449-divisor-pair-census-1e8
Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: produced by Muse (Meta) Spark 1.3; David Balsa
authorized the work and publication under his name but did not
personally check the mathematics. No human peer review.
