# changeofscenery: local and Kattis statistics

[Problem](https://open.kattis.com/problems/changeofscenery) · [Public statistics](https://open.kattis.com/problems/changeofscenery/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](changeofscenery.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T22:52:20+00:00; verdict/rank observation finished 2026-12-10T22:52:57+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f02acbafbb63ddc628dbe72e1742ec09581b3e645af314f9c6a1f2da58e881f5`.
- Test cases reported: 60/60.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.35 s, #2 0.35 s.
- After: #1 0.05 s, #2 0.35 s.
- Speedup vs post-submission #2: 7×.

## Local validation notes, recorded before judging

# Change of Scenery: offline candidate for the 6× gate
Official [statement](https://open.kattis.com/problems/changeofscenery) and [all-language runtimes](https://open.kattis.com/problems/changeofscenery/statistics) read by public GET on 2026-12-10 UTC. #1 Nick Wu 0.35 s (2026-09-02), tied at displayed 0.35 s by Neal Zane. To beat current #1 by 6× needs displayed 0.05 s or less; 8× screening threshold 43.75 ms, 12× stretch 29.17 ms. No submission.

Fix the guaranteed shortest route P with its prefix lengths. A distinct shortest route contains an equal-cost detour that rejoins P. First check tied minimum parallel route edges and exact-cost direct chords. For any remaining detour, remove all P–P edges and run Dijkstra with each P vertex as a source seeded at its fixed prefix distance. An off-route vertex's settled distance plus a street into P equals the prefix distance there iff there is such an equal-cost detour. The seed times are sorted already; merge them with the current minimum off-route tentative distance. Only off-route vertices occupy a cyclic Dial queue (largest edge length 10,000 < 16,384), with intrusive decrease-key and a two-layer bitset summary. Coalesce each vertex expansion's parallel decrease-key operations; stop once no distance below the target's fixed prefix remains. Compact CSR arcs store the destination and length in one word.

Both official samples passed. An independent Python heap-Dijkstra oracle counts shortest routes edge-by-edge, generates a guaranteed shortest reference path, and checks whether there is more than one: 2500 seeded instances including one vertex, parallel edges, self-loops, ties and unique routes. Reproduce `python3 cs_verify.py ./changeofscenery`; add `generate` for stress inputs before invoking bench.py.

All 5 stress families use n=10,000, m=1,000,000. AMD EPYC 9V45, GCC 14.2.0, `g++ -O3 -std=c++17` without -march=native, line input files, output to /dev/null, 7 runs each. Median wall/median CPU in ms: all vertices on route 20.4/20.2, dense no-instance 24.5/24.2, late equality on or near the final settled off-route vertex 24.8/24.4, ring crossing millions of absolute distance units 26.1/25.9, descending parallel-edge weights 21.2/20.9. Worst wall 108.6 ms (parallel scheduling outlier); other max walls ≤56.5 ms. Local experiment only; the maximum representative median passes both bounds.
