# shadowline: local and Kattis statistics

[Problem](https://open.kattis.com/problems/shadowline) · [Public statistics](https://open.kattis.com/problems/shadowline/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](shadowline.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T20:32:48+00:00; verdict/rank observation finished 2026-12-10T20:33:18+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `8ade12690cf9a598f2083a4a3004bc14d8c6edfe0a553736b737a6d9dc8d7e7a`.
- Test cases reported: 13/13.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 10.
- Before: #1 0.54 s, #2 0.62 s.
- After: #1 0.05 s, #2 0.54 s.
- Speedup vs post-submission #2: 10.8×.

## Local validation notes, recorded before judging

# Shadow Line

Official statement and public all-language runtime table, retrieved 2026-12-10 UTC using GET: https://open.kattis.com/problems/shadowline and https://open.kattis.com/problems/shadowline/statistics. #1: Jeremy Lim, C++, **0.54 s**; #2: **0.62 s**. No submissions or Kattis benchmarking.

## Algorithm

At source (-t,0), t≥0, shadow endpoints have coordinates (w+t)y/(x+t); the common positive factor can be omitted. For a fixed lower endpoint i and any segment j, the set of t for which j covers lower endpoint i is an interval: multiply the two bounding inequalities by positive denominators, obtaining linear inequalities in t. The times when i has the globally smallest lower endpoint are also an interval, the intersection of one linear inequality per other lower endpoint. Excluding finitely many coincident events, the shadow is connected if and only if every lower endpoint is either covered by another interval or is the globally smallest lower endpoint. The implementation intersects the permitted-time unions for each lower endpoint, trimming covered prefixes and suffixes before sorting the remaining intervals and erasing gaps from an ordered map. The original y intervals determine the eventual connectivity (all endpoint slopes become ordered by original y), so an unbounded interval is detected early. Time O(n² log n), space O(n²) worst-case for retained gaps (typically far smaller). Comparisons and length numerators use exact 64-bit rational cross-products; long double is used only for the final sum and division. No tie ordering is needed because isolated event times have zero length.

## Local validation

G++ 14.2.0, `-std=c++20 -O3`, AMD EPYC 9V45, 2026-12-10 UTC. Official sample => 16.000000000000. Independent Python Fraction oracle enumerates every nonnegative pair-crossing time, evaluates shadows at each rational midpoint, and merges sorted projected intervals. 3,898 valid generated tests passed, including 2,290 with finite answer and 202 with positive finite answer. On 17 distinct maximum-n (3,000) generated inputs, 11 subprocess runs per input: 1.13–23.04 ms per-family median, worst single 39.83 ms (wall, including startup; stdout captured). Positive stress included moving/asymptotically separating bands and many narrow intervals. The host/protocol differ from Kattis; the local time provides implementation headroom below 0.18 s, not a measured or guaranteed 3× judge result. The public 0.54 s incumbent code and runtime composition are unknown.
