# longexposure: local and Kattis statistics

[Problem](https://open.kattis.com/problems/longexposure) · [Public statistics](https://open.kattis.com/problems/longexposure/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](longexposure.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T21:32:24+00:00; verdict/rank observation finished 2026-12-10T21:33:03+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `7f7d6692856b0a87d5a39c6dc27d5ca9b04b93c3ec3358cd0af6d5ac1046e7ae`.
- Test cases reported: 56/56.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 1.
- Before: #1 0.37 s, #2 0.49 s.
- After: #1 0.01 s, #2 0.37 s.
- Speedup vs post-submission #2: 37×.

## Local validation notes, recorded before judging

# Long Exposure

Official [statement](https://open.kattis.com/problems/longexposure) and [overall statistics](https://open.kattis.com/problems/longexposure/statistics) read December 10, 2026 UTC: current displayed overall #1 Hidden user, Python 3, 0.37 s; #2 Kasper Johansson, C++, 0.49 s. Prior #1/8 = 0.04625 s; actual sixfold target 0.0617 s.

Use exact integer intervals in squared radius. The radial projection of all rectangles gives the nonwhite area. Except at finitely many tangent or corner radii, a nonwhite circle is grey exactly when it intersects the boundary of the painted union. In two coordinate sweeps, a segment lies on that boundary exactly when coverage toggles across its supporting event line; the entire batch of simultaneous adds/removes is applied before comparing sides. Restrict potential black radii to those painted on all four axis rays; then subtract the radial boundary set. Squared radii fit in signed 64-bit, and the final two interval measures are multiplied by pi in long double.

Both official samples pass. 1,100 independent unit-cell radial partition oracles matched. Five max-size n=1000 stress families (crossing stripe meshes, dense coordinate compression, far sparse rectangles, ring/overlap, and large simultaneous coordinate batches), five runs each: 0.0010–0.0126 s child user+system CPU including startup/I/O. Worst family median 0.0122 s, 30× below the displayed incumbent; this is local headroom, not a judge result. AMD EPYC 9V45, GCC 14.2.0, -std=c++20 -O3, no architecture flag.
