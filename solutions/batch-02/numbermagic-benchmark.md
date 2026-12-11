# numbermagic: local and Kattis statistics

[Problem](https://open.kattis.com/problems/numbermagic) · [Public statistics](https://open.kattis.com/problems/numbermagic/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](numbermagic.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T22:03:07+00:00; verdict/rank observation finished 2026-12-10T22:03:34+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `48ab43f44a1fda2e777d882e19de773544c3e62e676dee390cb9db8848537442`.
- Test cases reported: 24/24.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.28 s, #2 0.36 s.
- After: #1 0.02 s, #2 0.28 s.
- Speedup vs post-submission #2: 14×.

## Local validation notes, recorded before judging

# Number Magic: local 6× screening (2026-12-10 UTC)
Official statement https://open.kattis.com/problems/numbermagic and public all-language leaderboard https://open.kattis.com/problems/numbermagic/statistics (~21:16 UTC): displayed incumbent #1 0.28 s, #2 0.36 s. 8× screening cutoff 0.035 s.

Original exact C++17 meet-in-the-middle. One deduplicated forward BFS computes all source-reachable states in an adaptive 22–25 moves. For each target, test direct membership; otherwise invert exactly the remaining 7–10 moves. Inverse of halving sends an integer interval [a,b] to [2a,2b+1]. Addition of the digit-dependent repunit is strictly increasing with gaps, so an interval's preimage is still an interval (or empty); endpoint formulas account for both sides of the digit boundaries. Thus reverse does not branch per parity. Reachable min/max bounds for each depth shrink reverse intervals. The forward range lookup buckets by the leading binary bits and sorts only inside each bucket. A valid path longer than the forward horizon still has a cut exactly the reverse horizon before the target, with the remaining prefix short enough. Every reported intersection gives a valid concatenated path.

All three official samples exact. Independent Python BFS to the full 32 moves used for 72 source values and 64,800 targets including near-misses and decimal boundaries. Maximum workloads: 24 Q=1,000 families, with sources and targets up to 10^16, uniform targets, low-relative targets and ±50 around generated trajectories. The worst family median was 0.0173 s wall, while the largest individual wall result was 0.0339 s (five runs per family). 16.2× screen headroom by worst median; the outlier still fit 0.035 s. AMD EPYC 9V45, GCC 14.2.0 -O3 -std=c++17 and full filesystem input/output. State counts depend on the source, so no universal judge speed result is implied.
