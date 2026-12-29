#!/usr/bin/env python3
"""Adversarial checks: brute-force definition to 2000, spot values,
checkpoint consistency/monotonicity, negative controls (mutations rejected)."""
import json, sys
def rt(n):
    ds=[d for d in range(1,n+1) if n%d==0]
    r=sum(1 for a in ds for b in ds if a<b<2*a)
    return r,len(ds),len({d.bit_length()-1 for d in ds})
def agg(N):
    S=[rt(n) for n in range(1,N+1)]
    return {"N":N,"sum_r":sum(x[0] for x in S),"sum_tau":sum(x[1] for x in S),
      "sum_taup":sum(x[2] for x in S),"cnt_r0":sum(x[0]==0 for x in S),
      "cnt_r_gt_Ktau":[sum(x[0]>K*x[1] for x in S) for K in range(21)]}
def check(rows):
    prev=None
    for row in rows:
        assert row["cnt_r0"]+row["cnt_r_gt_Ktau"][0]==row["N"], "r0+cnt>0 != N"
        assert all(row["cnt_r_gt_Ktau"][K]>=row["cnt_r_gt_Ktau"][K+1] for K in range(20))
        assert row["ford_fail"]==0
        assert row["best_ratio_r"]<=row["max_r"]
        if prev:
            assert row["N"]>prev["N"] and row["sum_r"]>=prev["sum_r"] and row["sum_tau"]>=prev["sum_tau"]
            assert all(a>=b for a,b in zip(row["cnt_r_gt_Ktau"],prev["cnt_r_gt_Ktau"]))
        prev=row
    return True
def main():
    rows=[json.loads(l) for l in open("data/checkpoints.jsonl")]
    assert len(rows)==100 and rows[-1]["N"]==100000000
    assert check(rows)
    # brute force prefix aggregates vs an independent recomputation at 2000
    a=agg(2000)
    assert a["sum_r"]==8610 and a["sum_tau"]==15518 and a["sum_taup"]==12145 and a["cnt_r0"]==1187, a
    # spot values from the definition
    assert rt(6)==(1,4,3) and rt(12)[0]==3 and rt(36)[0]==6
    def rt_fact(factors):  # divisors from prime factorization, definition pair count
        ds=[1]
        for p,e in factors:
            ds=[d*p**k for d in ds for k in range(e+1)]
        return sum(1 for a in ds for b in ds if a<b<2*a), len(ds)
    assert rt_fact([(2,4),(3,2),(5,1),(7,1),(11,1),(13,1)])==(4115,240)   # 720720
    assert rt_fact([(2,5),(3,3),(5,1),(7,1),(11,1),(13,1),(17,1)])==(35748,768)  # 73513440
    # first exceedances are genuine and minimal by brute force up to each (small K)
    first=rows[-1]["first_r_gt_Ktau"]
    for K in range(6):
        n0=first[K]; r,t,_=rt(n0); assert r>K*t
        assert all(rt(n)[0]<=K*rt(n)[1] for n in range(1,n0)), (K,n0)
    # negative controls: mutated checkpoint rows must be rejected
    import copy
    bad=0
    for mut in [lambda r: r.__setitem__("cnt_r0",r["cnt_r0"]+1),
                lambda r: r["cnt_r_gt_Ktau"].__setitem__(3,r["cnt_r_gt_Ktau"][2]+1),
                lambda r: r.__setitem__("ford_fail",1)]:
        m=copy.deepcopy(rows); mut(m[-1])
        try: check(m)
        except AssertionError: bad+=1
    assert bad==3, bad
    print("verify.py PASS (brute 2000, spots incl. 73513440, first-exceedance minimality K<=5, 3 negative controls)")
if __name__=="__main__": main()
