# roadblock: local and Kattis statistics

[Problem](https://open.kattis.com/problems/roadblock) · [Public statistics](https://open.kattis.com/problems/roadblock/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](roadblock.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T05:13:14+00:00; verdict/rank observation finished 2026-12-11T05:13:54+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `11066ab45f114996990ec437217adda4560b70b0f74e206f49e1f0b38c2ccfb0`.
- Test cases reported: 75/75.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.35 s, #2 0.35 s.
- After: #1 0.05 s, #2 0.35 s.
- Speedup vs post-submission #2: 7×.

## Local validation notes, recorded before judging

# Road Block: separate offline variant

[Official statement](https://open.kattis.com/problems/roadblock) (2-second CPU limit); [public ranks](https://open.kattis.com/problems/roadblock/statistics) still listed a tie at 0.35 s first when checked. No judge submission or authentication was attempted. Parent-directory candidate, APPROVED status, and gate were not modified.

## Why it works

Blocking an edge forces a longer route from a vertex exactly when it occurs in **all** that vertex's shortest paths. Three exact shortcuts tighten the general BFS/dominator solution:

1. Peel degree-one vertices other than the office. Their unique remaining attachment edge is used by every immigrant from the peeled component, and no shortest path from the surviving graph enters that component. Record the cumulative employee count for that edge and move the count to its attachment vertex, to represent the same paths in the reduced graph. The XOR of incident (edge, opposite vertex) identities and a separate degree field are packed in one word; an XOR is an exact identity only when the degree is one, or when canceling a known identity at degree two. A degree-one office-side stem is mandatory for each vertex past the next bridge, so its counts are recorded directly in the forward direction. A tree is solved entirely by the peel. For a graph with one cycle, all remaining vertices lie on the source stem or the cycle, and the two shortest arcs are compared on the cycle (the equal-distance vertex depends on neither arc).
2. In sparse cores, compress degree-two paths into weighted edges between higher-degree vertices and the office-side root. Apply Dijkstra on the at-most-64-path quotient, intersecting equal-distance predecessor masks. Parallel paths remain separate edge identities; loops are allowed. A vertex at internal offset i on a length-L path between a and b enters from a or b according to the comparison of d[a]+i with d[b]+L−i. A strict winner gives both its entrance's mandatory set and the local prefix or suffix. Equality gives the intersection of the two entrance sets and no local edge. Aggregate local path counts with prefix/suffix sweeps, and apply each quotient-edge count to all original edges along that path. If an entrance's mandatory set includes the very path under examination, its entrance cannot be preferred for an internal vertex, since traversing to that endpoint and back is strictly longer than entering from the other endpoint.
3. Otherwise use the usual directed BFS shortest-path graph. With one predecessor, append its incoming edge to that predecessor's mandatory chain; with several, intersect chains by LCA without appending an incoming edge. Employee totals propagate in reverse order through this dominator tree. Building jump pointers lazily does not change the tree or query results. In a BFS frontier with no other pending vertex or discovered next-layer vertex, a degree-two corridor to an unseen vertex is mandatory for all unprocessed vertices (any walk from the processed side must pass it). Its edge count is the remaining total, and the skipped vertex's own count still goes to the previous dominator chain. It is safe to reuse the current BFS slot while walking the corridor: midway vertices have only their corridor predecessor and successor as neighbors.

For unrestricted inputs the BFS/chain algorithm is O(N+M log N) time and O(N+M) space. The quotient path is linear before a bounded, at most 64-edge Dijkstra/intersection computation. Employee counts fit in signed 64 bits.

## Performance result

| Metric, worst median across 14 families | Approved original | New |
|---|---:|---:|
| Full pipe CPU | 29.29 ms | 20.16 ms |
| Full pipe wall | 30.46 ms | 21.21 ms |
| /dev/null CPU | 28.67 ms | 19.81 ms |

The full-output worst CPU median is **17.36×** below the 0.35 s incumbent (wall: **16.50×**). This is an improvement, not a 20× result: the 17.50 ms CPU threshold misses on the common-stem, long parallel-arm and retained-stem families. The 300,000-vertex relabeled tree improved from 29.29 ms to 15.01 ms full-output CPU; the equal-arm theta improved from 24.30 ms to 16.05 ms. See final-bench.txt for every family and min/median/max. These are local results, not judge measurements.

## Reproduction

The generated bulk cases were created below /workspace/shared. Benchmarks used file input, recent GCC 14.2.0 GNU++23 -O2 static, AMD EPYC 9V45, and seven interleaved old/new runs each with /dev/null and with full stdout drained through a pipe. CPU time is child user+sys from wait4. Every family was compared byte for byte with the approved candidate before timing; the pipe runs also checked the byte count. Both official samples and 2,250 independently recomputed edge-deletion BFS oracle graphs passed, including 1,150 targeted cases with tied cycles, office-side stems, zero/maximum weights, and quotient self-loops and parallel paths. Fourteen generated near-limit families include a 299,999-vertex equal-arm theta, unequal parallel paths, joined cycles, a 300,000-vertex relabeled tree, a chorded path, and a deep stem that cannot be removed by the initial office-side trimming.

```sh
g++ -std=gnu++23 -O2 -pipe -static -s roadblock_fast.cpp -o /tmp/rblk_final
g++ -std=gnu++23 -O2 -pipe -static -s ../roadblock.cpp -o /tmp/rblk1
for i in 1 2; do /tmp/rblk_final <sample$i.in | diff -u sample$i.ans -; done
python rb_verify.py /tmp/rblk_final
python adversary.py /tmp/rblk_final
python rb_verify.py /tmp/rblk_final generate
python generate_extra.py .
python final_test.py /tmp/rblk1 /tmp/rblk_final
```

# Road Block: second offline rework (incidence and frontier separators)

The [official Road Block statement](https://open.kattis.com/problems/roadblock) and [public statistics](https://open.kattis.com/problems/roadblock/statistics) previously verified a 0.35 s incumbent. This work preserves the approved original, its gate, and the previous speed_lab. Nothing was submitted and no authentication was attempted.

## Algorithmic changes

The previous tree peeling, one-cycle specialization, tiny weighted quotient, and shortest-path mandatory-edge tree remain. The general unweighted core uses three additional invariants.

1. **Omit degree-two CSR rows.** With a unique lower-level predecessor, a degree-two city's other incidence is exactly its packed incidence XOR, XORed with that predecessor incidence. With two lower-level predecessors it has no downstream arc. The office-side root is the exception and retains a row. A CSR entry addressed to a degree-two city carries the other neighbor's ID in its unused high bits, derived from the same invariant.
2. **Do not queue degree-two shortest-path sinks.** When entering an unlabeled degree-two city from a BFS layer, if its other neighbor is already known to be in the same layer, both of its incidences enter it. Defer at the earlier of the two parents in queue order. At the later parent, both mandatory-chain summaries are available: credit the sink's residents to their LCA and deduct them from the unprocessed total. No downstream shortest path can use this sink, so neither its queue slot nor a new dominator-tree node is needed. The two incoming streets cannot individually be mandatory for it.
3. **Factor singleton frontiers and their corridors.** After a full live BFS layer has only one vertex, every later shortest path must pass through it. Previously elided degree-two sinks have already been accounted for and cannot have outgoing shortest-path arcs. If the sole frontier vertex has one lower predecessor, every unaccounted employee is affected by deleting that entering edge. Charge their entire count to their inherited mandatory chain once, and write that edge's answer directly. Walk any degree-two corridor using the incidence XOR; each new corridor edge is mandatory for everybody beyond it. At the final branching city, stop inheriting this already-accounted prefix and use a fresh dominator root for subsequent edges. No earlier swallowed city except the last predecessor can be adjacent to an unprocessed vertex, so only that predecessor and the corridor endpoint need a layer label. Initial office stems similarly advance using static XOR incidence without writing a provisional next-vertex degree at every step.

4. **Collapse local diamonds and handle long paired arm layers together.** At a singleton frontier, the only forward alternatives can form two degree-two branches to one fresh next city. Each branch's first edge affects precisely that branch vertex, and either branch can be used to reach the next city. The core assigns those two answers and advances without producing frontier records for the two branch vertices. A single forward edge at such a frontier instead affects all employees beyond it.
5. On a two-city live frontier, if both cities have a unique incoming street, degree three, one fresh and distinct forward continuation each, and a common degree-two sink, advance both arms together. The intersection of their inherited mandatory chains does not change while each arm appends its own distinct edge. Compute that LCA once for the run and aggregate the shared sinks. Retain the two arm chains and normal labels at the end so all later merges work unchanged.

These are changes to which graph states are constructed and which contributions are propagated, not timing-only switches. A tested general weighted contraction was rejected: traversing and rebuilding the weighted quotient cost more than it saved on the arm families. A refill-based parser also avoids copying a full input into a large cold buffer; no mapping or regular-file-only path is used. Worst-case complexity remains O(N+M log N) time and O(N+M) space.

## Verification

Both official samples, the prior 2,250 exact edge-deletion checks, and 96 additional frontier/separator cases were checked. The extra cases construct simultaneous arms, long/narrow bottlenecks (including an office-side triangle), and mixed layered graphs with at least 64 surplus edges, preventing the tiny quotient fallback from masking the new core. The independent oracles remove each edge and recompute BFS distances. Benchmarks compare complete output byte for byte with the previous speed_lab candidate. They cover its 14 original near-limit workload families plus a 60,000-diamond chain with separating edges; bulk inputs remain under /workspace/shared.

The builds use GCC 14.2.0 GNU++23 -O2 static on AMD EPYC 9V45. Each family has seven interleaved old/new runs each with stdout discarded or fully drained and checked. CPU is user plus system from wait4; full-output wall medians are the requested local gate.

### Measured result

| Full-output median | Previous wall | New CPU | New wall |
|---|---:|---:|---:|
| Common stem | 20.17 ms | 16.67 ms | **17.63 ms** |
| Long parallel arms | 20.72 ms | 17.55 ms | **18.41 ms** |
| Retained stem | 20.92 ms | 17.78 ms | **18.68 ms** |
| Additional 60,000-diamond chain | 28.33 ms | 19.62 ms | 20.43 ms |

All three requested families cleared the 20 ms **wall median**. The slowest of the previous fourteen families was 19.38 ms wall in this run. The added diamond chain was 20.43 ms wall, so this is not a blanket 20 ms or 20× result. Large timing outliers remain visible in bench-log.txt. The three requested inputs were also piped into the parser and matched the previous candidate. The speed comparison is local only.

Algorithm-probe.txt is an untimed instrumented replay showing how often the paired-arm and diamond kernels actually fired.

```sh
g++ -std=gnu++23 -O2 -pipe -static -s roadblock_incidence.cpp -o /tmp/rbi_final
g++ -std=gnu++23 -O2 -pipe -static -s ../speed_lab/roadblock_fast.cpp -o /tmp/rbi0
for i in 1 2; do /tmp/rbi_final <sample$i.in | diff -u sample$i.ans -; done
python ../speed_lab/rb_verify.py /tmp/rbi_final
python ../speed_lab/adversary.py /tmp/rbi_final
python frontier_oracle.py /tmp/rbi_final
python make_bottlenecks.py /workspace/shared/roadblock_frontier_workloads
python final_bench.py /tmp/rbi0 /tmp/rbi_final /workspace/shared/roadblock_speed_workloads /workspace/shared/roadblock_frontier_workloads
```

Earlier source and gate archived. Root replay exact GCC GNU++23 -O2 static flags: two official sample outputs, 2,346 independent edge-deletion checks and each of 15 near-limit byte comparisons with full-output timing; worst wall median 19.01 ms.
