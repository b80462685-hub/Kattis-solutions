# daringdoubt: local and Kattis statistics

[Problem](https://open.kattis.com/problems/daringdoubt) · [Public statistics](https://open.kattis.com/problems/daringdoubt/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](daringdoubt.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T18:44:09+00:00; verdict/rank observation finished 2026-12-11T18:44:35+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `8d870ec86c25a7acc0ae2d1acc902cd8e167cb7621e53adfa4b159c8ab4f0ed8`.
- Test cases reported: 47/47.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.15 s, #2 0.20 s.
- After: #1 0.02 s, #2 0.15 s.
- Speedup vs post-submission #2: 7.5×.

## Local validation notes, recorded before judging

# Daring Doubt – offline reserve

The first three overall Kattis runtimes in the anonymous 2026-12-11 18:07:28 UTC snapshot are **0.15, 0.20 and 0.24 s**. This is ordinary batch judging; no scoring table or interactive protocol. No Kattis submission or external repository action. [Statement](https://open.kattis.com/problems/daringdoubt) · [overall statistics](https://open.kattis.com/problems/daringdoubt/statistics). Local process timings are not judged runtimes.

Frozen submission source: `daringdoubt.cpp`, SHA-256 `8d870ec86c25a7acc0ae2d1acc902cd8e167cb7621e53adfa4b159c8ab4f0ed8`. GNU++23 -O2 static executable SHA-256 `20eb0e06a85a7633355e7f0a4c0b2227ef5b92037202432e35928b8eb79a0744`. See `RESULTS.txt` for measured gates.

## Why this target

Three unreserved, unjudged candidates were compared before implementation. Gux's Sequence (.22 s) allows 500,000 online XOR-dependent queries, range copies and historical increments, up to roughly two million query integers. Joe Is Learning to Speak (.21 s) allows 200,000 words of up to 20 characters **per** case, long outputs, and no stated whole-file case cap. Daring Doubt (.15 s) has just two strings of at most 300,000 distinct event labels each, ~4.2 MB of normal maximum input and one output integer. Its ordered-set interval constraints permit deterministic compression and exact endpoint filtering. Only Daring Doubt was claimed.

## Counting theorem

Index the first story A from 1 to n. In the second story B replace each shared label by its A position and each B-only label by n+1. Let pos[r] be the B location of rank r, or missing. By uniqueness, a nonempty A interval is mutual exactly when every rank occurs in B and the extreme B positions span exactly its length.

For the edge (i,i+1) in A, let m_i and M_i be the minimum and maximum transformed values on the inclusive B segment between these two positions. If either is absent, use 0 and n+1. For a<b, [a,b] is mutual iff every edge i=a,…,b−1 satisfies m_i≥a and M_i≤b: the union of the edge segments is connected (consecutive segments share an endpoint) and is the B span of all ranks a…b. The two inequalities exclude all other labels, including B-only labels. Singletons are handled independently by the known count |A|+|B|−M.

For each fixed b, valid starts under the lower tests alone form a stack of A positions. When extending to b, pop previous starts greater than m_(b−1), then later add b. Existing starts need no other lower check. Write d_b for the stack size after those pops and before adding b. The upper tests require a>L, where L is the rightmost edge i<b with M_i>b (or L=0 when none). The number of currently surviving starts at positions ≤L is the minimum of d_j over j=L+1,…,b: at L+1 those candidates form the entire lower stack, and subsequent pushes occur after L while subsequent pops only take a suffix. If L=0 the count is zero.

The second stack tracks the still-relevant upper edges. Between successive upper-edge insertions keep the minimum of d observed over the associated time segment. An edge expires at b≥M_i; pop expired top entries and merge their minima into the previous segment. Buried expired entries cannot be the rightmost obstruction and are removed when exposed. Insert the newest edge if M_(b−1)>b, producing no nonsingleton at b; otherwise add d_b minus the minimum in the exposed top segment. A permanent sentinel stores zero. Both stacks have linear total work, independent of the number of mutual intervals (which can exceed 45 billion).

## Exact fast paths and cost

- Direct/skew components: in a permutation of contiguous ranks, split at every common prefix (reverse rank order for a skew split). Any interval crossing between resulting blocks must comprise whole consecutive blocks, because a matching proper prefix/suffix of an endpoint block would have been another cut. Thus the cross-block count is t(t−1)/2 for t blocks. Tiny complete blocks are counted directly; optional AVX-512 (or baseline SSE2) counts windows whose max−min equals their length minus one. Integer lane widths are chosen to contain the full local span. Large blocks fall back rather than assuming a decomposition.
- Partial stories split into independent A runs of shared labels whose B positions lie in the same maximal shared B run. Small runs are checked exactly. Consecutive-rank runs can reuse the direct/skew decomposition. If any run is unsuitable, the partial result is discarded and the global solver runs.
- For a sequence with few local extrema, range extrema are determined by its endpoints and interior turns only. Equal-value plateaus are conservatively included; if there are too many turns the method declines. In the monotone case the answer is the sum of lengths of consecutive common monotone runs over all right endpoints.
- Sparse endpoint filter: a nontrivial [a,b] must satisfy m_a≥a and M_(b−1)≤b. Interior block extrema rule out many candidates in constant time and boundary scans certify all surviving edges exactly. When the product of candidate counts is small, verify every ordered pair directly by checking its min/max B position over A and absence of missing labels. Stop and fall back when the product exceeds n/2. The broad-span probe chooses a computation route and cannot affect the answer.
- General fallback: blocked B range minima/maxima using prefix/suffix extrema and a sparse table on block summaries, followed by the linear two-stack theorem. With block width W=32, its time is O(m+(m/W)log(m/W)+nW), storage O(n+m+(m/W)log(m/W)); at the official limits there are no more than 14 nontrivial lookup scales. Filtered pair work is likewise bounded by O(nW) and direct microblocks have a constant size cap. A separate, genuinely O(n+m) interval-union implementation is preserved in `union.cpp` as an independent reference: it was slower on dense random local blocks.

## Independent checks

- The two official samples; 8,913 exhaustive/random literal set-comparison inputs, including every permutation up to seven events, 790,729 explicitly enumerated interval sets.
- Independent `oracle.cpp` projects B into ranks and splits at B-only events. Divide-and-conquer counts crossing windows by four disjoint cases (left/right location of minimum and maximum); two moving frequency windows handle mixed extrema. It is O(n+m log m) and has no adjacent-edge stacks, turn compression or microblocks.
- Independent `union.cpp` activates the B positions in A order; the interval containing the newest rank is maintained by its two endpoints. Its newest rank outside the component gives the earliest legal left boundary for that end. A reverse activation pass gives the latest legal right boundary per start. These component ranges form nested/disjoint families. A forward stack computes surviving starts, and a second stack merges whole contiguous ranges to get the necessary depth minimum. This implementation does not query the edge-span RMQs above. Its answer at **every A endpoint** was compared with those from a forced 100% general two-stack implementation, not merely total sums.
- `cases.py` generated 208 maximum/boundary families. 175 reach D=C=300,000, including 99 full permutations; 5 reach the maximum combined label count M=600,000. 53,676,818 independent per-right-end values were checked. Stress includes random/aligned/skew/nested/near-monotone/organ/bit-reversal permutations, bridge swaps that spoil otherwise small direct components, block widths directly on both sides of the SIMD cutoffs, partial overlaps ranging from 0 to n−1, compact and scattered holes, adversarial extrema concentrations, long whitespace and EOF without newline. Read the 208 input/answer digests in `fixtures.tsv`; no bulk generated inputs retained.
- The frozen executable's sanitizer run, pure scalar route and union implementation all matched the oracle hashes for all 208 inputs. An additional 1,350 medium cases checked native, baseline, scalar, divide-and-conquer, and union answers against a sliding minimum/maximum quadratic oracle; 780,759,064 nominal windows before breaking at missing labels. The 96 side-swap/reversal and 48 analytic composed-permutation properties provide further checks.
- The route-coverage executable is generated from the frozen source (`variants.py`). Counter columns are documented in `RESULTS.txt`. A separate non-AVX-512 run and no-intrinsics run were measured; a wide-instruction path is never necessary for correctness.

## Replay and adverse evidence

`./build.sh` recompiles the exact source. `python cases.py 118 | ./daringdoubt` reproduces one difficult all-maximum input without storing it. `python check.py` regenerates full independent hashes. `replay.sh` covers compilation, literal/oracle checking, all maximum timings and selected second-core replays. The benchmark uses warm-up plus 7 (all) or 11 (selected) repetitions, randomly interleaves routes, validates every output, records solver-only child CPU and process wall, and distinguishes file input, input pipe, and simultaneous input/output pipes. Raw samples are in JSON. Hardware is AMD EPYC 9V45; GCC 14.2.0.

Earlier measurements did **not** justify the preferred 20× claim. The first stack solution reached 13.565 ms wall on its limited screen; the independent union reached 15.916 ms. The masked microblock RMQ variant reached 16.910 ms on the organ-shaped sequence, and the interim fallback before the low-turn certificate reached 15.963 ms. Those sources and raw timings remain intact. The final candidate meets reserve-level headroom, not the preferred portable 20× threshold. None of the local ratios is a judge win.

Root verified the frozen manifest, regenerated all 208 inputs, and matched independent answer digests in file and stdin pipe with judge-style flags. Conservative gate includes the 12.699 ms largest measured wall median.
