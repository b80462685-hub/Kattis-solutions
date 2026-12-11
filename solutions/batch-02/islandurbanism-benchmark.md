# islandurbanism: local and Kattis statistics

[Problem](https://open.kattis.com/problems/islandurbanism) · [Public statistics](https://open.kattis.com/problems/islandurbanism/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](islandurbanism.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T23:42:13+00:00; verdict/rank observation finished 2026-12-10T23:43:08+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a7d713bc8493a68f595b4eea089ce6eab585581eb51185fdb2b079381d9719e9`.
- Test cases reported: 104/104.
- Judge runtime: 0.06 s.
- Runtime rank: 1.
- Shortest-code rank: 5.
- Before: #1 0.85 s, #2 1.25 s.
- After: #1 0.06 s, #2 0.85 s.
- Speedup vs post-submission #2: 14.2×.

## Local validation notes, recorded before judging

# Island Urbanism • local speed candidate • 2026-12-10 UTC

Original exact C++17, including an AVX2 min-plus kernel. A minimum
bridged network either keeps one arc of the village ring or uses every
bridge and splits one village into two local components. Arc endpoints
can be chosen at villages containing destinations; the omitted gap has
no other destination village. A full-ring split assigns destinations
to the two ports and optimizes the local Steiner costs independently.
An empty split village would allow some bridge deletion without
disconnecting destinations, so it is unnecessary.

For each village apply subset Steiner DP, retaining at most eight
terminals plus a chosen root. Dense short villages use tiny all-pairs
closure; larger graphs use three valid edge relaxation passes and a
monotone radix heap seeded only by decreases in the last pass. Any
remaining violated edge must start at a last-pass-decreased vertex;
the heap propagates its exact closure. For large destination-heavy
villages first bound the two-port optimum by the maximum of the
one-port optima, then complete its DP only when needed to certify the
globally cheapest candidate. Every scenario is nondecreasing in the
two-port costs that it actually uses, so a cheapest lower-bound
scenario requiring no deferred term is exact.

Both official samples matched. The final source passed 2,100 random
whole-graph Steiner DP oracle comparisons. Sixteen representative
maximum-vertex families, including near-neighbor road graphs, evenly
spread terminals, tied weights, dense small villages, and up to 20,000
roads, were compared to a separate eager closure implementation.
Seven end-to-end repeats per family: 0.00127–0.06015 s medians; the
worst median used a 4982-vertex village with scattered terminals.
Slowest individual timing 0.06622 s. AMD EPYC 9V45, GCC 14.2.0,
C++17 -O2 plus O3 pragma. Requires AVX2 for the min-plus helper.

Official [all-language table](https://open.kattis.com/problems/islandurbanism/statistics)
fetched Dec 10 UTC: #1 0.85 s, #2 1.25 s. The worst local median meets
the 0.10625 s admission threshold, but no judge ratio is established.
