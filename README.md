# Erdős Problem #882: exact subset-sum-antichain thresholds t_k = 2^k − 1 for k ≤ 6

## Claim (finite partial advance; not a solution of #882, no prize claim)

A set A is a subset-sum antichain if no two distinct nonempty
subsets of A have subset sums one dividing the other. Let t_k be
the least n such that some k-element subset-sum antichain lies in
{1,…,n}. Exact values, by complete exhaustive search
(`data.csv`, witnesses included):

t_1 = 1, t_2 = 3, t_3 = 7, t_4 = 15, t_5 = 31, **t_6 = 63**,

i.e. t_k = 2^k − 1 for k ≤ 6. Equivalently the largest
subset-sum antichain in {1,…,63} has size 6, and in {1,…,2^k−2}
has size k−1 for k ≤ 6. The construction
A = {2^k − 2^i : 0 ≤ i < k} shows t_k ≤ 2^k − 1 for all k
(verified for k = 7,8,9,10 in the verifier), so the finite result
is that this construction is optimal for k ≤ 6. Whether
t_7 = 127 is **not** proved here: exhaustive search at n = 126,
k = 7 did not finish in the allotted time (`nice -n 10`, shared
machine) and is not claimed.

## Prior work (declared honestly)

- #882 (Erdős–Sárközy) asks the largest such A ⊆ {1,…,n}; the
  answer is (1+o(1)) log2 n: Erdős–Lev–Rauzy–Sándor–Sárközy (1999)
  gave the construction above (|A| > log2 n − 1), and the upper
  bound follows from Erdős Problem #1 (distinct subset sums).
  A Lean formalization of the asymptotic statement is recorded
  (Alexeev; Palomar entry dated 2026-12-07).
- This package is only the exact small-k threshold table; it proves
  no asymptotic statement.

## Novelty check (2026-12-26)

Checked before computing: erdosproblems.com/882 statement via the
Formal Conjectures record; erdosproblemaday.com board (no finite
threshold-table submission located); Zenodo/DataCite and web search
for Erdős 882 December 2026 claims (Lean formalization above
located and declared); OEIS keyword search for the threshold/maximum
sequence (no sequence located, so no b-file/Links could be checked
— this limitation is declared). No earlier exact t_k table was
located in those sources. Absence of a located source is not proof
none exists; no priority claim is made.

## Method and exactness

`search882.c n k` chooses elements in increasing order, maintaining
all subset sums of the chosen set; adding x is allowed iff every
new subset sum x+s (s an old subset sum or 0) neither divides nor
is divided by any old or new subset sum. The search is complete:
`exists=0` at n = 2^k−2 (node counts in `data.csv`) plus the
witness at n = 2^k−1 proves t_k = 2^k−1 for k ≤ 6.
`verify_independent.py` independently checks every witness and the
k = 7..10 constructions directly from the definition, brute-forces
t_k for k ≤ 4 over all subsets, and includes negative controls
({2,3,5} rejected: 2 | 10; {1,2} rejected: 1 | 2; tampered
witness rejected).

## Reproduce

    ./run.sh
    gcc -O3 -o search882 search882.c
    nice -n 10 ./search882 62 6    # exists=0
    nice -n 10 ./search882 63 6    # witness

Not peer reviewed.
