# tiles: local and Kattis statistics

[Problem](https://open.kattis.com/problems/tiles) · [Public statistics](https://open.kattis.com/problems/tiles/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](tiles.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T19:02:43+00:00; verdict/rank observation finished 2026-12-11T19:03:11+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `79557e50eff7fa82aaacb97c42e373f14844c063d4c1a7c8d77c24b2ae63f1a2`.
- Test cases reported: 6/6.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.16 s, #2 0.16 s.
- After: #1 0.02 s, #2 0.16 s.
- Speedup vs post-submission #2: 8×.

## Local validation notes, recorded before judging

# Tile Cutting (tiles) — offline reserve, 2026-12-11 UTC

**Decision: reserve, not a 20× robust pass; no submission or push.** The source is 14,331 bytes (SHA-256 79557e50eff7fa82aaacb97c42e373f14844c063d4c1a7c8d77c24b2ae63f1a2). Its 8,487-byte generated include gives aggregate upper/lower inequalities, **not** an answer or winner lookup. The result merits a finite-domain preprocessing disclosure if published. A strictly algorithmic no-precomputed-data variant is the slower whole-domain transform, not the speed quoted for the candidate.

**Comparator caveat:** the retained unsigned catalogue row says 0.16 s for Tile Cutting. This is not a freshly verified #1/#2 podium and no speedup here is judged. Particularly small/repeated batches reach 0.6–1.7 ms on an uncontended pin, so rounded 0.00 s is a material risk. Recheck positive public ranks and eligibility before any external decision.

**Correctness:** independent complete exact transforms modulo 998244353 (C++ DIF/DIT) and 1004535809 (Python/NumPy bit-reversed DIT, separate prime-exponent sieve) agreed on every area 1 through 500,000; a third float FFT rounded to the same integers. All four exact coefficient implementations (AVX-512 VNNI, AVX2, SSE2, scalar loop with vectorization disabled) individually matched the exact independent domain; all prediction inequalities and divisor counts passed. The literal geometric oracle counts by enumeration of four boundary points, midpoint and shoelace, and exhaustively tests the 2,080 intervals up to area 64. The official sample, all 2 discovered equal-score interval-maximizer pairs, bin/wheel/square boundaries, adversarial randomized ranges, near-tie Cartesian pairs, partitions, dense/sparse threshold edges and cached singletons are included. 56 complete inputs / 26,583 query answers, including 53 maximum-count batches (500 queries each); five CLI variants match. 1,019 distinct exact dots are forced by one near-tie batch; one high-area batch forces 171,526,758 half-dot terms. Both return independent first-maximum answers. The full corpus of inputs and outputs is only 787,474 raw bytes.

**Initial frozen timing evidence:** GNU++23 GCC 14.2.0, -O2 -static -s, AMD EPYC 9V45. Two pinned cores (7 and 4), regular file and true stdin pipe, shuffled fixture/variant order within each repetition, one warmup plus five measured, full expected stdout checked at every start. Wall is process launch to collected stdout; CPU is child user+system. CPU/wall maxima below are worst medians across all individual fixtures and both pins/routes; these separate maxima need not come from the same fixture. Ratios use the provisional 160 ms comparator.

| frozen variant | worst CPU ms / margin | worst wall ms / margin |
|---|---:|---:|
| default, runtime dispatch | 6.977 / 22.93× | 10.155 / 15.76× |
| no AVX-512, AVX2 | 6.478 / 24.70× | 13.315 / 12.02× |
| x86-64 baseline SSE2 | 10.503 / 15.23× | 16.204 / 9.87× |
| conventional exact C++ full transform+RMQ, 4 max-domain-scale controls | 52.512 / 3.05× | 79.078 / 2.02× |

Pin 7 default worst wall 7.345 ms regular / 5.661 ms pipe. Pin 4 default worst wall 9.745 ms regular / 10.155 ms pipe. Slower measurements are not discarded. The fallback's 16.204 ms wall was core 4 on the disjoint-width-333 family. The expanded-16-bit SSE2 trial sometimes helped but slowed high-singleton runs and multiple adverse pin-4 batches; it was not incorporated. Its separate paired 11/12-run median wall for the original SSE2 on cart_high was 19.585 ms vs the trial's 19.332 ms (8.17× original), not silently replaced by the more favorable main matrix. The prototype's prior pilot results and all summary logs are retained. See bench-raw.tsv (4,128 checked starts), bench-summary.log, sse2-trial.log, and pilot-v1.log / pilot-v2.log.

**Reproduction:** use REPLAY.sh; CHECK_ONLY=1 skips only process timing. The script creates a separate replay tree, regenerates the entire arithmetic certificate, compiles and checks the independent references, regenerates all fixtures, compares their hashes/traces and the exact source hash. For the timing stage the host needs available CPUs 7 and 4; alternate pins require an explicit, separately labeled adaptation. No benchmark is a theorem about all legal inputs, timing on other CPUs, or judge display.
# Tile Cutting — geometry, arithmetic, finite bounds

Let the bounding rectangle's sides be X and Y and its four contact points in counterclockwise order be (x,0),(X,y),(u,Y),(0,v). Each rectangle side contains at most one vertex, since two would give a parallelogram edge on that supporting line. Each of the four vertices touches at least one side, so the total of four available vertex–side incidences forces every vertex to touch exactly one side, not a corner. A nondegenerate parallelogram has diagonals with the same midpoint, so u=X−x and v=Y−y. Conversely any positive x,y,u,v gives a valid rectangle of dimensions X=x+u,Y=y+v and a valid cut. Shoelace gives the area xy+uv. The shapes are counted in their anchored orientation; swapping coordinates/factors may change the cut and is not an equivalence. Since xy+uv≥max(X,Y), the literal bounded-area geometry oracle enumerates every possible rectangle by capping each side at the area limit.

Define d(k) as the number of ordered positive factorizations of k (the divisor count), and d(0)=0. The number of cuts is therefore
$$
F(n)=\sum_{k=1}^{n-1}d(k)d(n-k).
$$
By Cauchy–Schwarz this is at most the sum of all d(k)^2 for k=1..500000, exactly 184,200,035. Thus the usual 1,048,576-point zero-padded convolution modulo either prime in our independent references has no wrapping and yields the actual integers (including F(1)=0).

**Exact selected coefficient.** Write d(k)=2h(k)+s(k), where s is the characteristic function of positive squares (divisors pair under t↔k/t). Symmetry and expansion give
$$
F(n)=8\sum_{1\le i<n/2}h(i)h(n-i)+[2\mid n]4h(n/2)^2+
\sum_{j\ge1, j^2<n}(2d(n-j^2)-s(n-j^2)).
$$
The last sum is 4 times the mixed h–s convolution plus the s self-convolution. The odd-divisor pair sieve gives d at odd arguments; if i=2^a u with u odd, d(2i)=(a+2)d(u). Sieve once up to the largest queried endpoint; store h in forward and reverse order so the first sum is a contiguous byte dot product. The maximum d in the domain is 200 by both complete independent sieves. Hence h≤100; signed-byte reads and the AVX2 intermediate saturating pair sums (≤20000) are exact, and every partial accumulator fits signed int. GNU x86 runtime CPU dispatch is guarded; the x86-64 baseline uses SSE2, and the non-SSE2 loop uses standard scalar multiplication. Reported counts are exact, not model outputs.

**Why a small, reproducible certificate?** We avoid materializing the transform on each run, which costs about 49–53 ms here on max-domain inputs. The problem fixes a small complete area domain. Offline, exact arithmetic certifies a *shared coarse upper bound* and *shared model error ranges*, not per-area answers. Let g=gcd(n,2520), b=floor(n/16384). Set
- C[b,g] to the maximum ceiling of 32 F(j)/j over that cell (zero on an empty cell);
- r[b] to the maximum of 0 and F(j)−E(j) in that bin;
- t[b] to the maximum of 0 and E(j)−F(j) in that bin.

Thus U(n)=floor(n C[b,g]/32)≥F(n) and E(n)−t[b]≤F(n)≤E(n)+r[b]. E is the exact **integer** function in arithmetic.inc: an integer logarithm surrogate and divisor moments Σ(n/d), Σ(n/d)L(d), Σ(n/d)L(d)^2 over divisors d of n; the latter log surrogate is additive in the rounded prime logs. Prime powers are handled by multiplying the corresponding three moments and collecting degree ≤2. A floating regression motivated the six fixed coefficients, but its accuracy does not enter correctness. Every upper/lower inequality is verified in integer arithmetic on the complete stated domain. certify.cpp regenerates every entry; the independent modulus/independent divisor sieve and exhaust.cpp recheck each bound. The 31×48 wheel coefficients, two 32-entry error arrays and one 129-entry log interpolation table are printed in cert.inc. The source contains **no array of exact F values or winning areas**, and all selected exact counts are computed from the definition at runtime. This is disclosed as finite-domain certified preprocessing, not a universal divisor theorem or a zero-preprocessing speed claim.

**Query.** The largest U in a block of 32, and its max-tree ancestors, bound all descendants. In sparse mode scan the range; in dense mode visit high-bound nodes first, dropping only nodes whose maximum U is strictly below a known lower bound. Visit a candidate only when U and E+r can still reach that lower bound. Update the lower bound using the largest E−t observed so far. Try the most promising stored E exactly first, then evaluate each surviving E+r that can reach the current exact best. Lower bounds never exceed the true range maximum. A true maximizer can never be dropped by a strict comparison; the identical candidate visited from two ancestors need only be considered once. Exact comparisons preserve the smaller area on equal scores. Singletons bypass the range search; all memoized exact counts are keyed by the actual area, independently of a query.

**Complexity.** The sieve is O(N log N) with O(N) memory. Sparse ranges use linear bound scans; the full coarse index is built once in O(N). A query costs its visited bounds plus O(log N) factor work per new full estimate and O(j) bounded dot work for each previously uncached qualifying coefficient j; a repeated exact area is O(1). There is no assertion that all possible queries attain the measured medians or a particular number of survivors. The conventional full-transform comparison pays O(N log N) convolution and O(log N) per range query after indexing. No floating operations or NTT are needed in the timed candidate itself.

Root independently regenerated the bounds include byte-for-byte, verified all 56 fixture digests, and matched independent exact outputs via file and stdin pipe with judge-style flags. Conservative gate includes the 19.585 ms adverse SSE2 replay.
