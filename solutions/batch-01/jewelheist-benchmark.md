# jewelheist: local and Kattis statistics

[Problem](https://open.kattis.com/problems/jewelheist) · [Public statistics](https://open.kattis.com/problems/jewelheist/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](jewelheist.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T19:15:26+00:00; verdict/rank observation finished 2026-12-10T19:15:43+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `1e93e08a47861ef64cc63426c22d499d061e79cdf0e6578edcc43cd66b349f2a`.
- Test cases reported: 6/6.
- Judge runtime: 0.15 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.72 s, #2 0.75 s.
- After: #1 0.15 s, #2 0.72 s.
- Speedup vs post-submission #2: 4.8×.

## Local validation notes, recorded before judging

# Jewel Heist

Original C++20. Kattis public [statement](https://open.kattis.com/problems/jewelheist) and [statistics](https://open.kattis.com/problems/jewelheist/statistics), retrieved by unauthenticated GET on 2026-12-10; public #1 **0.72 s**, #2 **0.75 s** (both C++).

For each omitted color, only the lowest point of that color at a given x matters. When descending through y, start with all those x positions forbidden for that color and remove the position when its lowest point is no longer below the sweep. Removing a position creates exactly one enlarged allowable horizontal gap in its color's doubly linked list. The gap can first be used just below that y; afterward the number of points it contains can only decline as we continue descending. Check those new gaps and the initial gaps above all points. A Fenwick tree counts points strictly below the current y, with an entire equal-y block removed before any gap is checked. A three-pass coordinate radix sort and buffered I/O supplement the O(n log n) time, O(n+k) space algorithm.

Verified 2026-12-10 18:34 UTC (environment clock): official sample and 2,400 seeded random small cases checked against exhaustive inclusive x-interval × y-threshold enumeration, emphasizing equal coordinates and repeated colors. Local g++ 14.2.0 `-std=c++20 -O3` on AMD EPYC 9V45. Seven runs per synthetic file (each 5 × 200,000 points, maximal aggregate n): random coordinates **0.091 s** median process CPU (range 0.084–0.186); many colors **0.074 s** (0.068–0.089); dense x/y ties **0.036 s** (0.031–0.039). Timings include process startup, parsing and output directed to /dev/null, not input generation. The local medians make 3× plausible even versus the current #1, but are not Kattis judge measurements and cannot establish a leaderboard result. No submission.
