# dividingkingdom: local and Kattis statistics

[Problem](https://open.kattis.com/problems/dividingkingdom) · [Public statistics](https://open.kattis.com/problems/dividingkingdom/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](dividingkingdom.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T22:42:51+00:00; verdict/rank observation finished 2026-12-10T22:43:17+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `d35889d2164aee0acf9aabddc7d2014038358339a3344ceff839dfb74231bddd`.
- Test cases reported: 18/18.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.34 s, #2 0.34 s.
- After: #1 0.04 s, #2 0.34 s.
- Speedup vs post-submission #2: 8.5×.

## Local validation notes, recorded before judging

# Dividing Kingdom: offline candidate for the 6× gate
Official [statement](https://open.kattis.com/problems/dividingkingdom) and [all-language runtimes](https://open.kattis.com/problems/dividingkingdom/statistics) read by public GET on 2026-12-10 UTC. #1 Dat Vu 0.34 s (2020-11-15), tied at displayed 0.34 s by Jeremy Lim. To beat current #1 by 6× needs a displayed 0.05 s or less; 8× screening threshold 42.5 ms, 12× stretch 28.3 ms. No submission.

A parent-ID reverse pass computes heights and diameters and remembers one global diameter path D. For any cut outside D, the side containing D keeps the original diameter; the other side is contained in the entire off-path branch and cannot have a larger diameter than that branch. Thus only the first edge of each such branch can be optimal among its outside cuts. Aggregate the heights and diameters of off-path branches at their attachment vertices; compute the possible ancestor-side branch in increasing-ID order on the original ancestor chain of the diameter LCA. For cuts on D, sweep both directions and record each prefix and suffix diameter, combining the incoming height and the attached-branch summary. O(n) per tree and O(n) space, no adjacency lists or logarithmic structures.

The official sample passed, including three test cases in one input. Independent Python oracle physically deletes every edge and computes all-pairs weighted-tree distances in both components: 3000 seeded small trees, randomized weights incl. 10^9, labeled arbitrary-parent, path, star, and near-parent shapes. Reproduce `python3 dk_verify.py ./dividingkingdom`; add `generate` for stress inputs before invoking bench.py.

All 6 stress families use sum n=1,000,000 (maximum), and 5 include three maximum-size n=300,000 cases. AMD EPYC 9V45, GCC 14.2.0, `g++ -O3 -std=c++17` without -march=native, line input files, output to /dev/null, 7 runs each. Median wall/median CPU in ms: path 22.4/22.3, binary-balanced 18.9/18.8, uniform recursive 23.3/23.2, nearby random labels 20.1/19.9, star 15.2/15.1, and 500,000 tiny test cases 13.4/13.2. Worst wall across all 42 runs 46.3 ms (star scheduling outlier); other max walls ≤30.6 ms. These are local results and not matched scores on the judge.
