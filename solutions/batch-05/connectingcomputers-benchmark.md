# connectingcomputers: local and Kattis statistics

[Problem](https://open.kattis.com/problems/connectingcomputers) · [Public statistics](https://open.kattis.com/problems/connectingcomputers/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](connectingcomputers.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T14:03:43+00:00; verdict/rank observation finished 2026-12-11T14:04:07+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `146b616b9e949c9ec50a949e10568f47ecd959a721df24c331db302889d0cd25`.
- Test cases reported: 35/35.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.22 s, #2 0.24 s.
- After: #1 0.02 s, #2 0.22 s.
- Speedup vs post-submission #2: 11×.

## Local validation notes, recorded before judging

# Connecting Computers: offline speed screen, 2026-12-11 UTC

No Kattis submission, verdict, rank or actual speedup. Official [problem](https://open.kattis.com/problems/connectingcomputers) and [statistics](https://open.kattis.com/problems/connectingcomputers/statistics) saved as HTML. Ordinary batch task, one connected simple cactus, 200,000 vertices, at most 300,000 edges and 24 types. Overall all-language runtime table, not a length or language-restricted ranking: #1 **0.22 s C++**, #2 **0.24 s C++** in the snapshot. All ratios below use 220 ms divided by local slowest family median; unrelated machines.

**Release:** `connectingcomputers.cpp`, SHA-256 `146b616b9e949c9ec50a949e10568f47ecd959a721df24c331db302889d0cd25`. Original C++, contains no ISA dispatch or native-CPU requirement. GNU++23 Linux/POSIX. Compiled with `g++ -g -O2 -std=gnu++23 -static -s`, GNU 14.2.0, AMD EPYC 9V45. No solution or private tests accessed.

| Binary and input | Repetitions plus one warmup | Worst child CPU median | Worst wall median | 220 / wall |
|---|---:|---:|---:|---:|
| Release, regular file | 11 | 10.313 ms (x7) | 10.482 ms (x7) | 20.99× |
| Release, kernel pipe | 11 | 10.136 ms (c0) | 10.827 ms (c6) | 20.32× |
| No large-page advice, pipe | 7 | 10.654 ms (c3) | 11.116 ms (c6) | 19.79× |
| Forced generic dictionary tree, file | 7 | 13.823 ms (x6) | 13.950 ms (x6) | 15.77× |
| Release, alternate-header pipe | 11 | 10.048 ms (c7) | 10.516 ms (c1) | 20.92× |

Each mode covers 70 inputs in a deterministic shuffled order: 68 at n=200,000, including 45 at the largest possible m=299,998, and two tiny controls. f25 intentionally pads integers and delimiters; all other standard-suite inputs use ordinary lines with names on the second line. One process per test. CPU8 affinity, child user+system CPU, spawn-to-wait wall, output redirected, warm page cache. Pipe writer on the same core; wall includes writer/scheduling. Child must handle either nonseekable stdin or a regular file. Raw per-run samples in JSON. The alternative-header sensitivity check changes only the second-line cable-name separators from spaces to newlines. The default official-format local proxy clears 20×; not a robust 20× across environment, scheduling, and diagnostic switches.

## Algorithm and correctness

Installing types corresponds to choosing the complementary set of omitted types. In a cactus, an omitted bridge disconnects; two omitted edges on the same cycle disconnect because no path external to that cycle joins two of its vertices. Conversely, if no bridge and at most one edge on each cycle are omitted, replace each omitted cycle edge along the remainder of its cycle. These replacements avoid all other omitted edges, so the graph stays connected. Hence each bridge type and each type repeated within a cycle is forced. Among the others put a conflict between distinct types on the same cycle. The legal omission sets are exactly the independent sets, including arbitrary subsets of unused types.

**Sequential spanning tree, no adjacency lists, DFS or union-find in the release.** Initially every vertex is unassigned. Scan the current edge list in order. With at least one endpoint unseen, select the edge into a tree: create a fresh group if necessary or attach the new endpoint to the old endpoint's group. Remember a previously unseen endpoint as child. When both endpoints are assigned to the same group, reject the edge and give it a fresh positive ID. Otherwise append the edge between group representatives to the next stage, retaining its original identity. Each group is built as a tree; contracting these trees leaves a connected multigraph on the groups. The rejected edges are internal to already connected groups. By induction the selected edges over all stages form a spanning tree of the original graph. Each rejected edge closes one fundamental cycle in this tree; in a cactus these cycles are edge-disjoint.

**Recover cycle ownership without walking or indexing the tree.** Think of the ID of each rejected edge as a label on that edge. The unique assignment on tree edges that makes the XOR of all incident labels zero at every vertex is the XOR, for each edge, of the IDs of all fundamental cycles containing it. This follows by putting the rejected edge's label around its whole fundamental cycle; uniqueness follows by leaf elimination on a tree. Crucially, a tree edge of a cactus is on at most one such cycle, so zero means bridge and a nonzero value is the exact ID, not a randomized fingerprint. Compute labels from coarse to fine: promoted-edge labels are available from the next stage. Process this stage's edges in *reverse order*. For a selected birth edge its child cannot occur in any earlier edge. Thus, when reached, the child's accumulated XOR is exactly the label required on the birth edge; XOR that value at both endpoints. For rejected and promoted edges use their known label and update both endpoint totals. The coarse stage has already satisfied conservation on each contracted group, so its root's conservation equation is satisfied too. The reverse base scan builds the forced and conflict masks.

At each stage each new group contains at least two vertices, hence the vertex count halves. The promoted nonloop multigraph remains a cactus (contracting tree edges can shorten cycles to parallel-edge pairs); with v vertices it has at most 2(v−1) edges since each cycle uses at least two edges and cycles are edge-disjoint. Across all stages fewer than m+2n records suffice. The deep ordered d0 case yielded 699,952 processed records at 17 stages (299,998 base records). Both passes are linear. For independent sets, split the optional types into halves. On each right mask S choose a vertex v: the count is count(S−v)+count(S−N[v]), and the maximum is max(best(S−v),1+best(S−N[v])). For each independent left mask once, union its forbidden-right masks and read both results on the remaining right vertices. Return k minus maximum omission size and the total count. Time O(n+m+k²+2^ceil(k/2)) with 24-bit type masks; count ≤2^24. No recursion on vertex depth.

Token lookup is exact for all names promised by the problem. A byte-discrimination tree tests only offsets readable for the remaining candidate names; a whitespace character matches an end-of-name. Optional accelerators inspect the given vocabulary: a single unit offset from the end or an explicitly verified injective table; no digest is trusted without first checking all possible input names for collisions. `CC_PLAIN` disables the optional anonymous-memory large-page hint; ordinary file/pipe reading still works. `CC_SIMPLE_NAMES` bypasses alternative dictionary dispatch.

## Independent tests and artifacts

* Official sample; 399 connected labeled cactus edge sets through five vertices with generated colorings; every ternary assignment on C3/C4 (108); 1,500 random small cacti. Literal check reconstructs connectivity by traversal for every installed-type subset. Delimiter, integer zero-padding and page-end cases included.
* 425 additional independently generated graphs up to n=3,100 with prefix/digit dictionaries and page endings. Independent adjacency-list DFS oracle `ref.cpp` uses explicit ancestor-path cycle marking and a distinct maximum-degree branching counter. Each expected answer compared to release, no-hint, and tree-dictionary executables, both regular file and pipe. All six modes also matched on all 70 full/control fixtures.
* `direct.cpp` computes connectivity directly in the original graph by edge unions with rollback, not using any cactus decomposition. Checks all subsets for ≤12 used types; otherwise all single/double omissions plus up to 64 seeded larger probes and the full omission. Reconstructs constraints from the direct answers then enumerates all masks in a flat DP. All 70 matched both DFS and the release. `simple.cpp` provides a separate, readable implementation of the sequential algorithm with ordinary containers and independent-set recursion.
* Full fixtures include long and short cycles, branching or chain topology, shuffled and adversarial creation orders, 17-stage near-saturation, repeated/unused names, long-prefix dictionaries, no optional conflicts, matchings, C23, K23, K11,12, disjoint triangles and all forced. Sixteen maximum inputs also have *planted* constraints with independent expected subset counts, for example 354,294 for a matching with one isolate, 6,143 for K11,12, 8,388,608 for the free 23 types. See `conflicts.cpp` and `cross.cpp`. The latter eight cross hard variable/fixed-length dictionaries, almost-saturated versus shuffled contraction levels, and nontrivial optional-color conflict graphs. These exposed avoidable variable-size copies in the first hash path; the final release uses bounded constant-width loads plus precomputed exact byte masks (slow path at EOF).
* `reproduce.sh` compiles from scratch, regenerates all inputs, normalizes the names to the second line, checks SHA-256, replays validation and timing. It needs about 770 MiB, mostly for the two full input suites. Set `CORE` to an available CPU if 8 is unavailable. Raw `final-*.json` files time the exact archived source. The compact and DFS baseline timing JSONs are informational on six earlier whitespace-equivalent fixtures (the DFS reference intentionally validates graph properties).

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root matched all 70 independent reference answers in both file and actual pipe modes (140 checks). The observed earlier transport and diagnostic medians are retained; conservative selection gate 15.9 ms against the vetted 0.22 s incumbent, not a 20× all-conditions claim.
