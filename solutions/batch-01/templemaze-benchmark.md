# templemaze: local and Kattis statistics

[Problem](https://open.kattis.com/problems/templemaze) · [Public statistics](https://open.kattis.com/problems/templemaze/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](templemaze.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T20:43:05+00:00; verdict/rank observation finished 2026-12-10T20:43:36+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `35756ab780de28d5599bb19ce901dcb2d17c0b27d916990a34dc8262e936ce02`.
- Test cases reported: 26/26.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.58 s, #2 0.75 s.
- After: #1 0.03 s, #2 0.58 s.
- Speedup vs post-submission #2: 19.3×.

## Local validation notes, recorded before judging

# Temple Maze (2026-12-10 UTC)
Official [statement](https://open.kattis.com/problems/templemaze) and [all-language statistics](https://open.kattis.com/problems/templemaze/statistics), anonymously retrieved by public GET about 20:19 UTC: #1 0.58 s C++, 2020-05-02 21:40:58; #2 0.75 s C++. Thus displayed 3x target is at most 0.19 s. Incumbent code/data/machine unavailable.

Original solution combines a locked-vs-unlocked quick bound, monotone reachability rejection, and integer A* with the maximum of two exact relaxed distances: (i) reverse BFS tracking up to five strategically selected gate/lever types; (ii) a mandatory-rune route DP through candidate lever landmarks (up to 24), in an all-unlocked maze. For each of these distances h, a legal move gives h(old)<=1+h(new). The abstract reverse move is valid with the new key set, which only increased, so h(new)<=1+h(old). Both have grid-distance parity. Hence reduced costs (1+h(new)-h(old))/2 are in {0,1}, permitting two buckets rather than a priority queue. Same-position superset dominance additionally checks true distance g, not just f. No heuristic or mask-based cut changes the optimum.

Verification: official samples exact; 1,400 deterministic differential cases vs independent direct breadth-first search in original (row,col,keys) states, including repeated, absent, gated and irrelevant levers and impossibility. Twelve 200x200 families included high-reachability open, wall and random layouts, forced keys, a disconnected labyrinth and five ten-key gate-corridor cases; corridor outputs additionally checked by a separate exact geometric route DP (672,768,736,640,670). GCC 14.2.0 -O3 -std=c++17 on AMD EPYC 9V45; seven runs each; worst family median process CPU 0.0168 s; worst individual CPU 0.0335 s, worst individual wall 0.0340 s, max RSS 20868 KB. Evidence supports a wide margin but is not a judge speedup; adversarial non-mandatory alternatives can expand more states than these cases. No submit/auth/publish performed.
