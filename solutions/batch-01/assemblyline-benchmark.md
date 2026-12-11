# assemblyline: local and Kattis statistics

[Problem](https://open.kattis.com/problems/assemblyline) · [Public statistics](https://open.kattis.com/problems/assemblyline/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](assemblyline.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T18:39:07+00:00; verdict/rank observation finished 2026-12-10T18:39:44+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `3ebc35969fb8a0d0d3cb1f5b0662ebede2e3c7a5d4be12f137ee827098a03e55`.
- Test cases reported: 57/57.
- Judge runtime: 0.13 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.64 s, #2 0.79 s.
- After: #1 0.13 s, #2 0.64 s.
- Speedup vs post-submission #2: 4.92×.

## Local validation notes, recorded before judging

# Assembly Line
Statement and public runtime table: https://open.kattis.com/problems/assemblyline/statistics (GET, 2026-12-10 UTC). Overall top two shown: 0.64 s and 0.79 s, both C++; nominal 3× runner-up threshold 0.263 s.

Original interval DP: each result type owns its list of ordered assembly rules. For one interval and rule, reduce the minimum sum of the two shorter interval costs over all allowed split positions, then add the fixed rule cost. The DP stores both endpoint transposes so split positions are contiguous; optional runtime-dispatched AVX2 does eight splits per vector. Padding stays infinite since one side of every out-of-interval split is invalid. All valid costs are below 200 million; INF and additions are safe in signed 32-bit. A scalar fallback is available. Input order resolves output ties. O(k² n³) time, O(k n²) space.

Local on 2026-12-10 18:32 UTC: Debian g++ 14.2.0, `-std=c++17 -O3 -Wall -Wextra`, AMD EPYC 9V45, AVX2 path. All statement samples matched; 2,400 short random strings (240 grammars), compared with exhaustive binary parenthesization. Maximal random length 200, 26 symbols and rule costs in [0,10^6]: seven subprocess runs on identical input, stdout /dev/null, median wall 0.0541 s, median CPU 0.0535 s. No Kattis submission. Local maximum-size synthetic input is not the judge corpus, and local hardware/compiler/visibility/rounding may differ; 3× is a candidate target, not a measured leaderboard improvement.
The forced scalar fallback also matched the statement sample and took 0.2016 s median wall / 0.2014 s median CPU on the same seven-run stress.
UBSan also passed all visible samples and the listed synthetic stresses at -O2.
