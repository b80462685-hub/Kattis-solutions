# fencesmakegoodneighbors: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fencesmakegoodneighbors) · [Public statistics](https://open.kattis.com/problems/fencesmakegoodneighbors/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fencesmakegoodneighbors.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T16:43:29+00:00; verdict/rank observation finished 2026-12-11T16:43:56+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `05a3bbe4b49f5aaa8ed51d97d379ed05b414b5c97323ef6af8d9d189b8095ccf`.
- Test cases reported: 20/20.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.19 s, #2 0.21 s.
- After: #1 0.02 s, #2 0.19 s.
- Speedup vs post-submission #2: 9.5×.

## Local validation notes, recorded before judging

# Fences Make Good Neighbors: offline speed screen, 2026-12-11 UTC

The official [ordinary problem](https://open.kattis.com/problems/fencesmakegoodneighbors) allows at most 500 vertices; Kattis’s [all-language runtime leaderboard](https://open.kattis.com/problems/fencesmakegoodneighbors/statistics) showed **0.19 / 0.21 / 0.24 s** (public CLI snapshot, 14:44:15 UTC). No submission or judged result by this worker.

## Algorithm and correctness

Give each clockwise chain from vertex i through j a region bounded by its root chord (i,j). A boundary house is forbidden; otherwise the positive side of that chord is exactly the chain's interior. Count the root chord cost in each subproblem, taking exterior polygon edges at zero. The dual graph of a polygon triangulation is a tree: the separating diagonals are precisely the crossed dual edges on the path from the face containing one house to the face containing the other. We need distance exactly two.

The primary interval value has three meanings. A region with no house needs its ordinary minimum triangulation cost. With one house it requires that house in the triangle on the root chord (depth zero). With both it requires distance exactly two. A second value for regions with one house requires depth one. At split vertex k, the two child regions and the root triangle partition the parent; choose their independent best triangulations and add the root chord.

* If the parent is empty, both children are empty. If it has one house, the new depth is zero when it is on the root triangle, and one when its child depth was zero.
* With two houses, both in the same child require that child's distance-two optimum. A house in each child requires both at depth zero (one step to the root triangle from each). One on the root triangle requires the other at child depth one. Both on the root triangle are invalid. No omitted depth can improve a legal solution.
* For every enclosed house and growing k, its location changes monotonically from right child to root triangle to left child: for fixed endpoint, the clockwise sequence of rays to successive polygon vertices is angularly ordered within its interior angle. Exact cross-product signs give both breakpoints; a k on an invalid child chord returns infinity regardless of which range owns the boundary. The two houses cut a row/column pair into at most five nonempty ranges requiring a min of pairwise sums. Stores in row-major and transposed layout keep both operands contiguous. Overall O(n³) time, O(n²) space; 32-bit orientation products/differences fit the ±3000 coordinate limit. The final costs are double throughout. No approximate split selection.
* If no polygon vertex is incident to two valid separating chords, the answer is impossible: both crossed diagonals must be sides of the same middle triangle. Failure of this necessary condition is the only early exit. Otherwise the DP is exact. A cyclic rotation toward the houses' midpoint is only a layout choice; it cannot change the optimum. AVX-512, AVX2 and packed 128-bit generic implementations take the same minima. The Linux huge-page advice is optional and its absence changes no computations.

## Verification

* All three official samples; 147 full/boundary fixtures, of which 137 have exactly 500 vertices (112 feasible and 35 impossible across all 147). Polygons are strict convex integer hulls formed from disjoint directed-edge cycles. Workloads include near-coincident houses, far- and near-perimeter pairs, highly symmetric/anisotropic or asymmetric hulls, houses on diagonals, opposite sides, cyclic rotations, coordinates at the ±3000 envelope and adversarial short ear geometry. In 47 fixtures independent certificates give an explicitly optimal-dual-distance-two witness, its isometry, or two houses inside a corner ear on the same ray with no separating chords.
* The full independent oracle uses long double and a three-entry DP at each chord for exactly zero, one or two chosen diagonals separating the houses. It classifies each diagonal separately by both orientation signs and enumerates all possible child counts for every split. It uses no production depths, range thresholds, canonical rotation, early impossibility test or SIMD. Full outputs agree within 0.000002 (official tolerance 0.001), or the exact IMPOSSIBLE string.
* Literal cross-check: exhaustively all interior lattice house-pairs in two small convex hexagons plus 1,300 seeded n=6..12 cases. Every Catalan triangulation is explicitly enumerated and its original diagonals directly tested and summed, independently of both DPs. A separate unconstrained optimal triangulation constructor recovers its faces, selects a distance-two face pair and plants strict interior integer houses; the ordinary unconstrained optimum then gives a matching lower bound and feasible witness. Its isometries are tested separately.
* Literal total: 2380 literal polygons/house pairs; 4617603 enumerated triangulations; 1313 feasible and 1067 impossible. ASan+UBSan baseline: 1380 literal polygons/house pairs; 1343126 enumerated triangulations; 821 feasible and 559 impossible. Native, generic, forced AVX2, no-hugepage generic and sanitized builds also checked every full/boundary fixture and every official example. Input reformat: reformatted 35 fixtures, 30409 integers, 4 builds, including CRLF, tabs, leading padding crossing a 64 KiB boundary and no final newline.
* With the early certificate disabled, an instrumented build checked **19,552,601 individual interval costs**, including 19,009,114 finite entries, against the independently recomputed long-double count-DP states, not just the final answer. Another 40,307,470 exact sign-pair checks compared the predicted transitions at endpoints, midpoints, and around every split breakpoint.

## Timing

Frozen original GNU++23 source SHA-256 `05a3bbe4b49f5aaa8ed51d97d379ed05b414b5c97323ef6af8d9d189b8095ccf`. GCC 14.2.0, AMD EPYC 9V45, exact static judge flags in build.sh. CPU 8. Fresh processes, shuffled family order, nine rounds per native transport, seven per fallback transport, verifying every output. CPU is measured only for the solver; wall includes its launch and waiting, with producer/consumer effects on pipe runs. Largest per-fixture median in ms:

|Route|CPU (fixture)|Wall (fixture)|
|---|---:|---:|
|native|4.2410 (111-opposed) | 4.3315 (111-opposed)|
|pipe|4.3130 (05-family) | 5.0147 (05-family)|
|both|5.0930 (115-opposed) | 6.3414 (115-opposed)|
|base|7.9900 (120-opposed) | 16.9523 (113-opposed)|
|base-pipe|9.2750 (121-opposed) | 11.2114 (113-opposed)|
|base-both|10.8900 (11-family) | 12.0835 (11-family)|
|avx2|6.6530 (114-opposed) | 6.7640 (114-opposed)|
|plain|10.2010 (25-family) | 10.4275 (25-family)|

**Native preferred-margin pass but conservative all-route reserve.** Worst native is 6.3414 ms (about 29.96× locally); forced AVX2 regular also clears 20×. Across all transports and generic profiles the worst was 16.9523 ms, or 11.21× against the 190 ms incumbent. The generic regular wall miss should not be hidden: 113-opposed ran in 7.1897–22.3671 ms; its median was 16.9523 ms even though its median CPU was 7.578 ms. The generic both-piped peak CPU also missed 9.5 ms. An earlier seven-round generic pass on the same final source produced walls of 7.8800/9.1448/8.7047 ms, but it does not replace the conservative result. These are local timings, not a Kattis outcome.

Root replay verified the archived case manifest and all 147 independent full/boundary references and three official samples in both file and stdin-pipe modes. Generic adverse wall is included in the conservative gate.
