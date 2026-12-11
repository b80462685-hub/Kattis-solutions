# jabbernetwork: local and Kattis statistics

[Problem](https://open.kattis.com/problems/jabbernetwork) · [Public statistics](https://open.kattis.com/problems/jabbernetwork/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](jabbernetwork.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T02:04:09+00:00; verdict/rank observation finished 2026-12-11T02:04:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `b95c44b39504b1676e08d47e7c88e85e7f0f91daedb80c80fa7e6702aa38caf9`.
- Test cases reported: 31/31.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 3.
- Before: #1 0.28 s, #2 1.32 s.
- After: #1 0.02 s, #2 0.28 s.
- Speedup vs post-submission #2: 14×.

## Local validation notes, recorded before judging

# Jabber Network: independent offline rework

This rework replaces the offline candidate. The earlier source and gate are archived. No submission had been made at local validation.

Reproduce sample, 4,183 brute-force sequences and 148 full-size cases plus seven timed runs per case and executable:

```bash
./run.sh
./run.sh verify  # also UBSan and independent cached-route invariant validation
```

[Official UKIEPC statement](https://codeforces.com/gym/105446/problem/J). Normalized benchmark inputs have increasing endpoint labels, distinct demand pairs, legal degrees, exactly 2,000 vertices, and 10,000 positive demands except the sparsest 15 families, which have two. The suites include five topologies, three removal orders, six distributions, edge-dominant stable trees, concentrated near-neighbor traffic, a perturbation with all distinct demand weights, and disjoint local/distant mixtures. The timing command uses GCC 14.2.0 and `-std=gnu++23 -O3 -static -s`, runs original/candidate alternately against the same regular input files, and reports whole-process CPU and wall time in ms.

## Why the rework is exact

Only demands crossing the deleted edge contribute an endpoint-dependent cost. For cross demand (s,t) of weight (c), the variable contribution of a reconnect (u,v) is (c(d(s,u)+d(t,v))). Each component therefore minimizes its own weighted distance objective over vertices of remaining degree below three. Among minima, choosing each side's smallest label independently gives the lexicographically smallest sorted endpoint pair: sorting is monotone in each coordinate.

*Sparse engine.* Simultaneous rooted traversals discover the smaller component without visiting all of the larger one. Its demand lists recover both endpoint-weight vectors. An ancestor union is sufficient to obtain every nonzero descendant mass. At an edge to a child of subtree weight (S) and side total (W), moving to the child changes cost by (W-2S). The lowest strict-majority ancestor, or the root when none exists, is a weighted median. Costs are nondecreasing outward from a median, so searching only branches that can tie or beat the best legal cost is exact. With (W=0), only the two minimum legal labels matter.

*Cut-set engine.* Every tree edge stores the set of demand IDs whose route uses it, a total load, and the two portions originating at its endpoints. When reconnecting two components, demands that did not use the removed edge retain their routes. Each cross demand toggles whether it uses each edge on the old-to-new attachment path, and does not change usage of any other retained edge. Thus each retained path edge's mask is updated by XOR with the cut mask. If the external attachment moves into a child subtree of cross weight (S), its incoming parent edge's load changes by (W-2S); movement out reverses the sign. Endpoint portions similarly gain or lose the corresponding endpoint's own cross weight. These invariants are verified by a second implementation rebuilding demand paths from the current tree, rather than doing transfers.

When an anchor has degree three, incident load minus own endpoint-originating load gives each incident port's total turn flow. The traffic turning between two ports is half the sum of those two totals minus the third total. This identifies a strictly optimal old anchor, or its only strict descending direction. For a known cut and any retained edge, the weighted intersection of their demand sets gives the cut-demand mass directed away from the original anchor along that edge. The exact bounded probe follows decreasing edges to a median and then explores by increasing cost, returning a legal optimum only after it has excluded all cheaper or smaller tied vertices. If the probe runs out of budget, the complete sparse weighted-median computation on the full cut mask is used. Unit costs, equal masses, ineligible medians and lexicographic ties are covered.

With (n) vertices and (D) demands the sparse engine is (O(n(n+D))) time. The cut-set engine is (O(n(n+D)+Llceil D/64
ceil)) time and (O(nlceil D/64
ceil+D+nlog n)) words, where (L) is the total number of shifted path edges; local probes visit only a constant number of vertices. The optional lookup table uses a constant number of words per demand.

## Timing scope

This is a local screening result, not a Kattis prediction or leaderboard result. The public #1 reference of 0.28 s comes from the existing approved notes and was not refreshed; judge hardware and timing semantics are not matched.

AMD EPYC 9V45 final run: worst seven-run wall median **9.674 ms** (path-orig-mixed), median of the 148 medians 5.119 ms, and worst individual wall run 21.787 ms. The approved original had a worst wall median of 53.080 ms on the same fixtures. Relative to the recorded public 0.28 s, the rework has **28.9× local headroom** on the worst-median screen (14 ms target). See `benchmark.csv` for every family and `checks.txt` for validation.

Root replay used the runner exact GNU++23 -O2 static flags. Sample and 4,183 oracle cases passed; all 148 families reproduced in seven runs each, worst median 11.208 ms. The gate uses the slower of the two measured worst medians.
