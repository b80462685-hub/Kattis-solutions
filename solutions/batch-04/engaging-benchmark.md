# engaging: local and Kattis statistics

[Problem](https://open.kattis.com/problems/engaging) · [Public statistics](https://open.kattis.com/problems/engaging/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](engaging.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T09:45:28+00:00; verdict/rank observation finished 2026-12-11T09:45:59+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `4b0ebd6b9e7db3976a9621015debdb6206f5defe1421371ecdb8fb84769d5d79`.
- Test cases reported: 32/32.
- Judge runtime: 0.12 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.28 s, #2 0.31 s.
- After: #1 0.12 s, #2 0.28 s.
- Speedup vs post-submission #2: 2.33×.

## Local validation notes, recorded before judging

# Engaging with Loyal Customers — independent offline rework

This directory preserves the earlier candidate and its measurements in
the sibling offline/ directory. The supplied official rankings show
0.28 s first and 0.31 s second. The local 20× target is 14.00 ms.
All files here were produced or tested offline.

## New structure

The original augmenting-path assignment invariant still applies: the
reduced cost of each assigned column is minimal in its row, and a
shortest alternating path from an unmatched row to a free column gives
a tight larger matching after re-pricing the search's shorter distances.

### Quotient equivalent row profiles

Call two rows equivalent when their cost arrays differ by a row constant.
An assigned row i of group g, viewed from its occupied column j, has
reduced residual arc weights

    (C_g[k] − v[k]) − min_t(C_g[t] − v[t]).

They do not depend on which row or which occupied column of its group
was reached. The first settled member of a group has the earliest
distance, hence it alone needs to expand these outgoing edges. All
members still keep their own distances and prices and can occur in an
augmenting path. The source's own group needs no later expansion either:
its direct initial distances already give exactly those relaxations.
This also contracts the homogeneous zero rows introduced by the
rectangular warm start, without collapsing their capacities.

A small sample fingerprint finds prospective duplicate groups, a full
fingerprint narrows them, and integer element-by-element verification
decides membership. Hash collisions can prevent an optimization but
never identify unequal profiles. The default implements the quotient
when a nontrivial number of augmentations remains.

### Exact short coordinates on the residual graph

Let U=max(v) and L=min(v) over columns before a search. Subtract the
common origin −30000−U from the source reduced distances. All direct
distances and all nonnegative residual edge weights are then at most
30000+U−L. When U−L≤35534, these quantities are exact unsigned 16-bit
integers with a spare sentinel. A residual increment can be calculated
by subtracting modulo 65536, which equals its mathematical unsigned
value in this range. Distances may be saturated at 65535 because the
trivial direct path to a free column is always finite and at most
65534, so saturation cannot hide a winning path. The column prices
themselves remain full-size signed integers.

This also makes it possible to do row-minimum and transfer calculations
in short lanes instead of scanning branches. The general 32-bit exact
search remains as a fallback whenever the range check fails. Native
AVX-512BW handles 32 costs at a time; the portable x86-64 SSE2 path
handles eight and does not require AVX, SSSE3, or BMI.

The rank-one warm-price fit uses the whole dense matrix but quantizes
the direction and row factors to small integer vectors before computing
their dot products; all sums are bounded in signed 32-bit lanes. These
are just suggested prices. A row is retained in the warm assignment
only if its assigned gift attains the true minimum under the full
integer costs, and every remaining row is then assigned by the exact
solver. The model cannot certify its own answer.

An exact sparse alternative that defers the exploration of omitted
arcs until a valid lower-bound distance is reached, and a separate
integer epsilon-scaling auction, were implemented and measured.
They did not give the strongest robust timings and remain in
experiments/, not on the final execution path.

## Reproduce

The 26 earlier benchmark files are read through links to offline/bench;
three additional max-dimension families are local to this directory.

~~~sh
export ENGAGE_BUILD=/workspace/shared/engage-rework-build
mkdir -p "$ENGAGE_BUILD"
export TMPDIR="$ENGAGE_BUILD"
g++ -std=gnu++23 -O2 -static engaging.cpp -o "$ENGAGE_BUILD/release"
g++ -std=gnu++23 -O2 -static -DPORTABLE engaging.cpp -o "$ENGAGE_BUILD/portable"
g++ -std=gnu++23 -O2 -static -DPORTABLE -DFORCE_AUGMENT -DFORCE_32 \
    engaging.cpp -o "$ENGAGE_BUILD/forcedscalar"
g++ -std=gnu++23 -O2 -static -DFORCE_AUGMENT -DVEC_ANY engaging.cpp \
    -o "$ENGAGE_BUILD/forcedvec"
g++ -std=gnu++23 -O2 -static -DPORTABLE -DFORCE_AUGMENT -DFORCE_GROUPS \
    engaging.cpp -o "$ENGAGE_BUILD/forcedgroup"
g++ -std=gnu++23 -O2 -static reference.cpp -o "$ENGAGE_BUILD/ref"
g++ -std=gnu++23 -O2 -static more.cpp -o "$ENGAGE_BUILD/more"
"$ENGAGE_BUILD/more"
for name in copied_profiles copied_rectangular high_range_residual; do
    "$ENGAGE_BUILD/ref" <"bench/$name.in" >"bench/$name.ref"
done
python verify.py
python bench.py
~~~

The benchmark checks every printed matching independently, rather
than requiring a particular optimal matching. The reference computes
the optimum with a separate rectangular Hungarian solver. Small
oracles enumerate the option of leaving each customer unmatched
and exercise the scalar, packed-vector, and quotient routes even
when normal dispatch would not. GCC 14.2, AMD EPYC 9V45, nine fresh
static executions per full-size family with full input and output.

## Results and limit

Both builds matched the independent reference optimum and printed
valid assignments on the official sample, 2,600 literal cases, and
29 maximum-dimension workloads. The literal cases force the scalar
search, packed native search and equivalent-row quotient separately.
UBSan also replayed the official sample and five representative full
families.

Two separate full sweeps are retained as timing-primary.csv and
timing-repeat.csv:

| Worst median among the 29 families | First sweep | Second sweep |
| --- | ---: | ---: |
| Native wall | 14.511 ms | 16.915 ms |
| Native CPU | 14.145 ms | 16.554 ms |
| Portable wall | 21.461 ms | 20.667 ms |
| Portable CPU | 21.051 ms | 20.389 ms |

The earlier portable worst median was 31.195 ms. To corroborate the
change, timing-paired.csv interleaves seven old/new executions on
six families with identical certificate checks. In that run, portable
copied_rectangular improved **36.158→16.358 ms**, rough_product
**33.207→20.126 ms**, multiple_hot_tiers **29.467→20.118 ms**, and
rectangle_transpose **32.138→19.897 ms**. An instrumented
copied_rectangular start gives 40,425 redundant row expansions skipped
versus 1,979 expansions performed in the native quotient search.
The native comparisons are mixed: rectangle_transpose improved
14.183→12.531 ms, but multiple_hot_tiers regressed 15.759→18.227 ms
in that paired run. These figures are local, not judge results.

Neither native sweep cleared the strict 14 ms robust gate; the second
native sweep is about **16.55×** against 0.28 s and the conservative
portable figure is **13.05×**. Retain the stronger portable candidate
and the structural shortcut, but do not nominate it for judging.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build and forced-portable build passed complete optimum and assignment certificate checks across all 29 legal maximum-dimension workloads. The pinned seven-run worst portable wall median was 19.576 ms. The gate uses 21.5 ms, rounding up the prior more conservative 21.461 ms wall median; against 0.28 s this is a 13.02× local screen, below the preferred 20× and above the mandatory 8×. No judge result follows from local timings.
