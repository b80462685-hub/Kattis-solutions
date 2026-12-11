# mallescape: local and Kattis statistics

[Problem](https://open.kattis.com/problems/mallescape) · [Public statistics](https://open.kattis.com/problems/mallescape/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](mallescape.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T19:31:20+00:00; verdict/rank observation finished 2026-12-10T19:31:47+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `d5f4a17875fc1f3014e634f12e371ab61a9e98e116a2b0e6fdb3ff15e9a750ad`.
- Test cases reported: 31/31.
- Judge runtime: 0.07 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.26 s, #2 0.27 s.
- After: #1 0.07 s, #2 0.26 s.
- Speedup vs post-submission #2: 3.71×.

## Local validation notes, recorded before judging

# mallescape: local validation

[Official statement](https://open.kattis.com/problems/mallescape) · [Public statistics](https://open.kattis.com/problems/mallescape/statistics)

**Public displayed C++ runtime, first / runner-up:** 0.26 s / 0.27 s, recorded from anonymous public GET on 2026-12-10 UTC. No Kattis submission was made. These are Kattis judge times, not measurements on our generated inputs.

## Algorithm
BFS from the exit determines each vertex’s depth. The zombie moves along depth+1 edges or stops permanently. A single forward pass in BFS order computes p(v), the probability it ever visits v, distributing p(v) equally among v’s outward neighbors. The player's early BFS expands only arrivals with time strictly less than depth; no capture can yet occur. From such a state, the player may wait to meet at the current vertex, or step into a neighbor whose depth is at most the arrival time. In the latter case the depth is exactly the arrival time or one less (neighbor depths differ by at most one), so capture at that meeting has probability p(v). Any successful route must have a first such meeting; reaching the exit before any is impossible. The earliest visit to an early vertex is enough: it can simulate any later early visit by waiting there while still early. A route can wait at an early vertex until the first time its depth is reached. After the meeting, the player can always descend strictly toward the exit with no additional risk: each next vertex has depth below the current zombie time, and cannot be a zombie sink because it has an outward edge to the previous vertex. Therefore minimize p(v) over the meeting vertices.

O(N+E) time and space, CSR adjacency and two array-backed BFS walks. Skipping distribution of a probability below 10^-230 loses total mass at most N·10^-230<5.1·10^-225, far below the required absolute tolerance. Straight double accumulation meets the relative tolerance for non-negligible probabilities.

## Validation
Both official samples; 1,300 seeded random n≤9 input graphs checked by an independent exact-rational survivor-mask search over all zombie trajectories and all possible player actions. Seven analytic precision cases with side-branching spines included p=2^-650. Stress at N=500,000: a path (0), star (1), and random tree plus one extra edge, attaining E=500,000 (2). All stress inputs completed under UBSan.

## Local timing
2026-12-10 UTC, AMD EPYC 9V45, GCC 14.2.0 (Debian 14.2.0-19), `g++ -std=c++17 -O3 -Wall -Wextra mallescape.cpp`. Nine independent invocations per input, cached regular-file input and stdout to `/dev/null`; steady-clock wall time includes fork/exec and loader; CPU uses child user+system time. Times are min/median/max. RSS is the max observed child RSS, which includes interpreter pre-exec effects. Representative synthetic cases are not guaranteed hardest.

```
mallescape.0.in 6777795 B | wall 15.86/17.06/67.62 ms | CPU 15.40/16.59/67.04 ms | RSS 22144 KiB
mallescape.1.in 4388905 B | wall 11.04/12.60/15.04 ms | CPU 10.78/12.14/14.32 ms | RSS 22144 KiB
mallescape.2.in 6570487 B | wall 29.42/32.10/42.99 ms | CPU 29.05/31.60/42.48 ms | RSS 22144 KiB
```

Local timing is promising relative to the displayed runner-up, but hardware, judge build flags, hidden tests, and timing methodology differ. No judge speedup or placement is verified.
