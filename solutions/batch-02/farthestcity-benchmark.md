# farthestcity: local and Kattis statistics

[Problem](https://open.kattis.com/problems/farthestcity) · [Public statistics](https://open.kattis.com/problems/farthestcity/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](farthestcity.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T00:02:46+00:00; verdict/rank observation finished 2026-12-11T00:03:56+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `1b6b75c2e4cc68c47f9b90545b24cc015e7fc1955ba4ce79ea1a18d3c88ede87`.
- Test cases reported: 92/92.
- Judge runtime: 0.08 s.
- Runtime rank: 1.
- Shortest-code rank: 3.
- Before: #1 0.46 s, #2 0.57 s.
- After: #1 0.08 s, #2 0.46 s.
- Speedup vs post-submission #2: 5.75×.

## Local validation notes, recorded before judging

# Farthest City (2026-12-10 UTC)
[Official statement](https://open.kattis.com/problems/farthestcity), [all-language statistics](https://open.kattis.com/problems/farthestcity/statistics), public anonymous GET at approximately 23:02 UTC: #1 0.46 s C++ (2026-10-31 07:41:36), #2 0.57 s C++. A displayed 6x win requires <=0.07 s, with local worst-family median screen <=0.0575 s.
Original O(n) solution: connected n-vertex n-edge graph is unicyclic. Leaf stripping with XOR-compressed remaining edges removes the attached trees and collects their two greatest weighted descents. Two circular half-circumference monotonic-queue passes give the maximum distance via each other cycle root. Reversing the pruning order reroots into every tree, excluding each child's own branch from its upward contribution.
Official sample exact, plus 1,300 independent all-pairs Floyd-Warshall oracle graphs. Six n=300,000 max families: constant and varied all-cycle, shuffled long tail, mixed cycle-tree sizes, random trees and star near small cycle. Seven runs/family, AMD EPYC 9V45, GCC 14.2.0 -O2 C++17. Worst family CPU median 0.0355 s; worst wall 0.0399 s; max RSS 33264 KB. Synthetic times are not judge speedups; no submission/auth/publish performed.
