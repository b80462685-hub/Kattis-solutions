# fastforward: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fastforward) · [Public statistics](https://open.kattis.com/problems/fastforward/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fastforward.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T22:22:35+00:00; verdict/rank observation finished 2026-12-10T22:23:01+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f7c01fb55fa69667c215faedd18f4ef94e28a486e96e32a90d204cf8ec2eae44`.
- Test cases reported: 15/15.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 4.
- Before: #1 0.37 s, #2 0.91 s.
- After: #1 0.05 s, #2 0.37 s.
- Speedup vs post-submission #2: 7.4×.

## Local validation notes, recorded before judging

# Fast Forward

Official [statement](https://open.kattis.com/problems/fastforward) and [overall statistics](https://open.kattis.com/problems/fastforward/statistics) read December 10, 2026 UTC: current displayed overall #1 Jeremy Lim, C++, 0.37 s; #2 Frigg Einarsdóttir, C++, 0.91 s. Prior #1/8 = 0.04625 s, #1/12 = 0.03083 s, and actual sixfold target 0.0617 s.

Two pointers compute each boundary's first eligible next advertisement, a nondecreasing forward map on the doubled playlist. Ads at the final boundary are excluded. Process final boundaries in increasing order: every newly eligible node becomes the parent/root of all currently rooted components whose next ad is that node (the monotone map lets those edges be processed by one pointer). With path-compressed representatives, the highest eligible ancestor gives the count as a difference of depths in the static forward forest. Constant-step and no-ad inputs have direct formulas.

Both official samples pass. 1,600 independent direct playlist simulations matched. Seven maximal n=10^6 stress families (three random duration/horizon scales, alternating durations, uniform and near-uniform playlists, and no-ad) × five runs. Worst representative family median 0.0237 s child user+system CPU (full range 0.0037–0.0279 s) including startup/I/O. That is 15.6× local headroom against the displayed prior #1, not a judge result. AMD EPYC 9V45, GCC 14.2.0, -std=c++20 -O3, no architecture flag; packed decimal output uses little-endian x86 layout.
