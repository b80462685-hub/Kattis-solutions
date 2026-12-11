# eightgon: local and Kattis statistics

[Problem](https://open.kattis.com/problems/eightgon) · [Public statistics](https://open.kattis.com/problems/eightgon/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](eightgon.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T21:12:11+00:00; verdict/rank observation finished 2026-12-10T21:12:47+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `0e0505de037a128f4ab2bec9ea67a0085c2f98269aa32cafeeb752f03b95fdae`.
- Test cases reported: 37/37.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.55 s, #2 0.60 s.
- After: #1 0.05 s, #2 0.55 s.
- Speedup vs post-submission #2: 11×.

## Local validation notes, recorded before judging

# Large Eightgon Collider

Official statement and public all-language runtime table retrieved 2026-12-10 UTC using GET: https://open.kattis.com/problems/eightgon and https://open.kattis.com/problems/eightgon/statistics. #1: Jeroen Krijgsman, C++, **0.55 s**; #2: **0.60 s**. No submissions or Kattis benchmarking.

There is one east-pointing edge in any valid octagon. From its starting vertex, a forward half travels E, NE, N, NW; a backward half travels NW, N, NE, E. For each start and common opposite endpoint, multiply the two half-path counts. Any such pair gives a valid octagon: the resulting closed chain has eight positive-length edges in directions cyclically spaced 45 degrees apart. Relative to any of its edges, the signed perpendicular increments for the other edges are first positive, then negative, with total 0 and zero increment for the opposite parallel edge. Thus every nonadjacent vertex is strictly on the left side, which ensures convexity and that all vertices are distinct.

Each directional transition is an exclusive prefix sum on sorted parallel lines. This replaces path/edge enumeration by eight O(n) passes per start; the AVX2 kernel packs eight consecutive starts into each vector. Runtime dispatch includes a scalar fallback. The count between one pair of endpoints after four steps is at most n²: the first and last interior vertices determine the middle one by intersecting the two inner directions. The total is at most n⁴ since vertices 1,3,5,7 determine the other four. Thus lanes fit in 32 bits and total in 64 bits. Runs in O(n²) time and O(n) memory; coincident coordinate entries represent the same detector location and are deduplicated.

AMD EPYC 9V45, G++ 14.2.0 `-std=c++20 -O3`, 2026-12-10 UTC: both official samples (1 and 15); independent direct directional DFS oracle passed 1,050 randomized grids up to 49 points. 12 maximum-size (n=5,000) stresses included dense grids, skew grids, 45-degree rotated grids, thin collinear sets and sparse clouds; scalar and AVX2 matched exactly on all 12. Seven timed subprocess runs per family, worst local median 14.19 ms and worst single 21.37 ms, wall including startup and captured stdout. This is locally below 0.183 s, not a measured or guaranteed 3× Kattis improvement.
