# toursdesalesforce: local and Kattis statistics

[Problem](https://open.kattis.com/problems/toursdesalesforce) · [Public statistics](https://open.kattis.com/problems/toursdesalesforce/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](toursdesalesforce.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T23:52:45+00:00; verdict/rank observation finished 2026-12-10T23:53:12+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `dda1ebf1ebd41b21dafb8d42d865b4fac809563e1585e2e0dc630e1fe92a9f58`.
- Test cases reported: 20/20.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.36 s, #2 0.87 s.
- After: #1 0.01 s, #2 0.36 s.
- Speedup vs post-submission #2: 36×.

## Local validation notes, recorded before judging

# Tours de Sales Force: offline candidate for the 6× gate
Official [statement](https://open.kattis.com/problems/toursdesalesforce) and [all-language runtimes](https://open.kattis.com/problems/toursdesalesforce/statistics) read by public GET on 2026-12-10 UTC. #1 Jeremy Lim 0.36 s (2026-06-17). To beat current #1 by 6× needs displayed 0.06 s or less; 8× screening threshold 45.0 ms, 12× stretch 30.0 ms. No submission.

For one district, small Held–Karp DP supplies all optimal Hamilton path costs with prescribed endpoints and its closed tour. For a pair, those endpoint costs give an upper bound via the optimal two-bridge tour. If twice the shortest cross-edge is at least the sum of district diameters, replacing any two cross-edges directed A→B by within-side edges cannot increase cost. Thus some optimum has two cross-edges and the bound is exact. Convex/collinear unions are immediate. The remaining pair costs use a 1-tree Lagrangian lower bound and feasible-tour upper bound. Solve an assignment on lower bounds and refine only pairs in the best lower-bound matching; when one matched cost increases, one Hungarian augmentation restores optimality. Exact pair refinement is branch-and-bound with a memoized penalized MST on the unvisited vertices, endpoint minima, and cost dominance. Its 2-opt pruning excludes only strict improvements. The strict convex hull order may be imposed: perturb infinitesimally preserving those strict extreme points, take a noncrossing optimal tour, and retain a limiting optimal tour as perturbations vanish. Stop when the feasible total and lower assignment differ by <10^-5, well within tolerance.

Similar district shapes can certify many exact pair costs together. Establish a common correspondence and verify that the strict hull stays in the same order. For any one perturbation, the tour length difference from the exact base geometry is at least half the sum of each vertex's two smallest incident edge differences and at most half the sum of its two largest. Therefore a base tour farther above the optimal base length than the width of this interval cannot be optimal for that perturbation. Enumerate one certificate of all potentially optimal tours using the largest width over the cluster and the base tree lower bound. A 2-opt move prunes the certificate only if it is strictly improving under the edge min/max envelopes for every paired geometry. Evaluate all certificate tours on each matching pair, with an exact individual fallback if the capped certificate enumeration cannot finish. This is not heuristic nearest-neighbor restriction.

Official sample exact to displayed tolerance. Independent Python subset-DP for each joint tour and exhaustive assignment oracle checked 160 seeded cases, including ten 16-point pair instances. All 14 maximum-size family outputs were also reproduced by an exact individual-pair variant with certificate reuse disabled. Reproduce `python3 tds_verify.py ./toursdesalesforce`; add `generate` for stress inputs before invoking bench.py.

All 14 families use 50 districts, 8 points each. AMD EPYC 9V45, GCC 14.2.0, `g++ -O3 -std=c++17` without -march=native, file input/output to /dev/null, seven runs each. Median wall/CPU in ms: concentric near-translation 7.1/7.1, concentric jitter 9.2/9.2, wide concentric jitter 14.7/14.7, convex 3.1/3.0, copied shapes 7.9/7.7, clusters interleaved across districts 6.8/6.7, collinear 2.6/2.5, grid 10.5/10.5, perturbations of lattice 7.5/7.4, confined overlapping cloud 9.7/9.5, mixed thin/asymmetric 18.1/18.0, pockets 7.4/7.2, separated districts 2.5/2.4, uniform 11.0/10.7. Worst wall 18.7 ms. Worst median passes both bounds; this does not certify the judge runtime or all geometric worst cases.

Root replay: 160 oracle cases passed with a static GNU C++23 build. Replayed all 14 full-size families under judge-style flags (seven runs each); worst median 19.1 ms, worst single run 20.5 ms. The gate uses the slower replay median.
