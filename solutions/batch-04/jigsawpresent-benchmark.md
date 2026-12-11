# jigsawpresent: local and Kattis statistics

[Problem](https://open.kattis.com/problems/jigsawpresent) · [Public statistics](https://open.kattis.com/problems/jigsawpresent/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](jigsawpresent.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T09:23:20+00:00; verdict/rank observation finished 2026-12-11T09:23:55+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `8d664de8ac52688425a6fa6eb24406a7fd1e1775d7ca481e2082976957665da0`.
- Test cases reported: 43/43.
- Judge runtime: 0.11 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.32 s, #2 0.35 s.
- After: #1 0.11 s, #2 0.32 s.
- Speedup vs post-submission #2: 2.91×.

## Local validation notes, recorded before judging

# Jigsaw Present — offline runtime screen

**22.28× measured local margin, not a judged result.** The [official all-language runtime table](https://open.kattis.com/problems/jigsawpresent/statistics) captured Dec 11, 2026 lists 0.32 s, then 0.35 s. This ordinary batch [problem](https://open.kattis.com/problems/jigsawpresent) has one instance per input, a 5 s time limit, and 2,048 MB of memory. Original solution `jigsaw.cpp` SHA-256: `8d664de8ac52688425a6fa6eb24406a7fd1e1775d7ca481e2082976957665da0`. See `proof.md` for the deterministic 32-vector reduction, safe projection shortcuts and unconditional signed-sum join. No competitor solutions, private tests, account access, submissions, or pushes.

## Measured

AMD EPYC 9V45, GCC 14.2.0, GNU++23 `-O2 -static -s`, portable scalar code without target-specific instructions. Across **314** legal stress files (seven fresh processes per file, deterministic interleaving), the slowest family median was **14.158 ms child CPU, 14.361 ms wall**, both on a 27-vector certified collision-free file. Conservative margin 320/14.3609 = **22.28×**. Additional 15-run medians on the eight slowest workloads, both from regular files and through a mixed-whitespace pipe, were at worst 12.651 ms CPU / 12.814 ms wall. These are local results for files we constructed; neither a universal runtime bound nor evidence of Kattis rank. A 6× judged win remains unverified.

## Correctness checks

- Both official samples. Exact decisions and output certificates checked on 1,592 direct subset-oracle instances; a second implementation using sorted signed sums checked 70 additional cases with 17–23 vectors.
- 314 full-size or near-threshold fixtures (202 unique, 112 ambiguous; 8 at n=4,096). Every ambiguous output was checked by reconstructing both gifts and recomputing their two sums. Unique inputs include: modular mixed superincreasing families; tilted and untilted integer embeddings of additive-distinct sets independently verified by an exact one-dimensional subset bitset; direct products over two coprime moduli; and skewed collinear/oblique families. Dense late collisions cover pathological cases that forced several early variants to spend 0.2–0.9 s. The hardest final files admit adaptive superincreasing certificates at n=27. The 96 held-out seeds were additional to the initial three-seed construction, not private judge data; the cache-local fallback was improved after seeing their first results.
- 618 checks forcing the exact bitmap join independently of the adaptive dispatch, including 360 additional fresh comparisons with the independent sorted-signed-sum oracle. ASan+UBSan replayed all 314 workload fixtures successfully; LeakSanitizer disabled for the sandbox.
- Files: `fixtures/`, `manifest.tsv` (answers and input hashes), `raw-final.tsv`, `final-timing.tsv`, and `repeat-final.tsv`.

## Replay

```sh
mkdir -p work
export TMPDIR="$PWD/work"
g++ -std=gnu++23 -O2 -static -s jigsaw.cpp -o work/jigsaw
g++ -std=gnu++23 -O2 -static -s reference.cpp -o work/ref
python finalcheck.py
python repeat.py
g++ -std=gnu++23 -O2 -static -s forced.cpp -o work/forced
python forcedcheck.py
g++ -std=gnu++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie jigsaw.cpp -o work/sanitized
python sanitize.py
```

`replay.py`, `extra.py`, and `certified-cyclic-seeds.tsv` are deterministic inputs to the replay. The large Python integer bitsets in the independent additive-family check require a few hundred MB of RAM. Only public, unauthenticated statement and standings were used; source snapshots are in `statement.html` and `statistics.html`.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced both official samples, 1,592 direct subset checks, and 70 independent sorted signed-sum decisions. All 314 regenerated legal certified fixtures agreed, including recomputation of the output witness for each collision. In the pinned seven-run replay the worst wall median was 14.302 ms. The gate rounds the prior more conservative 14.361 ms value to 14.4 ms against 0.32 s. This is a local screening ratio, not a judge-speed claim.

## Detailed correctness argument


Two gifts have the same sum exactly when some nonzero coefficient vector in {−1,0,1} has vector sum zero. Its positive and negative supports give an answer, and both are nonempty because every piece count is positive. We never accept a projected collision alone.

## Why at most 32 input vectors suffice

For any 32 allowed vectors, independently include each with probability 1/2. For the resulting sum S with mean μ, E‖S−μ‖² = ¼∑‖vᵢ‖² ≤ 268,435,456. At least half the 2³² subsets land in the closed disk of radius √536,870,912 about μ by Markov's inequality. That disk contains fewer than 2³¹ lattice points: unit squares centered at those points have disjoint interiors, and all lie in the disk of radius √536,870,912+√(1/2)<23,172. Its area is <1.69·10⁹. Thus two different subsets of the **first 32 vectors** have the same sum; additional vectors cannot restore uniqueness. For shorter inputs every vector is considered.

## Safe shortcuts

1. Test equal sums of subsets of size at most two. If not found, project onto coordinate axes and lines normal to input vectors. A coefficient is forced zero if its projected magnitude exceeds the sum of all other magnitudes. If the nonzero projected magnitudes have distinct subset sums (checked by shifted bitsets), every coefficient away from this projection's kernel is forced zero. For any j, let g be the gcd of all pairwise determinants among the other vectors. If v_j participated, it would be an integer combination of those others, hence det(v_j,v_k) would be divisible by g for every k. When g=0 every such determinant must vanish instead. Remove only vectors with one of these proofs; repeat. A collinear remainder is exactly one-dimensional because all x coordinates are positive. Prefix subset bitsets reconstruct both sides at the first collision.
2. A packed scalar `x*262144+y` vanishes for a signed sum of up to 32 vectors iff both coordinates vanish, since |∑εᵢyᵢ|≤131072. The short unpermuted and permuted probes return only checked complete relations. Their failure does not certify anything.
3. For any linear form and integer modulus m, a genuine relation must project to zero. If its centered magnitudes after optional unit rescaling form a superincreasing sequence of total <m, a nonzero signed sum is nonzero modulo m. More generally, a signed suffix of magnitude sum R cannot eliminate a residue whose centered magnitude exceeds R. A bounded DFS prunes precisely this case, checks surviving leaves using the packed original sum and restores the actual signs. Concentrated coordinate/oblique projections or repeated carries 2v_i±v_j suggest a basis and modulus. Nothing is assumed about the suggestions: only the independently valid certificate or complete DFS can return YES. An expired node budget is inconclusive.
4. A second bounded DFS picks up to two small cyclic projections generated by determinants of an original vector with each column. Every integer projection is valid independently of how the modulus was discovered. Exact suffix DP computes all residues attainable with ternary coefficients: row k+1 is the union of row k and its two cyclic shifts. At a search node the remaining columns must cancel the partial sum in each quotient. These reachable sets are symmetric; otherwise prune. Original two-dimensional sums are checked at leaves. The all-zero choice is barred, and global sign reversal allows the first chosen sign to be positive. As above, timeout cannot declare YES.

## Unconditional fallback

Split the remaining columns into halves of at most 16. In each half enumerate all nonzero ternary vectors up to sign, taking the highest nonzero digit positive. A zero sum within a half is already an answer. Otherwise hash the absolute packed sum of each left assignment with a signed balanced-ternary witness code, preserving its orientation. On the right, a matching magnitude implies equality or opposition; choose the appropriate sign for the left coefficient vector. No match in either half is equivalent to no nontrivial relation. No fingerprint or approximate equality is used. Even if several left assignments have the same magnitude, any one can realize the matching relation because left and right columns are disjoint.

There are at most (3¹⁶−1)/2 canonical entries per half. The largest linear-probing table is 2²⁵ 64-bit words (256 MiB), below the official 2 GiB limit. This is a practical expected-constant-probe hash lookup, not a proof of a universal 16 ms running time. Signed-difference and packed witness fields fit in their stated 64-bit/32-bit types. All fast-path budget failures continue to the exact fallback.

For 22–28 surviving columns, the final exhaustive join can be smaller in cache than the full dictionary. The balanced codes are enumerated as a Cartesian product of two small blocks in each half. Build two bitmaps containing every magnitude of a left assignment, in two different modular hash projections. Enumerate the right and retain every code passing both tests; bit collisions at this stage can only add candidates. Store the complete right keys for these candidates, then re-enumerate the left and confirm equality of the complete packed keys. Empty- or within-half witnesses are dealt with separately. This computes exactly the same join, never taking a bitmap hit as an answer. One fixed-size dispatch skips the optional quotient searches at 27 survivors: there the exhaustive bitmap join is generally faster than first exhausting speculative searches.
