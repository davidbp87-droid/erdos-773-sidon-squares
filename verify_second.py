#!/usr/bin/env python3
"""Adversarial second implementation: Sidon via differences of squares.
For a set A, pair sums a+b (a<=b) distinct iff nonzero differences a-b
(a!=b) are all distinct. Here A={r^2}. Also negative controls."""
import json,sys,copy
data=json.load(open(sys.argv[1] if len(sys.argv)>1 else 'results/witnesses.json'))
def ok(roots):
    A=[r*r for r in roots];diffs=set()
    for a in A:
        for b in A:
            if a==b: continue
            if a-b in diffs: return False
            diffs.add(a-b)
    return True
for Ns,roots in sorted(data.items(),key=lambda kv:int(kv[0])):
    assert ok(roots), Ns
    print(f"N={Ns} k={len(roots)} difference-check OK")
# negative controls: duplicate root, and a known collision 1^2+8^2=4^2+7^2=65
assert not ok([1,4,7,8])
bad=copy.deepcopy(data);k=sorted(bad,key=int)[0];bad[k]=bad[k]+[bad[k][0]]
assert not ok(bad[k])
print("negative controls OK")
print("PASS")
