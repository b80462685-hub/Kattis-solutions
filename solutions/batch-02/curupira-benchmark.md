# curupira: local and Kattis statistics

[Problem](https://open.kattis.com/problems/curupira) · [Public statistics](https://open.kattis.com/problems/curupira/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](curupira.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T21:42:46+00:00; verdict/rank observation finished 2026-12-10T21:43:07+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `ca11d3a8bb78a2658ae702fcea5a5c2ec454fbe7c9a7b700ad0fe07b2b234d99`.
- Test cases reported: 9/9.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.27 s, #2 0.28 s.
- After: #1 0.02 s, #2 0.27 s.
- Speedup vs post-submission #2: 13.5×.

## Local validation notes, recorded before judging

# Curupira (2026-12-10 UTC)
[Official problem](https://open.kattis.com/problems/curupira), [public all-language statistics](https://open.kattis.com/problems/curupira/statistics), fetched with unsigned GET about 21:16 UTC: #1 0.27 s (C++, 2026-02-04 16:47:20), #2 0.28 s. A 6x win needs at most 0.04 s displayed; requested local headroom screen .03375 s.

Original arithmetic solution: reduce n by gcd(n,digit); the trailing-zero count must be at least the maximum remaining 2- and 5-adic valuations, and cannot help the coprime-to-ten part m. The repunit digit length is the order of 10 modulo 9m. Precompute this using prime powers: m's 3-part contributes itself by LTE, other prime powers use exact totient-factor minimization, and coprime parts combine by lcm. Queries then use one lookup and cheap factors.

All three sample pairs exact, and 1,708 independently checked cases using direct repdigit remainder iteration and comparing candidate numbers by length/leading-digit count. Three 100,000-pair families (all n, broad random digits and repeated near-limit prime), seven runs/family, AMD EPYC 9V45, GCC 14.2 -O2/C++17: worst family process-CPU median 0.0084 s, worst individual CPU 0.0108 s and wall 0.0111 s, max RSS 6328 KB. Local evidence, not a judge speedup; no submission/auth/publish performed.
