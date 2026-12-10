# findingpolly: local and Kattis statistics

[Problem](https://open.kattis.com/problems/findingpolly) · [Public statistics](https://open.kattis.com/problems/findingpolly/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T23:13:00+00:00; verdict/rank observation finished 2026-12-10T23:13:16+00:00.
- Verdict: Compile Error. Speed target: 6×.
- Source SHA-256: `4065c060632f58c8b7418d54e7c92b4da9963abcc3033a6c930c7e62503c392d`.
- Before: #1 0.48 s, #2 0.50 s.

## Local validation notes, recorded before judging

# Finding Polly (2026-12-10 UTC)
[Official problem](https://open.kattis.com/problems/findingpolly), [all-language statistics](https://open.kattis.com/problems/findingpolly/statistics), anonymous public GET at approximately 23:02 UTC: #1 0.48 s C++ (2022-01-16 00:28:09), #2 0.50 s. A displayed 6x win would be at most 0.08 s, with local worst-family median screen <=0.060 s.
Original exact DFS fixes line zero and its two adjacent lines, enumerating one direction for each cycle. Integers rank each pair intersection on its support line, preserving concurrence and excluding parallel/empty segments. Bitmasks encode covered crossing points, and tables of legal next lines both detect nonadjacent boundary intersections and prune infeasible closing segments. Every valid polygon has one such cyclic line ordering up to reversal. No floating-point geometry.
All three official samples matched. 280 independent brute-force cyclic order cases using Python Fraction intersection coordinates, explicit distinct vertices and direct intersection checks. Twenty valid n=12 stress families (wide random, dense concurrency, parallel grid and ordered near-crossing arrangements), seven repeats, GCC 14.2.0 -O2 C++17 on AMD EPYC 9V45: worst median CPU 0.0293 s; worst individual wall 0.0540 s, including shared-host outliers; max RSS 6320 KB. Synthetic times are not judge speedups; no submission/auth/publish performed.
