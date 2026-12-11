# birdsandbread: local and Kattis statistics

[Problem](https://open.kattis.com/problems/birdsandbread) · [Public statistics](https://open.kattis.com/problems/birdsandbread/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](birdsandbread.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T18:32:55+00:00; verdict/rank observation finished 2026-12-10T18:33:22+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `1960d9a6fe5a287a1648c9a6ee63c79ad3ef60107514eb005394aa8ff33c9e7b`.
- Test cases reported: 36/36.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 9.
- Before: #1 0.26 s, #2 0.40 s.
- After: #1 0.05 s, #2 0.26 s.
- Speedup vs post-submission #2: 5.2×.

## Local validation notes, recorded before judging

# Birds and Bread local validation

Public [statement](https://open.kattis.com/problems/birdsandbread) and [statistics](https://open.kattis.com/problems/birdsandbread/statistics) fetched by GET on 2026-12-10 UTC. Displayed all-language #1/#2 were 0.26/0.40 s (both C++). One third of #2 is about 0.133 s.

Each pair has a constant radius difference and an increasing radius sum, so after the later throw it contributes either zero forever, one forever after its first contact, or two after its first contact (with only one at the instant of an exact external tangency). Squared integer comparisons classify the pair. A square root estimates the first candidate second, corrected with a squared check; a packed unsigned event encodes the onset and its tangency type. Sorted events merge with sorted queries. Radix sorting large inputs uses at most three passes, for O(n² + q) work with fixed-width coordinates and O(n² + q) memory.

2026-12-10 18:31 UTC: official sample, 2,000 independently checked small cases / 65,109 timed queries, and a 240-circle/3,000-query dense check against a separate pair-by-pair binary-search oracle passed. AMD EPYC 9V45, GCC 14.2.0, `-std=c++17 -O2`. Full n=2,000, q=100,000 stress, seven process invocations each: 0.0223 s median child CPU uniform/random; 0.0198 s tight collinear; 0.0128 s always internally tangent. Maximum observed child CPU 0.0515 s; maximum observed child RSS 17,664 KiB. Timings include process startup, buffered IO, and output to /dev/null. These are local synthetic results, not measured on Kattis hardware or hidden tests; no judge acceptance or speedup is claimed.

Additional regression: 8,000 extreme-coordinate, near-perfect-square queries passed against exact integer classification, including first contact that differs by one second from the rounded floating-point threshold.
