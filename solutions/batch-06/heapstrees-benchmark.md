# heapstrees: local and Kattis statistics

[Problem](https://open.kattis.com/problems/heapstrees) · [Public statistics](https://open.kattis.com/problems/heapstrees/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](heapstrees.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T18:32:44+00:00; verdict/rank observation finished 2026-12-11T18:33:12+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `b5a362d84213c7ae1ba587201f392cde5fa8656f856e8f29cbac2e27a24582e9`.
- Test cases reported: 49/49.
- Judge runtime: 0.06 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.15 s, #2 0.15 s.
- After: #1 0.06 s, #2 0.15 s.
- Speedup vs post-submission #2: 2.5×.

## Local validation notes, recorded before judging

# Heaps from Trees · unjudged reserve

**Worst full-file median 14.1924 ms; worst full-pipe median 14.6518 ms.** Against the official 0.15 s incumbent this is **10.57× / 10.24× locally**. These clear the 8× screening floor, not the preferred 20× (7.50 ms). Official #1/#2 both displayed 0.15 s, signed out at 2026-12-11 18:27:12 UTC. No Kattis submission or remote repository action.

Source SHA-256 `b5a362d84213c7ae1ba587201f392cde5fa8656f856e8f29cbac2e27a24582e9`; exact stripped static GNU++23 -O2 binary `a5462c1c861b0568cd901cf1ce734b08dd08220f119e08e40dc8babe611adc2b`. Algorithm, independent oracle and proof in NOTES.md. Three-candidate comparison made before implementing is in SHORTLIST.md.

| Build/cohort | File CPU / elapsed median (ms) | Pipe CPU / elapsed median (ms) | File / pipe at 150 ms |
|---|---:|---:|---:|
| Canonical release, 286 fully max-sized inputs | 14.069 / 14.1924 | 14.354 / 14.6518 | 10.57× / 10.24× |
| Forced scalar decimal parser, 18 additional max inputs | 13.829 / 13.9120 | 14.819 / 15.1027 | 10.78× / 9.93× |
| Always use general microtree hierarchy, same 18 inputs | 15.624 / 15.7575 | 16.405 / 16.6930 | 9.52× / 8.99× |

These numbers are the **largest per-input process medians** in each column. No individual times or slow families were discarded; maximum release single-shot elapsed times were 39.0211 ms file / 44.0844 ms pipe. Core and repetition counts are recorded in the raw JSON; the two 128-file seed cohorts have respectively 7 repetitions on core 6 and 5 on core 2, with 9 repetitions on core 7 for the 30 shuffled-label fixtures. This totals 3,612 timed release children, each parsing all input and printing a real answer. The harness uses actual stdin/stdout files or actual stdin/stdout pipes and reports both child CPU and parent-observed wall through process exit. It preloads the pipe feeder before timing and uses cached input files, not cold-storage reads. Shares of external scheduling time varied considerably by CPU; see dev/adverse.txt. Local speed is not judge speed.

**Mechanism:** do not construct the comparability graph or merge an ordered bag at every subtree. Sweep stable value order; each right vertex greedily matches its deepest available proper ancestor. A deterministic hierarchy places ≤63 vertices in a bitmask component and reduces its macro forest by ≥32× per level. Under the official constraints at most four levels suffice; the canonical solver retains exact direct routes for chains and bounded-depth forests. No assumptions on random order, values or expected tree height.

**Tests.**
- All four official samples. 2,200 independent full-input random trees, literally enumerating every subset and checking every relevant pair. Release, scalar, forced-general and independent subtree-profile DP agree (734 also under UBSan).
- 93,864 exhaustive small tree/ternary-value instances independently validate the combinatorial matching reduction against subset enumeration.
- 96 independent direct data-structure runs using actual release hierarchy functions on varied trees/forests and sizes straddling word and macro boundaries, including four-layer cases. For 14,471,472 arbitrary operations compare with a literal parent walk; 5,525,075 successful takes removed the exact expected vertex.
- 286 distinct 200,000-node inputs (799,205,629 total bytes), all checked by a mathematically separate subtree DP with small-to-large multisets and compared to normal, scalar, forced-general and nonrecovering UBSan builds. Among them, 58 also carry independent analytical certificates (two-depth bands of conflict stars, isolated gadgets, family of chains with independent LDS, monotone profiles). Two seeds across 128 maximum shapes plus 30 adversarial legal relabelings that alter memory locality but preserve the tree. The additional two 18-input fallback timing tables use independent seeds.
- Five parser tests on both actual regular and piped input across all builds/DP, including page-aligned EOF and a >4.1 MB input beyond the initial static buffer. Retained six compressed inputs plus their answers (4,835,983 bytes = 4.61 MiB). Raw measurements, seed, output and input SHA cover the streamed remainder.
- End-to-end medians for the independent DP on six retained cases were 14.40–75.23 ms versus 3.86–12.00 ms for the candidate on the same inputs (different parsers, not a pure arithmetic comparison). None of these is a proxy for the unseen code behind the public leaderboard.
- Complete offline replay passed; three rejected development paths plus a corrected implementation defect and all adverse statistical records are retained. Rebuild with `bash replay.sh`; `bash replay.sh timings CORE` reruns the timing banks.
# Heaps from Trees: exact word-parallel ancestor matching

**Problem.** One tree (≤200,000 vertices, root 1, parents earlier in input), values 0 through 10⁹. Maximize the number kept so every retained proper ancestor has strictly greater value than each retained descendant. Only the signed-out official problem and statistics pages were consulted, not published code or private tests.

## 1. Which matching gives the answer?

Make a poset with u≺v precisely when u is a proper ancestor of v and value[u]≤value[v]. This is transitive. A valid heap subset is precisely an antichain. Form the bipartite comparability graph (two copies of every node), edge u_L→v_R whenever u≺v; do **not** build this potentially quadratic graph. If its maximum matching has size B, the answer is n−B. Indeed, matched edges form vertex-disjoint monotone chains on the originals, so an antichain has at most one member per chain, hence size at most n−B. Conversely a minimum bipartite vertex cover has size B by König’s theorem. At least n−B originals have neither copy in that cover. Two of them cannot be comparable, as their edge would be uncovered, so they form an antichain of the required size.

Process right vertices by nondecreasing value, breaking ties by input index (ancestors before descendants). Give each right vertex its deepest eligible unmatched proper ancestor, if any. This rule yields a maximum matching. Induct on the processed prefix and fix a maximum matching agreeing so far. If the current right vertex is unmatched in it but the greedy choice g is used later, move g’s edge here without decreasing cardinality; if both are unmatched, maximum cardinality was contradicted. If the current vertex was matched to h≠g, then h is a strict ancestor of g by the deepest rule. Give g to the current right vertex. If g had a later partner t, give h to t: h is also its ancestor and value[h]≤current value≤value[t]. If g was unused, just discard h’s old edge. No earlier matches change. Thus the greedy choices can all be realized by a maximum matching. At the moment a right event is processed, all its value-eligible ancestors are active unless already used. The later activation of the right vertex's own left copy rules out self-matches.

An original is not needed on the left unless some proper descendant has value ≥ its value. One descending-index pass supplies the largest proper descendant value (stored plus one, zero for none). Compress away such impossible left candidates, reparenting each retained vertex to its closest retained ancestor. A right vertex whose value is below every proper ancestor cannot match; prefix minima down parent links detect it. Every retained right event targets its closest retained proper ancestor, which might be the parent of a retained left node or a retained ancestor of an omitted node. Stable three-pass radix sorting on the 30-bit original value preserves topological tie order; payload is query-only, activation-only, or query-then-activate. We never assign a separate value per equal node that changes comparisons.

## 2. Nearest marked ancestor in at most four word layers

Mark/unmark finitely many active left vertices; a query takes and removes the nearest marked ancestor of a specified vertex, including itself. Construct a hierarchy on the compressed forest. In a bottom-up pass promote a vertex to the next (macro) forest if either its residual subtree contains at least 64 as-yet-unblocked vertices, or at least two of its children contain a promoted vertex. A promoted vertex resets its outgoing residual size to zero. Its macro parent is its nearest promoted proper ancestor, or zero if none. Consequently:

* Every connected component of unpromoted vertices contains at most 63 vertices. Give it one 64-bit activity word; assign bit positions by increasing original/topological order. For each vertex precompute the mask of ancestors in its component including itself: the parent mask plus its own bit. The most significant set bit in the intersection with currently active bits is the deepest marked ancestor in that component.
* A component is immediately above at most one macro child: if two promoted paths entered it below its top, their LCA in it would have had two children containing pivots, so would itself be promoted. The connector of macro vertex r consists of r and the unpromoted path above r, up to but excluding its macro parent. Different connectors are disjoint. Each nonmacro component intersects at most one connector and stores a mask of the participating vertices. A macro vertex is represented in its lower layer by a singleton word in addition to its presence in the next layer.
* A macro r's activity is the Boolean “this connector has ≥1 marked lower vertex.” Changing a lower mark affects at most one connector. Maintain its exact count, propagating only a 0↔positive transition to the next layer. If a query finds no local mark, it moves up to the nearest macro record (the record for itself if it is a macro vertex). On the way back down, take r itself if marked, otherwise the highest indexed marked bit on its interior connector. All returned marks thus lie on the intended ancestor path and the deepest is taken; a changed leaf is deleted once.
* Each size-triggered promotion consumes ≥64 disjoint residual vertices. Each branching-only pivot has at least two children in the contracted forest, and its leaves must be size-triggered; hence there are fewer than or equal to as many branching-only pivots as size-triggered ones. The next forest has at most 2n/64 vertices. For 200,000 this gives at most 6,250, 195, 6, then zero further pivots. The sum of all stored layer sizes is below 206,452. Construction costs O(n) fixed-word operations summed across layers, with constant per-vertex passes. Activation/query/expansion each inspect O(1+log₃₂ n) layers, at most four here, instead of traversing an unbounded ancestor list. This is a word-RAM bound for fixed 64-bit operations, not an unrestricted constant-time claim as n→∞.

Exact short paths: if every edge descends strictly, keep all nodes; if every edge is weakly increasing, the leaves are optimal (antichain in the rooted-tree order); a star either admits the root with everyone or drops that one root. If the compressed forest is a concatenation of chains in input order, three word levels find the previous currently active position and compare with its chain's left end. If maximum depth ≤32, inspect proper ancestors directly, skipping permanently used left endpoints via path compression. No unconditional average-case claim. FORCE_GENERAL bypasses all four short paths and uses the same microtree proof.

## 3. Independent correctness evidence and reproduction

The standalone full-size oracle uses subtree DP, not a comparability graph or greedy ancestor sweep. Let F_u(t) be the largest heap subset in subtree u under an imposed strict upper bound t. For H(t)=Σ_child F_child(t), either omit u, obtaining H(t), or, when a_u<t, include it and obtain 1+H(a_u). Thus F_u(t)=max(H(t),1+H(a_u)) when permitted. Inductively F_u(t) counts entries strictly below t in a multiset S_u. Merge children's multisets to represent H; delete one least value ≥a_u if there is any, then insert a_u. For t≤a_u nothing changes. For t>a_u the count rises by one precisely when H(t)=H(a_u), the condition imposed by the recurrence. Use small-to-large ordered standard multisets, which is completely separate from the candidate's fixed-word hierarchy.

Small input files enumerate every subset and test every retained ancestor pair literally. A separate exhaustive proof stress tests pure matching on all recursive labeled trees with up to six vertices and all ternary value assignments. At full scale, independent closed-form sources include strict downward and weak upward values; disjoint chains below an incomparable root (strictly decreasing subsequences via independent patience sorting); incomparable two-depth bands, inside each only a parent-to-child star of conflicts contributes one necessary deletion; and isolated star gadgets. Permuted legal topological labels preserve the same graph. Every full benchmark also compares the independent multiset DP, portable reader, forced general, UBSan, and canonical executable, one input at a time.

microcheck.cpp includes the actual hierarchy routines and compares nearest marked ancestors with a literal parent walk under arbitrary insertions and deletions (not just matching-shaped activity). It checks deletion of the exact same vertex, not merely success/failure. Forests and sizes around the 64/2,048/65,536 boundaries exercise one to four layers. Actual regular-file and pipe runs test zero-padded mmap guards, growing pipe buffers, EOF on a page boundary, long whitespace, and leading plus/zeros. Source uses no architecture-specific vector instructions; the fast decimal decoder has an endianness-aware scalar alternative. Build flags, seeds and raw measurements are recorded locally; no judge result is inferred.

Root verified the archive hash and matched the six retained maximum-size fixtures via both transports against a freshly built independent multiset oracle.
