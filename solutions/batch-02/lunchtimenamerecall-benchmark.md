# lunchtimenamerecall: local and Kattis statistics

[Problem](https://open.kattis.com/problems/lunchtimenamerecall) · [Public statistics](https://open.kattis.com/problems/lunchtimenamerecall/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](lunchtimenamerecall.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T00:52:33+00:00; verdict/rank observation finished 2026-12-11T00:53:19+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `b0af955e7f8f3ef019428a04f049fa3c742382d7e080d2cdca15e3f345c3d4ba`.
- Test cases reported: 83/83.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.27 s, #2 0.27 s.
- After: #1 0.05 s, #2 0.27 s.
- Speedup vs post-submission #2: 5.4×.

## Local validation notes, recorded before judging

# Lunchtime Name Recall: local 6× screen (2026-12-10 UTC)
Official statement https://open.kattis.com/problems/lunchtimenamerecall; public all-language leaderboard https://open.kattis.com/problems/lunchtimenamerecall/statistics (~23:03 UTC): #1 0.27 s, #2 0.27 s. Local 8× cutoff 0.03375 s.

Original exact C++17. Each colleague's burger/salad bit string determines their final equivalence class. Thus days can be reordered and individually complemented without changing achievable class sizes. Keep reachable partitions of the indistinguishable class sizes in a packed mixed-radix signature. For a day, enumerate each split size only once, in sorted order among equal old classes. A short bitset tracks possible burger counts because either half of each split may be the burger half. Already-identified colleagues can absorb any residual count up to their number. Every state is attainable by actual choices; conversely every day's allocation induces one of the enumerated split multisets. Equal signatures merge identical continuation problems.

Two public samples exact; independent explicit labelled recipient-subset oracle on 240 randomized inputs. At n=30,m=10, tested 169 day-count families including equal counts throughout, varied constraints, and random mixtures. Five timings each: worst family median 0.02114 s (12.8× local headroom), worst individual 0.03594 s wall. AMD EPYC 9V45, GCC 14.2.0 -O3 -std=c++17, startup and I/O included; the local/public comparison screens only, and an unusually hard partition profile may differ.
