# trainline: local and Kattis statistics

[Problem](https://open.kattis.com/problems/trainline) · [Public statistics](https://open.kattis.com/problems/trainline/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](trainline.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T06:53:04+00:00; verdict/rank observation finished 2026-12-11T06:53:39+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `0b8bf3e04feb02d0fdceb8c640b478e5f2d39b67e709fd954f842cfa24c17076`.
- Test cases reported: 44/44.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.33 s, #2 0.57 s.
- After: #1 0.04 s, #2 0.33 s.
- Speedup vs post-submission #2: 8.25×.

## Local validation notes, recorded before judging

# Train Line: offline candidate

[Original 2021 NADC problem K statement](https://www.cs.ucf.edu/~dmarino/progcontests/mysols/northamerica/2021nadc/nadc2021.pdf#page=21) and [contest organizer](https://nac.icpc.global/history/year2021/). There are at most 100,000 distinct integer city positions in [0, 8,000,000], weights 1–100, and at most 100,000 stations. The reported public incumbent for screening is 0.33 s; the public Kattis statistics were not reachable from this environment at this check. No judge submission, authentication or repository operations.

## Correctness

**Discretization.** Fix the assignment of cities to their nearest stations in an optimal real-valued solution. The utility of a station to its fixed assigned cities is convex on every interval between consecutive city coordinates, since each summand is an exponential of an affine function there. On the outside rays its best value is at the extreme assigned city. Move each station to a best assigned city coordinate: the fixed-assignment score does not decrease, and allowing reassignment can only improve it.

**Certified numerical budget.** Work in integers scaled by 2^23, setting contributions beyond radius 23 to zero. At each integer distance from a set of k stations, at most 2k distinct cities can be assigned at that distance. Their population sum is at most twice that of the k heaviest cities, hence at most twice the untruncated optimum. Summing the tail bounds discarded utility by 2^(-22) times the untruncated optimum. The truncated DP, comparison, and pruning arithmetic are exact integers.

**Penalty method.** Each city's truncated kernel is a positive linear combination of interval coverage indicators. The best reward V(k) is discretely concave: merge the multiset of optimal (k-1)- and (k+1)-station placements in coordinate order, then distribute copies alternately into two k-station sets. An interval hit by both old sets meets at least two consecutive entries of the merged order, so it is hit by both new sets; an interval hit by one old set is hit by at least one new set. This proves 2V(k) ≥ V(k-1)+V(k+1), including overlaps and ties. Thus penalizing each added station by an integer λ supplies a supporting line. Two optimal counts straddling k give a lower chord bound, and every evaluated penalty gives an upper bound. The release may return the midpoint when the bound width is at most lower/750000. Its error relative to true utility is at most 1/(2·750000)+2^(-22) < 9.1·10^(-7), plus negligible printed rounding. Compile with -DEXACT to disable this early exit and solve the truncated problem to the last scaled integer. The penalty probe heuristics only select the next interior integer and cannot invalidate the bracket.

**Transition and prune.** When selected stations are ordered, station utilities at an individual city form a unimodal sequence. The sum of that sequence minus the sum of minima of consecutive pairs is exactly its maximum. So each DP transition adds a station's single-station utility minus the overlap H(i,j) with the previous station. Overlap is the total weight of the coverage intervals containing both station locations. For i<i'<j<j' the containment law gives H(i,j)+H(i',j') ≤ H(i,j')+H(i',j). Also H(i,j) ≤ H(i',j) for i<i'<j. Consequently a later row with no larger penalized score is dominated by the earlier prefix record; after a later row wins a transition, earlier rows can never beat it at subsequent coordinates. A row is also ineligible if its raw DP score upper bound cannot make a new record after adding the current station. The resulting exact penalty oracle scans only useful records within 46 units, plus the single best older record. Its worst-case time is O(nR) per probe, R=23.

**Constant-time overlap.** Integer one-sided geometric recurrences store floor(sum p·2^(R-d)) up to each city, and likewise from the right. To sum the contribution from a window, right-shift the two integral prefixes to the query's exponent and subtract. This is exact for the desired window because every included term is already an integer after scaling; all excluded terms cancel, including any carry shared by their floors. In H(i,j), utility to the farther station splits at the midpoint. A 64-bit city-position mask locates the split by popcount, or directly by index within a consecutive run. No overlap matrix is needed.

**Additional exact reductions.** Gaps above 46 separate independent components. For components of size up to eight, enumerate local station subsets, extract their concave marginal rewards, and fold them directly into the penalty query (or select the best k marginals if no larger component remains). Equal weights and equal gaps yield an exact balanced partition into city blocks of lengths floor(n/k) and ceil(n/k): a block is optimally served at its median, and its utility has decreasing successive gains. Finally if k maximum-single-utility centers can be greedily chosen with disjoint supports, they attain the sum-of-singles upper bound. When almost every city is selected, the cheapest pointwise omission losses also give a lower bound on total loss, reached exactly if the chosen omissions have sufficiently close surviving neighbors. All shortcuts fall back when their certificates fail.

## Reproduce

See final-tests.txt, wide-tests.txt, and final-bench.txt. The timing baseline baseline.cpp is this lane's own exact truncated implementation with a materialized overlap band, not third-party source.

```sh
g++ -std=gnu++23 -O2 -static -s baseline.cpp -o /tmp/trainline
g++ -std=gnu++23 -O2 -static -s trainline.cpp -o /tmp/train_release
g++ -std=gnu++23 -O2 -static -s -DEXACT trainline.cpp -o /tmp/train_exact
g++ -std=gnu++23 -O2 -static -s segment_reference.cpp -o /tmp/trainsegment
g++ -std=gnu++23 -O2 -static -s wide_reference.cpp -o /tmp/train_wide_ref
python verify.py /tmp/train_release
python medium.py /tmp/train_release /tmp/trainsegment
D=/workspace/shared/trainline-max
python verify.py /tmp/train_release "$D"
python adversarial.py "$D"
python wide.py /tmp/train_wide_ref /tmp/train_release /tmp/train_exact "$D"
python bench.py /tmp/trainline /tmp/train_release "$D" 11
```

## Release verification and timing

Official sample exactly 157.125. The release passed 4,300 independent subset enumerations and 1,200 independent contiguous-segment DP cases using the untruncated kernel; the latter's largest relative error was 6.32e-7. Eight 100,000-city adversarial fixtures also passed an independent exact truncated reference using literal distance summation and all in-band transitions; each matched the candidate's -DEXACT build exactly.

GCC 14.2.0, GNU++23 -O2 static on AMD EPYC 9V45. Eleven interleaved full-output pipe runs per binary and fixture, with child CPU and end-to-end wall medians. All 48 full-size fixtures matched the exact truncated baseline within the required tolerance. Worst family medians fell from 32.63 ms to 14.73 ms wall, and 32.44 ms to 14.57 ms CPU. The 14.73 ms wall median is 22.4× below the reported public 0.33 s, not a judge speedup.

| Full-size fixture | Baseline wall | Candidate wall |
| --- | ---: | ---: |
| Near-uniform crowded centers, k=951 | 32.63 ms | 3.14 ms |
| Fully dense random, k=48,939 | 30.74 ms | 9.39 ms |
| Largely consecutive mixed weights, k=33,333 | 25.38 ms | 11.52 ms |
| Irregular gaps 1–5, k=40,749 | 22.41 ms | 9.19 ms |
| Equal-weight irregular gaps, k=19,009 | 30.03 ms | 14.29 ms |

## Independent pre-submission replay (2026-12-11 UTC)

The exact release passed the sample, 4,300 subset oracles, and 1,200 independent untruncated segmentation cases (maximum relative difference 6.32e-7). All eight full-size literal-band reference comparisons matched the -DEXACT build; all 48 fixtures matched the local reference within tolerance. The GNU++23 judge-style static release build reached 14.47 ms worst seven-run full-output wall median; the gate retains the more conservative 14.73 ms from the 11-run study. The comparison to 0.33 s is a screening ratio, not a Kattis outcome.
