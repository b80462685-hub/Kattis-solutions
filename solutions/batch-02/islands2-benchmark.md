# islands2: local and Kattis statistics

[Problem](https://open.kattis.com/problems/islands2) · [Public statistics](https://open.kattis.com/problems/islands2/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](islands2.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T00:22:18+00:00; verdict/rank observation finished 2026-12-11T00:22:54+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `b1424c7b65da9733753a652aa11ac7e0f5d862fe67cc324f8f4b699f16847645`.
- Test cases reported: 42/42.
- Judge runtime: 0.07 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.26 s, #2 0.26 s.
- After: #1 0.07 s, #2 0.26 s.
- Speedup vs post-submission #2: 3.71×.

## Local validation notes, recorded before judging

2026-12-10 UTC. Official samples and 1,000 independent brute tunnel/SCC checks passed. Implicit KD queries implement Kosaraju and source/sink checks. Seven n=5000, m=10000 maximum stress families, seven runs per family, AMD EPYC 9V45 / GCC 14.2 -O2 C++17: worst family median .0193 s CPU, .0242 s max wall. Public #1 .26 s. Cross-hardware local comparison is a screen, not a judge result.
