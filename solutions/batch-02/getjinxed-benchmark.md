# getjinxed: local and Kattis statistics

[Problem](https://open.kattis.com/problems/getjinxed) · [Public statistics](https://open.kattis.com/problems/getjinxed/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](getjinxed.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T00:33:08+00:00; verdict/rank observation finished 2026-12-11T00:33:56+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `31790a008e449b73bbb0a9cec34f81c36146dc01bd72d90f745a0d3012ac1cab`.
- Test cases reported: 77/77.
- Judge runtime: 0.16 s.
- Runtime rank: 1.
- Shortest-code rank: 7.
- Before: #1 0.28 s, #2 0.32 s.
- After: #1 0.16 s, #2 0.28 s.
- Speedup vs post-submission #2: 1.75×.

## Local validation notes, recorded before judging

# Get Jinxed!: local 6× screen (2026-12-10 UTC)
Official statement https://open.kattis.com/problems/getjinxed; public all-language leaderboard https://open.kattis.com/problems/getjinxed/statistics (~23:03 UTC): displayed #1 0.28 s, #2 0.32 s. 8× local cutoff 0.035 s.

Original C++17. Turn each entity into four directional ports. Spatial edges join consecutive aligned entities, and a mirror's two disjoint reflection edges connect the relevant ports. All components are undirected paths or cycles. A firing port is an endpoint, so the other endpoint is the uniquely determined result. Short components can be traversed directly; the first long query promotes the component to an implicit order treap in linear time. Subsequently a local deletion splits the ordered path, and a local connection joins endpoints (marking a cycle if they already belong to one path); promotion is also done when an untracked path attaches to a tracked one. Radix bulk loading finds initial spatial order; ordinary lines use coordinate treaps and initially dense lines use a hierarchical occupancy bitmap. Queries are decoded online using only prior actual answers.

Both official encrypted samples exact. Independent ray-by-ray geometry oracle with explicit point search validated 700 randomized encrypted move/update/query sequences plus 3 promoted-path tests with mirrors rewired or source moved. Nine maximum N=M=Q=50,000 families include random/dispersed placement, concentrated lines, full-length reflection path, repeated cuts and re-joins of an already promoted long path, and same-line dense churn. All large outputs matched before/after the optimized dense-line implementation. Five executions per family; worst median 0.0208 s, worst individual 0.0224 s wall (13.5× local headroom by worst median). AMD EPYC 9V45, GCC 14.2.0 -O3 -std=c++17 including startup and filesystem I/O. Layout distributions and judge hardware can differ; not a measured leaderboard result.
