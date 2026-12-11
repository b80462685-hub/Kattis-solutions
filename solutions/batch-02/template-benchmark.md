# template: local and Kattis statistics

[Problem](https://open.kattis.com/problems/template) · [Public statistics](https://open.kattis.com/problems/template/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](template.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T23:02:16+00:00; verdict/rank observation finished 2026-12-10T23:03:25+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `5c82f1b5f379a06121bf099f6676ba309dde649edab2f83a30a451c90cb885bb`.
- Test cases reported: 131/131.
- Judge runtime: 0.24 s.
- Runtime rank: 1.
- Shortest-code rank: 3.
- Before: #1 0.34 s, #2 0.36 s.
- After: #1 0.24 s, #2 0.34 s.
- Speedup vs post-submission #2: 1.42×.

## Local validation notes, recorded before judging

# Template: offline candidate for the 6× gate
Official [statement](https://open.kattis.com/problems/template) and [all-language runtimes](https://open.kattis.com/problems/template/statistics) read by public GET on 2026-12-10 UTC. #1 Hichem Jedlaoui 0.34 s (2026-08-03), #2 Jeremy Lim 0.36 s. To beat current #1 by 6× needs displayed 0.05 s or less; 8× screening threshold 42.5 ms, 12× stretch 28.3 ms. No submission.

Because the position 0 must be painted by a placement, the word on a length-L template is the length-L prefix (up to reversal). An exact Z-function on the string, delimiter, and reversed string gives the longest forward match at each start and longest reverse match at each end. Sweep L downward and activate these anchors in two hierarchical predecessor bitsets. From current covered prefix r, greedily choose the rightmost reach among forward starts ≤r and reverse ends ≤r+L. Two successful greedy iterations must advance more than L, since otherwise the second placement was already available to the first; total scanning is O(n log n). The last placement must be an eligible suffix. Eligible suffixes are immediate wins for lengths ≥n/2, or lengths at least the global period (forward placements at period multiples cover up near the suffix). A sufficiently long periodic prefix similarly advances the start of greedy search. A prefix must contain every input letter and a run of each letter at least half as long as the longest target run: if the word contains at least two letters, no copy fits entirely inside a homogeneous target run, so its coverage comes from the two boundary sides. These shortcuts are exact. O(n) space.

Official sample passed. Independent literal-interval-union oracle checked all 1022 binary words of lengths 1–9, plus 600 seeded periodic, random and palindrome examples up to length 110. Reproduce `python3 tp_verify.py ./template`; add `generate` for stress inputs before invoking bench.py.

All 8 stress families use n=1,000,000. AMD EPYC 9V45, GCC 14.2.0, `g++ -O3 -std=c++17` without -march=native, file input, output to /dev/null, 7 runs each. Median wall/median CPU in ms: alternating 12.8/12.2, uniform (1M answers) 10.3/10.2, central defect with long periodic prefix 24.6/24.3, near-alternating with central 4-letter run 12.7/12.6, random palindrome 25.6/25.5, long same-letter runs 15.5/15.3, random 21.7/21.4, 2-letter island 11.1/11.0. Worst wall 57.4 ms (one scheduling outlier); the worst median passes both bounds. No judge timings.
