# greatestpair: local and Kattis statistics

[Problem](https://open.kattis.com/problems/greatestpair) · [Public statistics](https://open.kattis.com/problems/greatestpair/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](greatestpair.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T06:13:13+00:00; verdict/rank observation finished 2026-12-11T06:13:53+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a07ae9d4f2327b2f61a9be11abfc4a69c1325c24a2cc93c7f91329452df54819`.
- Test cases reported: 50/50.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.33 s, #2 0.66 s.
- After: #1 0.05 s, #2 0.33 s.
- Speedup vs post-submission #2: 6.6×.

## Local validation notes, recorded before judging

# Greatest Pair exact offline candidate

Official normal batch [statement](https://open.kattis.com/problems/greatestpair) and [public statistics](https://open.kattis.com/problems/greatestpair/statistics), read-only inspection. The displayed public minimum was **0.33 s** (Jeremy Lim). The input is a sequence of positive-weight trees with a zero sentinel; each tree prints one exact integer. The sum of n is at most 100,000, labels are at most 500,000, and weights at most 1,000,000. No submission or judging was done.

## Exact algorithm

For each d, let S(d) be the vertices with labels divisible by d. The answer is the maximum of d times the diameter of S(d): every such diameter term is at most the greatness of one of its pairs, and taking d equal to the gcd of an optimal pair reaches its greatness.

In a positive-weight tree metric, the farthest point of a set from any fixed reference is a diameter endpoint of that set. Also, the farthest point from any query vertex is attained by one of the two diameter endpoints. To see the first assertion including ties, project onto a fixed diameter of the set. A point is constrained to be at height at most the distance of its projection from either end. Equality in the upper bound to an arbitrary reference projection forces the maximizing point to be at full diameter distance from one endpoint. The second assertion follows via the same projection bound. Consequently each exact-label class may be replaced by its diameter endpoints: all equal-label pairs are solved immediately, and between two classes a maximum-distance pair occurs among their representatives.

A single weighted preorder layout produces the tree metric. RMQ of the parent preorder indices on (preorder(u), preorder(v)] gives LCA(u,v); the least parent index is the LCA because the search interval crosses a child-subtree boundary of that ancestor. Four-site blocks separate prefix/suffix queries from a sparse table of block minima. The two global diameter endpoints A,B, their distance D, and all radial distances are computed by preorder projections. For any two vertices with projections onto A–B, their distance is at most the sum of the appropriate two radial distances minus D. Thus max_{u ∈ S(d)} dist(A,u) + max_{v ∈ S(d)} dist(B,v) − D is a valid diameter bound. If it is attained by those two extrema, the group is solved; otherwise scan from its farthest point from A, an exact diameter endpoint. The depth of the common ancestor of the group's minimum/maximum preorder coordinates gives another safe bound before scanning.

The dense search enumerates multiples in descending candidate-d order and the sparse search builds only divisors of present labels, storing groups only after a collision. A lower bound seeded by measured pairs permits skipping d whenever its valid diameter bound times d cannot beat the incumbent. Distinct labels cannot share a divisor larger than half the label universe. A further envelope admits labels only once d is at most their possible largest shared divisor: if label x has no larger present multiple, any shared divisor with another distinct label is proper, hence at most x divided by its smallest prime factor. Equal-label pairs are already handled. An optional exact phase first solves every pair involving either terminal label, removing those labels from the later envelope when this sharply improves its geometric bound. No bound used for pruning is a statistical estimate.

For small trees, distances from a rooted earlier vertex are copied plus one weighted edge, generating the full symmetric matrix in quadratic time. Divisor membership is a bitmask, and comparing against prior members is exact. Cached sorted top divisor prefixes only seed real lower bounds and continue through all still-admissible divisors. A verified common label factor may be divided out and restored in the answer.

For a tree of moderate size with a dominant edge, cut the edge into two components. Distances of cross pairs are the sum of their distances to the two cut endpoints plus the edge weight. Project each label's prime exponents to the maxima on the opposite side, which preserves every cross-pair gcd. For each divisor, a cross maximum therefore depends only on the two largest rooted depths, one on each side. Then solve the two internal problems when their exact side diameter times their largest label can still improve the answer; use a direct guarded matrix for tiny sides and a sparse divisor grouping with binary lifting for other sides. This specialized route remains exact irrespective of the heuristic choosing it. All score products fit signed 64 bits.

## Reproduction

From the problem directory:

    export W=/workspace/shared/greatestpair-replay
    mkdir -p "$W/data" "$W/tmp"
    export TMPDIR="$W/tmp"
    for script in gen extra breaks bridge bridge_more; do python "validation/$script.py" "$W/data"; done
    g++ -std=gnu++23 -O2 -static -s greatestpair.cpp -o "$W/final"
    g++ -std=gnu++23 -O2 -fsanitize=undefined -fno-sanitize-recover=all greatestpair.cpp -o "$W/ubsan"
    g++ -std=gnu++23 -O2 -static -s validation/reference.cpp -o "$W/reference"
    "$W/final" <validation/sample.in | diff -u validation/sample.out -
    python validation/unit.py "$W/final" "$W/ubsan"
    for f in "$W"/data/gp-*.in; do
        "$W/reference" <"$f" >"$W/expected"
        for e in final ubsan; do
            "$W/$e" <"$f" | diff -u "$W/expected" - || exit
        done
    done
    python validation/paired.py 13 "$W/final" "$W/data"

The independent small Python oracle traverses each weighted tree from every source and explicitly evaluates every pair gcd. The large C++ oracle uses binary-lifting LCA and materializes all divisor sets, finding each diameter with two direct distance scans; it does not use either pruning envelope or dominant-edge decomposition. Its small trees also use literal traversal. Input generation tests random/structured trees, many individual tiny or medium test cases, clustered high gcd, prime and semiprime weighted outliers, divisor-rich labels, and dominant bridges at sizes around the specialized solver's thresholds.

## Results

GCC 14.2.0, AMD EPYC 9V45, GNU++23 -O2 static, with no machine-specific compiler target or runtime SIMD requirement. Both benchmark files use one-CPU affinity, a warm regular-file input, output writes to /dev/null, and shuffled end-to-end subprocess timings.

| Run | Fixtures | Repetitions | Median of medians | Worst wall median |
| --- | ---: | ---: | ---: | ---: |
| Primary | 53 | 13 each | 10.854 ms | 16.216 ms (divisor-rich small trees) |
| Replay | 53 | 11 each | 10.902 ms | 15.944 ms (many size-16 trees) |

The two worst medians are **20.35× and 20.70×** against the displayed platform 0.33 s, a local cross-machine comparison only. Individual wall samples include scheduler outliers, retained in the CSV. All 53 stress fixtures (148,658 total trees) matched the independent exact reference both in the static build and the UBSan build; these also passed 1,450 literal small cases, the official sample, CRLF/no-final-newline input, and a whitespace boundary exceeding the fast input buffer. The candidate source SHA256 is a07ae9d4f2327b2f61a9be11abfc4a69c1325c24a2cc93c7f91329452df54819.

Root replay exact GNU++23 -O2 static flags: official sample, 1,450 literal oracles, and all 53 full-budget fixture comparisons against the independent unpruned implementation; worst wall median 16.382 ms.
