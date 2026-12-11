# plankton: local and Kattis statistics

[Problem](https://open.kattis.com/problems/plankton) · [Public statistics](https://open.kattis.com/problems/plankton/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](plankton.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T14:13:26+00:00; verdict/rank observation finished 2026-12-11T14:13:47+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `9449ddf41077ea24e61e8f48a431d20eaf4c7ce106ca1c76b0de365fa3fdd7ff`.
- Test cases reported: 31/31.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.41 s, #2 0.45 s.
- After: #1 0.01 s, #2 0.41 s.
- Speedup vs post-submission #2: 41×.

## Local validation notes, recorded before judging

# Plankton — verified local speed screen

[Official statement](https://open.kattis.com/problems/plankton) and [all-language runtime statistics](https://open.kattis.com/problems/plankton/statistics). This is an ordinary batch decision problem. Public #1 **0.41 s**, #2 **0.45 s**. All ratios below use 0.41 s. No authenticated operations, submissions or pushes.

Frozen `plankton.cpp` SHA-256 `9449ddf41077ea24e61e8f48a431d20eaf4c7ce106ca1c76b0de365fa3fdd7ff`. GNU g++ 14.2.0, exact static GNU++23 judge flags (`build.sh`); no architecture-specific instructions or compilation options.

## Algorithm

Scale every quoted log-rate by 1000, exactly. Unlimited target food is equivalent to a strictly positive directed cycle that can be reached from the initial food and can reach the requested food. Intersect the forward and backward reachability regions, split into strongly connected components, discard irrelevant loops, keep the maximum among parallel edges, and contract deterministic one-outgoing-arc chains. Their arc sums preserve cycle weight. A strongly connected component with no branching is just one cycle.

Inside each remaining component reweight arcs by an in-tree potential: every tree arc has reduced weight zero. This changes every closed-walk sum by zero. A few strictly positive edges can be tested by bounded nonnegative-cost Dijkstra along the remaining nonpositive arcs: join each positive edge to every next positive edge by the best nonpositive path and test the tiny closure for a positive diagonal. A positive simple cycle cannot spend as much nonpositive loss as the sum of all the positive edge weights, proving the distance cutoff.

For general components start from the in-tree policy (one outgoing edge per vertex except a free terminal at its root). Its current value is the exact sum along the policy path. If some outgoing edge achieves strictly more than the old value, replace it with a best improving edge. A new policy cycle certifies profit: every unchanged edge had zero slack, every new edge has positive slack, and the previous policy contained no cycle. Otherwise evaluate the new forest by tracing paths to their terminal. These values never decrease and dominate one ordinary Bellman–Ford step. If no edge improves there is a feasible potential proving no positive cycle. In a no-profit graph every maximal walk value is attained on a simple path of at most n−1 edges; improvements cannot persist through n passes.

Occasionally inspect the subgraph of nonnegative residual arcs. A positive internal arc in one of its strongly connected components immediately certifies profit. Otherwise these components are internally joined by zero paths and can be collapsed without changing the positive-cycle decision. Optional rewrites are magnitude-guarded; the base policy solver does not require the filters. Reduced weights are integer signed 64-bit. With entry weights capped at two million, even a crude bound allowing 5,000 edges in a compressed arc, 5,000 of these in an in-tree path and 5,000 arcs in a policy path keeps individual policy values below 5.1×10¹⁷.

## Independent tests

- Official three-graph sample; **12,000 small graphs** independently checked by raw maximum-weight Floyd–Warshall and reachability. Covers parallel/self edges, negative and zero cycles, exact 0.001 distinctions, source=target, signs, CRLF and no trailing newline.
- **600 independent unscripted middle graphs** to 1,000 vertices checked by synchronous original-weight Bellman–Ford, using no components, policies, reductions or candidate-style decimal parser.
- **113 maximum legal combined inputs, 565 graphs**. Each input has five graphs, each graph 5,000 vertices and 10,000 arcs. Every expected answer independently checked with `audit.py`: for 215 YES graphs, an explicit source/target-relevant strictly positive cycle; for 350 NO graphs, a potential whose difference upper-bounds every original arc in the relevant corridor. The certificate audit parses the stored files with Python Decimal, independently checks reachability and never calls the candidate. Sixty of these graphs additionally matched synchronous original-weight Bellman–Ford.
- Families include offset-masked +0.001, zero and −0.001 Hamilton cycles; long series, sparse backward arcs, adjacent and long-offset ladder arcs, many components, directed bottlenecks, planted inaccessible profitable cycles, near-neutral duplicates, extreme signs, source=goal, concentrated hubs, width-swept local chords, and difficult sawtooth perturbations.
- ASan+UBSan: 1,300 small, all 600 middle and all 565 maximum graphs; no differences or reported issues.

## Performance

AMD EPYC 9V45; regular-file stdin, independent fresh process and verified output per timing; CPU = child user+system. Each timing includes all five maximum graphs. Worst family medians:

| CPU pin / repeats per each of 113 families | CPU | Wall | Margin vs 410 ms |
|---|---:|---:|---:|
| CPU 0 / 13 | **14.341 ms** | **14.4655 ms** | **28.59× CPU / 28.34× wall** |
| CPU 1 / 9 | 13.996 ms | 14.1499 ms | 29.29× CPU / 28.98× wall |

These are local performance screens, not Kattis runtime, rank, or guarantees for every possible input. Raw timings: `frozen113.json`, `certified.json`. Exact freeze, fixture digests and metrics: `screen.json`.

Reproduction: `./build.sh; python gen.py; python more.py; python sweep.py; python audit.py; TESTS=2400 python verify.py; g++ -O3 oracle.cpp -o oracle; python middle.py; CORE=0 REPS=13 python bench.py`.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root matched all 113 certificate-backed maximum-size batches in both file and actual pipe modes (226 output checks). Conservative recorded local wall gate 14.5 ms against the vetted incumbent of 0.41 s, not a universal bound for policy iteration.
