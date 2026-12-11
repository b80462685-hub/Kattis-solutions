# theline: local and Kattis statistics

[Problem](https://open.kattis.com/problems/theline) · [Public statistics](https://open.kattis.com/problems/theline/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](theline.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T19:00:55+00:00; verdict/rank observation finished 2026-12-10T19:02:00+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `7b6812cc57ccde9bbf9a40ede9a1289960198127702a73a057024e111b9b87b2`.
- Test cases reported: 691/691.
- Judge runtime: 0.26 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 1.09 s, #2 1.41 s.
- After: #1 0.26 s, #2 1.09 s.
- Speedup vs post-submission #2: 4.19×.

## Local validation notes, recorded before judging

# The Line local validation

Public [statement](https://open.kattis.com/problems/theline) and [statistics](https://open.kattis.com/problems/theline/statistics) fetched by GET on 2026-12-10 UTC. Displayed all-language #1/#2 were 1.09/1.41 s (both C++). One third of #2 is 0.47 s.

For ordered endpoints x,y and each ordered trip s,t the saved distance is max(0,t−s−1−abs(s−x)−abs(t−y)); using the opposite teleporter orientation cannot improve an ordered trip. Holding y fixed gives a convex function between consecutive s coordinates; maximizing therefore needs only those candidate x values (outside their range, clamping improves). For an interval of candidate x coordinates, allow each trip to choose its own optimal x within the interval, giving a triangular function of y with maximum at t. Its sum bounds the true objective across the interval, and is exact on singletons. Evaluate the sum via sorted slopes and prune subintervals whose bound is no better than our existing exact score. The endpoint formulas permit linear sweeps over four fixed trip orders. A bitset directory quickly filters trips with positive height; a sparse event sweep covers very small active sets. It remains exact without any pruning assumption: the dense sweeps take at most O(K²) work over the full search tree, and a conservative bound including the sparse event sorts is O(K² log K). Optional bitsets consume O(K²/64) machine words.

2026-12-10 18:38 UTC: all three official examples and 1,600 exhaustive station-pair comparisons passed. AMD EPYC 9V45, GCC 14.2.0, `-std=c++17 -O2`. Full K=10,000 synthetic workloads, checked against independently enumerating all candidate s values: child CPU medians 0.1490 s uniform, 0.1541 s skewed random, 0.004–0.078 s on seven additional patterns, and 0.2371 s sliding with a broad plateau. Sliding stress with widths 2–1,000 times the grid spacing used at most 0.2272 s child CPU. Largest recorded CPU measurement was 0.2430 s, and largest observed child RSS was 103,296 KiB. Timings include process startup and buffered IO. These are local synthetic results, not measured on Kattis hardware or hidden tests; no judge acceptance or speedup is claimed.
