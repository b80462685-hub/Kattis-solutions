# myrtunnlarna: local and Kattis statistics

[Problem](https://open.kattis.com/problems/myrtunnlarna) · [Public statistics](https://open.kattis.com/problems/myrtunnlarna/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](myrtunnlarna.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T20:15:24+00:00; verdict/rank observation finished 2026-12-10T20:16:17+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `eab4738b85e7b511332f33c314df86d4e85f2fe8003dce435e2ec8fe12fbf353`.
- Test cases reported: 177/177.
- Judge runtime: 0.07 s.
- Runtime rank: 1.
- Shortest-code rank: 3.
- Before: #1 0.24 s, #2 0.29 s.
- After: #1 0.07 s, #2 0.24 s.
- Speedup vs post-submission #2: 3.43×.

## Local validation notes, recorded before judging

# myrtunnlarna: local validation

[Official statement](https://open.kattis.com/problems/myrtunnlarna) · [Public statistics](https://open.kattis.com/problems/myrtunnlarna/statistics)

**Public displayed C++ runtime, first / runner-up:** 0.24 s / 0.29 s, recorded from anonymous public GET on 2026-12-10 UTC. No Kattis submission was made. These are Kattis judge times, not measurements on our generated inputs.

## Algorithm
An Euler-tour interval is a subtree. Store for each vertex the number of filled vertices on its root path, breaking minimum-count ties by greatest depth. A toggle adds ±1 to the path count across its entire subtree interval. At an open query vertex v, the minimum count throughout its subtree is v’s path count, and exactly those descendants at that count have an open path from v. Retrieve the deepest and subtract depth(v). Encode a pair as count·2^18 − depth; an iterative no-push segment tree maintains its minimum. Lazy terms above the query ends’ LCA alter only the count, so they can be ignored when extracting the depth.

O(N + Q log N) time and O(N) space, with fixed flat arrays; no recursion on the input tree.

## Validation
All 3 official samples; 700 seeded random trees (randomized labels and edge order) cross-checked against direct DFS after every toggle/query. Stress at N=Q=200,000: (0) a chain, (1) binary branching, (2) randomized parent tree. All stress inputs also completed under UBSan.

## Local timing
2026-12-10 UTC, AMD EPYC 9V45, GCC 14.2.0 (Debian 14.2.0-19), `g++ -std=c++17 -O3 -Wall -Wextra myrtunnlarna.cpp`. Nine independent invocations per input, cached regular-file input and stdout to `/dev/null`; steady-clock wall time includes fork/exec and loader; CPU uses child user+system time. Times are min/median/max. RSS is the max observed child RSS, which includes interpreter pre-exec effects. Representative synthetic cases are not guaranteed hardest.

```
myrtunnlarna.0.in 4266060 B | wall 28.35/30.68/33.87 ms | CPU 28.12/30.40/33.62 ms | RSS 14592 KiB
myrtunnlarna.1.in 3977222 B | wall 19.49/20.84/26.12 ms | CPU 19.29/20.63/25.91 ms | RSS 13568 KiB
myrtunnlarna.2.in 4161479 B | wall 23.40/24.32/30.06 ms | CPU 23.18/24.04/29.85 ms | RSS 13824 KiB
```

Local timing is promising relative to the displayed runner-up, but hardware, judge build flags, hidden tests, and timing methodology differ. No judge speedup or placement is verified.
