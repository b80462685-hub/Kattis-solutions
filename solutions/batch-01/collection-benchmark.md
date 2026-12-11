# collection: local and Kattis statistics

[Problem](https://open.kattis.com/problems/collection) · [Public statistics](https://open.kattis.com/problems/collection/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](collection.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T19:45:24+00:00; verdict/rank observation finished 2026-12-10T19:45:50+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `08b532db087de509c75d0a7832ea5e9cb0f171976f40ebda1ef3cb4502748e74`.
- Test cases reported: 14/14.
- Judge runtime: 0.18 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.74 s, #2 0.76 s.
- After: #1 0.18 s, #2 0.74 s.
- Speedup vs post-submission #2: 4.11×.

## Local validation notes, recorded before judging

# Collection

Original C++20. Kattis public [statement](https://open.kattis.com/problems/collection) and [statistics](https://open.kattis.com/problems/collection/statistics), retrieved by unauthenticated GET on 2026-12-10; public #1 **0.74 s**, #2 **0.76 s** (both C++).

Each live playlist is a Patricia trie on the indices of its nonempty 64-record chunks; a leaf is a bitmask. Kth and split descend by subtree count; split by rank needs at most one new chunk. Merge combines masks for equal chunks, aligns common prefixes destructively, and joins disjoint prefixes without traversing their interiors. A free list recycles nodes, and at most 2n−1 physical nodes are live because records never belong to two playlists. In the conceptual uncompressed tries, every overlapping merge step collapses a node, while a split creates O(log n) conceptual nodes; hence total O((n+q) log n) time and O(n) physical space. Detection of BMI2 selects a fast implementation of kth set bit on supported x86 hosts, with a portable popcount fallback for non-BMI2 x86.

Verified 2026-12-10 18:34 UTC (environment clock): all 3 official samples and 120 seeded random valid command sequences (500–3,499 operations each) checked against sorted Python lists. Local g++ 14.2.0 `-std=c++20 -O3` on AMD EPYC 9V45. Seven runs on n=100,000, q=1,000,000 stress (9,217,538 bytes; merges 32 interleaved components then repeatedly splits, queries and rejoins): **0.102 s** median process CPU (0.096–0.129). Includes startup, reading, and formatting output to /dev/null, excludes input generation. This makes 3× plausible even versus the current #1 locally; unseen Kattis inputs/hardware may differ, so no confirmed leaderboard speed or judge verdict. No submission.
