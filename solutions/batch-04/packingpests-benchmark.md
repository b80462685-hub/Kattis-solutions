# packingpests: local and Kattis statistics

[Problem](https://open.kattis.com/problems/packingpests) · [Public statistics](https://open.kattis.com/problems/packingpests/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](packingpests.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T10:03:56+00:00; verdict/rank observation finished 2026-12-11T10:04:45+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `82fbe6e6f8dd26d5c3b87068efb74471ae35626e61b6801ae9824344546c873d`.
- Test cases reported: 112/112.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.23 s, #2 0.28 s.
- After: #1 0.02 s, #2 0.23 s.
- Speedup vs post-submission #2: 11.5×.

## Local validation notes, recorded before judging

# Packing Pests: offline algorithm and evidence

Maximizing caught value is equivalent to minimizing discarded value. A legal box on an interval takes one candy of every color. Its optimum is the sum of the color maxima, taken at their maximizing positions in their original order. Conversely the selected groups of a valid strategy lie in disjoint ordered contiguous intervals. Any unassigned gaps can be absorbed into adjacent intervals without lowering value. Let D[i] be the maximum closed-box value on the first i candies and let B[i] be the minimum over colors of their last occurrence by i (zero if some color absent). Thus D[i]=0 if B[i]=0, and otherwise
```
D[i] = max_{1 <= l <= B[i]} (D[l-1] + sum_c max_{l <= j <= i : C[j]=c} V[j]).
```
The last box may extend to i even when item i is skipped. D is nondecreasing. To reconstruct, retain the maximizing l at i and repeat at l-1; one maximizing index per color in each traceback interval gives the witness.

For a fixed color, append a new value v. At a cut l the score increases by max(0,v-old_max(l)); this is nondecreasing in l. Consequently a later active cut scoring at least as well as an earlier one permanently dominates it. Keep the undominated cuts in increasing position, hence strictly decreasing score. A different domination allows skipping a *new* cut l when D[l-1]=D[l-2]: its earlier neighbor has the same base and a larger interval at every future right endpoint. Even if that earlier cut has itself been removed, some later survivor already dominates it at all future endpoints. This argument never assumes arbitrary later dominated cuts could be skipped before their activation.

A decreasing stack per color supplies all breakpoints of its old suffix maxima. On insertion pop all smaller/equal records, cumulatively adding positive score steps to suffixes of active cuts: when the old record at j is popped, add val[j]-old at cut j+1 and set old=val[j]. After the last pop, add v-old at one past the remaining top (or 1 if none). Their sums at every l telescope to max(0,v-old_max(l)). The current best cut head never moves left, since removals only move the head to a later cut and newly activated cuts are later than all survivors. Nodes before head can be ignored in these stacks: they are absent from every surviving and every future cut. The remaining suffix update from such a node is a whole-frontier increment.

The active frontier stores differences of consecutive scores. A suffix increase only decreases its first incoming gap. If the gap becomes nonpositive, remove the preceding dominated cut, combine adjacent gaps and continue. A new rightmost cut removes dominated trailing cuts before insertion. Three levels of 64-bit occupancy words find the first active cut after a boundary in O(1) over N<=200000. One insertion and deletion per cut bounds all gap repairs across the entire algorithm.

To activate newly legal cuts as B increases, maintain the sum of color maxima on [s,i], s the first not-yet-considered cut. Each color's stack is also a decreasing deque from oldest to newest; forward links repair the surviving tail after pops. Its oldest node in the window is the maximum. Advance s one at a time and remove/adjust that oldest node when it leaves. B advances by skipping indices whose color has appeared again. Every index enters and leaves each monotone structure at most once. Complexity O(N) under the published word/universe bound, O(N+M) working memory plus input. The maximum possible caught value, 2e14, fits signed 64 bits. Counts M=1 and missing color M are both legal and handled.

## Replay
- Source: `packingpests_final.cpp`; SHA-256 `82fbe6e6f8dd26d5c3b87068efb74471ae35626e61b6801ae9824344546c873d` (see command below). Its default executable is portable x86-64, no optional CPU ISA path.
- Static GNU++23 judge flags: `export TMPDIR="$PWD/.review/tmp"; g++ -g -O2 -std=gnu++23 -static -s -x c++ -DONLINE_JUDGE packingpests_final.cpp -o .review/final`. GCC 14.2.0; local AMD EPYC 9V45. Source SHA: `sha256sum packingpests_final.cpp`.
- Independent reference `ref.cpp` uses a lazy range-add/range-max segment tree across *all* potential cut positions; it has no domination, gap tracking or candidate activation. `g++ -g -O2 -std=gnu++23 -static -s -x c++ -DONLINE_JUDGE ref.cpp -o .review/ref`.
- Independent literal open-box subset DP: `python check.py .review/final .review/ref`, 2,500 cases. `python .review/additional.py .review/final` covers every legal two-color word with values {1,1e9} for N=2..6 (5,332); all legal three-color words at N=3..7 with seeded boundary weights (2,776); 190 medium cases against direct quadratic interval DP; three over-8-MiB whitespace parser-fallback examples. Checks decode O/X, enforce box legality and score optimum.
- `python stress.py; python .review/families.py; python .review/extremes.py` generates 47 legal N=200000 fixtures, including M=1/M=N, missing/late M, near-permutations, phases, high-value ties, shuffled permutations/rare covers, record-stack cliffs, repeated boxes, whitespace variants, and 64/4096 boundaries. `python .review/finalbench.py 11 .review/final` validates the official sample optimum and independently computes each maximum-size optimum from the rebuilt reference, then checks the exact legality and score of the candidate's actual output. Each launch includes parse/solve/witness/output; timed stdout goes to /dev/null, regular-file stdin. Per-family medians, CPU then wall milliseconds: `.review/finalbench.txt`.
- On pinned core 6, worst across all 47 eleven-launch family medians: 9.517 ms CPU / 9.652 ms elapsed, both on the near-cyclic M=997 family. The fresh official public all-language times retrieved by the root via CLI are 0.23 s and 0.28 s. Ratio to the previously fastest 0.23 s is 23.83x on this local worst median; not a judge result.
- Frontier-unit replay: compile .review/unit.cpp with g++ -O2 -std=gnu++23 and run it. It compares 800,000 successor queries against std::set, 14,000 frontier head/tail results against naive suffix-score arrays, and 874 entire frontier and gap lists. All matched.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced the sample optimum, 10,608 independent literal checks, 190 medium quadratic interval-DP checks, and three oversized whitespace fixtures. All 47 legal maximum-size bodies passed independent segment-tree optimum comparison and legality/score checks of the printed witnesses. The pinned nine-run worst wall median was 11.588 ms, higher than the earlier 9.652 ms. The gate rounds the more conservative observation to 11.6 ms against 0.23 s, approximately 19.83× locally, not a judge-speed claim.
