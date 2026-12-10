# hackenbushredblue: local and Kattis statistics

[Problem](https://open.kattis.com/problems/hackenbushredblue) · [Public statistics](https://open.kattis.com/problems/hackenbushredblue/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T23:22:56+00:00; verdict/rank observation finished 2026-12-10T23:23:30+00:00.
- Verdict: Run Time Error. Speed target: 6×.
- Source SHA-256: `a33f7eb5aefb0241f0d83d4054cb50c19ba277986aa8fe80c3ef84993720eab6`.
- Test cases reported: 15/26.
- Before: #1 0.54 s, #2 1.82 s.

## Local validation notes, recorded before judging

2026-12-10 UTC. Root replayed both official samples with GCC 14.2 -O2 and verified GNU C++23 static flags. Independent worker JavaScript port had 550 seeded random multigraphs checked by literal closure and denominator search, then root compiled the original C++ recurrence. Closure is incrementally computed from subset without least edge; transient disconnected subsets canonicalize to reachable edges. Simplest dyadic in open interval found by largest alignment via highest differing bit, after choosing an integer if available. Ten legal 20-edge stress inputs (star, path, chorded handle, parallel ground-to-node and random; mixed/all-blue), nine invocations per family. Worst end-to-end wall median 0.010652s, worst 0.037999s, AMD EPYC 9V45 with GNU C++23 static. Public prior leader .54s. Local screen is not judged evidence.
