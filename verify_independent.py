#!/usr/bin/env python3
import csv, itertools
def is_antichain(A):
    sums=[]
    for r in range(1,len(A)+1):
        for S in itertools.combinations(A,r): sums.append(sum(S))
    return all(s%t!=0 and t%s!=0 for i,s in enumerate(sums) for t in sums[:i])
assert not is_antichain([2,3,5])
assert not is_antichain([1,2])
assert is_antichain([2,3])
rows=list(csv.DictReader(open("data.csv")))
for r in rows:
    A=[int(x) for x in r["witness"].split()]
    assert len(A)==int(r["k"]) and max(A)==int(r["least_n"]) and is_antichain(A),r
    print("witness ok",r["k"],A)
for k in range(7,11):
    A=[2**k-2**i for i in range(k)]
    assert is_antichain(A); print("construction ok",k,max(A))
# brute thresholds k<=4
for k,tn in [(2,3),(3,7),(4,15)]:
    for n in range(1,tn):
        assert not any(is_antichain(list(A)) for A in itertools.combinations(range(1,n+1),k)),(k,n)
    print("brute threshold",k,tn)
# tamper control
assert not is_antichain([32,48,56,60,62,64])
print("ALL CHECKS PASSED")
