# freebiesdistribution: local and Kattis statistics

[Problem](https://open.kattis.com/problems/freebiesdistribution) · [Public statistics](https://open.kattis.com/problems/freebiesdistribution/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](freebiesdistribution.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T20:22:17+00:00; verdict/rank observation finished 2026-12-10T20:22:52+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `edb90b6e53298997c893e9d549a3899fce8370c8bd5d85e393dfbb8222dc39d3`.
- Test cases reported: 32/32.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.47 s, #2 0.47 s.
- After: #1 0.05 s, #2 0.47 s.
- Speedup vs post-submission #2: 9.4×.

## Local validation notes, recorded before judging

# Freebies Distribution: local speed validation (2026-12-10 UTC)
Official statement and sample: https://open.kattis.com/problems/freebiesdistribution
Public all-language leaderboard https://open.kattis.com/problems/freebiesdistribution/statistics sampled 20:21 UTC: #1 0.47 s, #2 0.47 s (displayed). Candidate threshold 0.1567 s against prior #1.

Original C++17: Manhattan row distance is common to all booths, so sort by booth column and use the floor of adjacent midpoints as right-inclusive Voronoi boundaries (left booth wins ties). Sort also contestants by column via 3-pass 10-bit radix and sweep, testing exact arrival deadlines. Filter a contestant when R > X + |C−Y|, since the triangle inequality then proves she reaches every booth after Samuele. Pigeonhole exits when more booths than possible on-time contestants. Coordinates, midpoint sums and time arithmetic stay within signed int. O(N+M) fixed-width word operations and O(N+M) memory. No judge-dependent behavior.

Sample 1/1 byte-exact. Independent Python oracle chooses the argmin over all booths directly then computes exact Manhattan times. Passed 2600 random cases, 20 6000-player cases and 5 planted exact 5010-booth nonzero cases. Maximum stress: 1M booths, 1M players, all booths occupied early, scrambled 21.8 MB: 0.0261–0.0427 s wall across five runs. Uniform random rows and coordinates, 1M of each, scrambled 29.7 MB: 0.0281–0.0343 s. 500k booths with 1M distinct nearly-late players, 24.8 MB: 0.0246–0.0380 s. AMD EPYC 9V45, GCC 14.2.0 -std=c++17 -O3, process startup and I/O from filesystem included. Across all stress runs child CPU was at most 0.0424 s. Even 3× local slowdown would fit the prior #1 / 3 threshold. Different judge hardware and undisclosed test files mean this is not a measured leaderboard speedup.
