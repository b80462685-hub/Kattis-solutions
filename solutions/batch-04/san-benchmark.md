# san: local and Kattis statistics

[Problem](https://open.kattis.com/problems/san) · [Public statistics](https://open.kattis.com/problems/san/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](san.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T09:34:14+00:00; verdict/rank observation finished 2026-12-11T09:34:48+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `727eb18336092b9e2ecf04a5ebef9e92c5338c88dda34a65254d9e8362662dfb`.
- Test cases reported: 13/13.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.54 s, #2 0.67 s.
- After: #1 0.05 s, #2 0.54 s.
- Speedup vs post-submission #2: 10.8×.

## Local validation notes, recorded before judging

# San: exact reverse-add multiplicities, native scalar GNU++23

Frozen checked file: `san_adapt.cpp`, SHA-256 `04fdc2a837067ef863692ebc6bdd4e06ff2a1776b6ac0d6ede936a81910231e5`. This file has no special ISA, native flags, SIMD dispatch, file input dependencies or embedded answer data. All tables are generated from decimal arithmetic. Public pre-submission runtime #1 0.54 s, #2 0.67 s. No Kattis submission in this lane.

## Compression, and why one pass suffices

Write F(u)=u+reverse(u). Each positive integer occurs once as the start of its row. Everything else is an image of F; F(u)>u, so a row never revisits a value. A number of length d is grouped by the outside-in sums p_i of its paired digits; for odd d, the center field is the center digit itself. All inputs in a group have the same first image:
`x=Σ p_i(10^i+10^(d−1−i)) + [d odd] 2·center·10^floor(d/2)`.
The initial multiplicity is the product of the numbers of ordered digit pairs giving each sum. With an unrestricted pair this count is p+1 for p≤9, otherwise 19−p. The outer pair forbids a zero leading digit, so for 1≤p≤9 it is p instead, and for p≥10 it remains 19−p. A central digit has one choice, and a one-digit input excludes zero.

For every group, add the direct weight to earlier contributions that reached that group. Record the total weight at the common image x, then add it to the group whose input digits are those of x. Process by increasing source length, then outer sum (for d=1, by increasing digit). This is a topological order: the d-digit input's image cannot shorten. If x remains d-digit, its leading digit is at least the source outer sum p; the paired contribution and all other contributions are nonnegative. Then p≤9, its units digit is p, so its next outer sum is at least 2p>p. For d=1, the image doubles instead. Distinct tuples which happen to have the same image need not be deduplicated because they refer to disjoint source rows/arrivals. For d=10 and p≥5 with x still admitted, the next outer sum is ≥10, forcing its next image beyond 10^10; propagation is safely skipped there. A 10-digit source tuple whose x≤10^10 cannot have p≥10 since even 10(10^9+1)>10^10. Accordingly x=10^10, although present as a row start, is never generated as an image. An 11-digit raw input in bounds can only be 10^10 and its first image is already out of bounds.

Mixed radix 19 (outer/interior pairs) and 10 (odd center) maps every tuple to a unique array slot. Its key is additive in the input digits, so tables for the upper/lower five digits map x to its destination in a constant number of operations. Unvisited nodes beyond the largest query endpoint have no effect. 32-bit pending counts are checked on every transfer; if necessary the program replays exactly with 64-bit counts. Full-domain forced-64 verification agrees. Safe 64-bit bound independently: among values up to 10^10 there are at most 10^10 rows that can contribute and any row has at most 10^10 entries in that range by monotonicity; more sharply each fourth consecutive transition raises length or causes at least four doublings of the nonzero outer sum in one length, which is impossible for a retained length. Thus fewer than 60 entries per row for all lengths in scope, and totals <6×10^11. The exact full-domain total is 18,630,280,263.

For endpoints E=A−1,B sort by three radix passes. Each weighted visit contributes to every endpoint E≥x, so add its weight to the first such endpoint's difference slot and take prefix sums; add the single visit from every row-start integer ≤E. Packed bins pre-index the first three local thresholds, and binary-search larger bins. Empty bins are valid, duplicate endpoints receive the same prefix count, and [A,B] is the difference of the two cumulative values. Complexity is linear in q radix work and the tested decimal tuples, apart from binary searches in unusually dense endpoint bins.

## Independent verification and screening

- Scalar GCC 14.2.0 build (AMD EPYC 9V45): `export TMPDIR="$PWD/build"; g++ -O2 -g -s -static -std=gnu++23 -DONLINE_JUDGE san_adapt.cpp -o build/adapt`. For forced-wide add `-DSAN_FORCE_WIDE` and change binary name to `build/adapt64`.
- Independent reference: compile `reference.cpp -o build/ref` with the same flags and run `build/ref build`. It obtains digit multiplicities by explicitly enumerating ordered digit-pairs, forms their product via a convolution, coalesces equal numeric values by sorting for **each entire generation**, and computes successors by decimal string reversal. It uses no tuple-DAG ordering, packed query buckets, or mixed-radix destination LUT. Then it combines all generations into a sorted 64-bit CDF file; the solver does not use this file.
- `python verify.py build/adapt build/adapt64`: three official samples plus literal raw-start forward enumeration through 100,000, checked in both builds for 60,000 singleton and 40,000 random interval queries with nontrivial whitespace.
- `python domain.py build/adapt build/adapt64`: every one of the independently generated **2,541,196 distinct nontrivial support singleton** multiplicities and total [1,10^10] match for both binaries. This exhausts additional mass in the full domain. Max extra singleton multiplicity was 164,553; 27 nonempty image generations. See `build/domain.log`.
- Full-size stress inputs: original `fixtures/uniform.in`; `python verify.py gen; python heavy.py` reproduces the remaining 21. For each file, `build/ref < file.in > file.ans`. Use `python bench.py build/adapt 11 4` (choose a permitted logical core) for a shuffled pinned, end-to-end replay, comparing **complete** output for every launch.
- 22 representative/adversarial workloads (21 with q=100,000), including skewed, support-adjacent, bins with 4/8/16/64 endpoints, widely separated random endpoints, repeated, descending and close intervals. Worst 11-run median 27.874 ms CPU / 29.403 ms wall, headroom 18.37× vs 0.54; not a 20× robust result or a Kattis speedup claim. Full numbers: `build/adapt.log`. Prior nonadaptive binning hit 28.549 ms on dense-low queries; the frozen version reduced that specific workload to 23.600 ms wall. Do not select only the faster shapes.

## Faster frozen variant (preferred for rehearsal)

`san_lut.cpp`, SHA-256 `727eb18336092b9e2ecf04a5ebef9e92c5338c88dda34a65254d9e8362662dfb`, has the identical aggregation proof. Decimal half-key tables are now generated in blocks of 100 using the additive contribution of the low two digits plus that of their high quotient. The inner enumeration derives its inclusive legal radius once per outside prefix; for monotone values v+t·a, t≤floor((max−v)/a) is exactly the old loop test. No ISA-specific code or constants generated from reference data. Compile the two modes to `build/lut` and `build/lut64` and substitute those names in the replay commands. Both exact builds match the samples, 100,000 literal queries, all 2,541,196 support singleton counts and the combined full-domain total (see `build/domain-lut.log`). Default whole-process median over 11 pinned launches per each of 22 stress shapes: worst 23.279 ms CPU / 24.409 ms wall (bin8), a 22.12× local margin; see `build/lut.log`. No Kattis result.

Forced-wide full stress timing also completed: worst of nine pinned medians 21.754 ms CPU / 22.244 ms wall, all 22 outputs exact (build/lut64.log). Different core/replay, so keep the more conservative 24.409 ms default gate.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build and forced-wide build reproduced three samples and 100,000 literal queries each. A freshly built independent generation oracle matched every one of the 2,541,196 support singleton counts, the total 18,630,280,263, and all 22 large-fixture outputs. A first pinned full sweep saw 24.016 ms maximum-family CPU median but 54.472 ms maximum-family wall median. A separate pinned repeat on a different allowed logical CPU reached 21.012 ms CPU and 21.634 ms wall as the worst medians. The selection gate conservatively retains 24.5 ms, rounding up the prior stable 24.409 ms wall median, and records the noisy repeat rather than assuming a cause. Local results do not establish judge speed.
