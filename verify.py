#!/usr/bin/env python3
"""Primary verifier: pair sums x^2+y^2 (x<=y) all distinct."""
import json,sys
data=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'results/witnesses.json'))
for Ns,roots in sorted(data.items(),key=lambda kv:int(kv[0])):
    N=int(Ns);assert roots==sorted(set(roots)) and 1<=roots[0] and roots[-1]<=N
    sums=set()
    for i,a in enumerate(roots):
        for b in roots[i:]:
            s=a*a+b*b
            assert s not in sums, (N,a,b)
            sums.add(s)
    print(f"S({N})>={len(roots)} OK pair_sums={len(sums)}")
print("PASS")
