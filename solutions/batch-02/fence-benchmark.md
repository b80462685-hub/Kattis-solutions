# fence: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fence) · [Public statistics](https://open.kattis.com/problems/fence/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fence.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T22:12:25+00:00; verdict/rank observation finished 2026-12-10T22:12:47+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `b5bd5eb74997a33ce724d351d993449fe9a975adb8f949efe671acc1461b939e`.
- Test cases reported: 5/5.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.27 s, #2 0.46 s.
- After: #1 0.01 s, #2 0.27 s.
- Speedup vs post-submission #2: 27×.

## Local validation notes, recorded before judging

# Wooden Fence: local 6× screening (2026-12-10 UTC)
Official statement https://open.kattis.com/problems/fence and public all-language leaderboard https://open.kattis.com/problems/fence/statistics (~21:16 UTC): displayed incumbent #1 0.27 s, #2 0.46 s. Target against old #1: judge <=0.045 s (at displayed resolution, 0.04 s), local screening <=0.03375 s.

Original C++17. Branch on cut/keep, with a greedy feasible upper bound. The perimeter of the already kept subset lower-bounds the final required wood; exact suffix Pareto frontiers over cut cost/wood bound the extra loss needed to pay it. If even the largest possible remaining kept hull fits using the current wood, accept the entire remaining set at once. Hull perimeters cache by subset; deleting its highest x-ordered point reduces to a previously cached monotone-chain pair, which supports append by bit-mask pops, so no per-subset sort or list allocation. Near-integer comparisons recompute edge lengths in long double.

Official sample exact. Independent Python enumerates every cut subset and recomputes geometric hulls separately; 840 cases passed. Thirteen maximum workloads (100 cases each with N=16) cover random, convex, collinear, nearly uniform or equal costs, clustered hulls, and near-power-of-two weights that induce dense Pareto frontiers. Worst family median 0.0154 s and worst single run 0.0178 s wall (0.0177 child CPU); former is 17.5× below public #1. GCC 14.2.0 -O3 -std=c++17 on AMD EPYC 9V45 with startup and filesystem I/O. Hidden worst cases for an enumerative search can differ; this is strong headroom, not a judge speed claim.
