# navigation: local and Kattis statistics

[Problem](https://open.kattis.com/problems/navigation) · [Public statistics](https://open.kattis.com/problems/navigation/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](navigation.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T18:45:41+00:00; verdict/rank observation finished 2026-12-10T18:46:06+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `7b0a52ffe2c7b9ec5fe584e7269d66da4d368ed2e6b1d4fb6cd36b2828b5ddbe`.
- Test cases reported: 34/34.
- Judge runtime: 0.19 s.
- Runtime rank: 1.
- Shortest-code rank: 9.
- Before: #1 0.66 s, #2 0.68 s.
- After: #1 0.19 s, #2 0.66 s.
- Speedup vs post-submission #2: 3.47×.

## Local validation notes, recorded before judging

# Natural Navigation
Original C++23 implementation, checked 2026-12-10 18:33 UTC. [Public statement](https://open.kattis.com/problems/navigation) · [Public statistics](https://open.kattis.com/problems/navigation/statistics): fastest 0.66 s, runner-up 0.68 s (both C++), read via public GET.

Treat a (vertex, colour) as an action with multiple adversarial successors. A reverse Dijkstra finalizes minimum guaranteed times. A colour is ready only when every successor's time has been finalized, at which point its cost is the maximum of successor time plus arc time. Strictly positive arc times mean each successor of an optimal action must have strictly smaller guaranteed time than the action cost. This proves induction in finalized order; a state never finalized has no finite-time strategy. Compress colour actions with integer radix sort and store reverse arc incidences contiguously. The monotone radix heap needs only nonnegative 64-bit keys.

Both samples passed (14 and impossible). 1,250 seeded random multigraphs with loops, repeated destinations and mixed colour sets agreed with independent horizon-limited minimax on up to 12 vertices. After at most n−1 moves, a finite optimal positional strategy already reaches the target because its finite value strictly decreases along every possible edge it prescribes.

Stress on AMD EPYC 9V45, GCC 14.2.0, `g++ -std=c++23 -O2`. Median of 7 fresh processes via monotonic clock with file stdin and /dev/null stdout, process startup included: 0.04418 s wall / 0.04396 s child CPU (500k-vertex maximum-weight randomized chain plus terminal loop); 0.03585 s wall / 0.03550 s CPU (500k-edge forward graph with chain and random shortcuts). These synthetic times are comfortably below 0.68/3; unknown judge workload/hardware and aggregation prevent claiming a validated judge speedup. Not submitted.
