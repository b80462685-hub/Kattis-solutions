# jeopardisedjourney: local and Kattis statistics

[Problem](https://open.kattis.com/problems/jeopardisedjourney) · [Public statistics](https://open.kattis.com/problems/jeopardisedjourney/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](jeopardisedjourney.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T20:52:12+00:00; verdict/rank observation finished 2026-12-10T20:52:47+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `17ee308cf2b62c02fc204e51536f50cfb0de4f6e1979496202fd7ab7a76789ee`.
- Test cases reported: 37/37.
- Judge runtime: 0.06 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 1.01 s, #2 1.08 s.
- After: #1 0.06 s, #2 1.08 s.
- Speedup vs post-submission #2: 18×.

## Local validation notes, recorded before judging

# Jeopardised Journey

Official [statement](https://open.kattis.com/problems/jeopardisedjourney) and [overall statistics](https://open.kattis.com/problems/jeopardisedjourney/statistics) read December 10, 2026 UTC: current displayed #1 Gustavo Fadel, C++, 1.01 s; #2 1.08 s. Threefold target: 0.3366 s.

Use exact integer BVH segment visibility: hills are closed disks, and glades strictly between endpoints on the segment also block a direct graph edge (necessary for official sample 2). Direct home neighbors, certified safe anchors, and a sparse nearest-neighbor graph cheaply prove many destinations safe. For unresolved vertices, retain all edges incident to them and the earlier sparse proofs for already safe vertices. Skipping other safe–safe edges cannot change reachability after a wolf deletion: a path can start again at its last safe vertex, which has a certified path from home after any deletion except itself. The one-gateway and common-circle rectangle tests can prove an entire unresolved set unsafe. The exact geometric fallback sweeps each unresolved source, keeping just the nearest target on each ray. On any ray hitting two disjoint disks, their entry/exit products equal powers at the source, so nearest-disk order is the power order. Near tangent comparisons use integer dot and cross tests. Lowlink identifies root blocks of the resulting visibility graph.

Both official samples pass. 1,300 random candidate draws with disjoint integer disks and exact brute-force segment visibility plus vertex-deletion BFS checked normal operation and an instrumented build forcing full visibility construction. Six geometries with g=h=2,000, each timed three times: collinear, scattered mesh, wall screen, dense blocking mesh, unbalanced pockets, and balanced separated pockets. Observed 0.0019–0.0263 s child user+system CPU including I/O and startup. Hosts and hidden suites differ; sparse certificates do not cover every geometry, so there is no judge result or universal threefold runtime guarantee. AMD EPYC 9V45, GCC 14.2.0, -std=c++20 -O3, no architecture flag.
