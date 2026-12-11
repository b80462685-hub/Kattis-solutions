# beacons: local and Kattis statistics

[Problem](https://open.kattis.com/problems/beacons) · [Public statistics](https://open.kattis.com/problems/beacons/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](beacons.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T15:33:37+00:00; verdict/rank observation finished 2026-12-11T15:34:00+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `c373ed7981cbc6ee653be14dd4b26638051cb32975c367bfc0a02713c94b5678`.
- Test cases reported: 25/25.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.19 s, #2 0.29 s.
- After: #1 0.02 s, #2 0.19 s.
- Speedup vs post-submission #2: 9.5×.

## Local validation notes, recorded before judging

# Beacons: offline speed screen, 2026-12-11 UTC

The official [ordinary problem](https://open.kattis.com/problems/beacons) has at most 1,000 point beacons and 1,000 mutually disjoint circular peaks. The [all-language runtime leaderboard](https://open.kattis.com/problems/beacons/statistics) showed **0.19 / 0.29 / 0.33 s** at 15:03 UTC. No worker judged submission, verdict, rank or speedup.

## Exact algorithm

The answer is the number of connected components of the undirected line-of-sight graph minus one. We join only visible endpoint pairs; the omitted graph edges either cannot improve connectivity or have an explicit blocking certificate. Four orders of short candidate edges often connect most of a dense graph early. In the general fallback all remaining cross-component pairs are tested. On a common line, unobstructed edges between consecutive sorted beacons preserve all collinear connectivity; when there are at most twelve exceptions their incident pairs are checked explicitly.

Segment/disk intersection uses integer projection onto the segment and the squared cross-product inequality; only strict interior intersections obstruct. For a fixed source, a disk casts a convex angular shadow. If both boundary directions of an angular sector lie strictly in that shadow, every ray in the sector passes through the disk. Since the endpoints are exterior, a target on such a ray is beyond the disk precisely when its squared distance to the source exceeds (distance-to-center squared minus squared radius): by the quadratic for ray/circle intersections the tangent distance is the geometric mean of the two intersections. We can safely reject that entire sector past the recorded radius. Noncertified pairs query an exact bounding-box hierarchy. Pruning tests the horizontal, vertical and segment-normal separating axes.

A narrow band of obstacles may also be indexed in integral rotated coordinates. Project disk bounds outwards; clip the source-target segment to the band and look at the small list of overlapping longitudinal buckets. A one-unit padding on intersection projections dwarfs floating error (coordinates are bounded and transformed basis components at most 128), so exact integer disk tests decide every possible hit. Where bucket enumeration is expensive, we fall back to the full hierarchy; similarly a negative query against a fitted band omitting outlier disks never certifies an unobstructed edge. Candidate axes, band fitting and processing order affect speed only.

### Additional group certificates in the preferred alternative

When at most 24 connected groups remain, consider pairs of their original member lists. They remain internally connected throughout. A disk diameter that separates the two groups horizontally or vertically, with the entire transverse extent of both groups strictly within its endpoints, blocks every connecting segment. Another certificate covers parallel lattice lines: for a rational 0<v/d<1, the scaled interpolation points (d−v)A+vB lie in a known integer arithmetic progression. Its direction is the common primitive lattice direction; the step is the gcd of the two weighted within-line steps and its bounds are their summed extrema. If **every** potential interpolation point, including gaps in that progression, lies strictly inside a disk after scaling by d, every cross edge is blocked. We try small reduced fractions of denominator at most five; failure is inconclusive. The point-coverage checks use exact integer arithmetic. Otherwise, keeping only disks whose boxes intersect the joint bounding box cannot hide a blocker; we rebuild that spatial index sparingly, or use the full one. One visible cross edge suffices to join those groups.

## Verification

The full reference does not use any spatial hierarchy, direction-sector cache, thin-band index, or grouped visibility certificates. For each source it orders target angles, computes each disk's angular interval using long-double trigonometry, and applies a range minimum to the tangent-distance threshold. A direct 128-bit rational closest-point calculation checks ambiguous rays in a narrow neighborhood of either tangent. A second implementation independently clamps the exact orthogonal projection of every segment to each candidate disk and compares the squared rational distances using 128-bit integers. For tiny cases the independent Python oracle constructs the entire graph, then counts connected components by traversal.

The tests include all 1,008 combinations of nonempty subsets of six fixed beacon sites with every subset of four obstacles, random small maps, maximum-size isolated or almost collinear layouts, lattice pore cavities and tight rings, two separated banks, rotated barriers with irrelevant outliers, a large central disk separating two distinct barrier systems, nonmidpoint barriers, isometries, giant near-boundary disks, and legal tangencies hidden by a second, strictly blocking disk. For most generated maps, even-coordinate beacons, odd-coordinate centers and even radii exclude every tangency by parity: a primitive normal with integer length has one odd and one even coordinate. Input validation independently checks geometry and disjointness.

**Measured verification:** Two official samples and 199 full/boundary maps (160 at n=1,000, 105 at m=1,000, 91 at both). All reference answers matched, including 78 supplemental closed answers. Across all full/boundary cases, the all-pairs visibility harness and the separate angular oracle matched **89,620,782 edge decisions**; 16,126,266 were additionally compared to the full 128-bit closest-point enumeration. On 376 pairs of provisional groups, the reference graph independently checked the existence of a single cross edge among 13,121,979 original beacon pairs, including 11,804,714 edges rejected at group level; 12 tailored obstacle indices were invoked.
* 4208 literal maps; 120027 pair classifications; 88453 visible; 1008 exhaustive maps. ASan+UBSan: 1508 literal maps; 22383 pair classifications; 16295 visible; 1008 exhaustive maps. The grouped static build, scalar/no-vectorization build, ASan+UBSan build and original baseline matched all 201 sample/stress outcomes. 44 whitespace fixtures, 199776 integers per route, including CRLF, tabs, no trailing newline, and >64 KiB of leading whitespace.
* On a dual-barrier fixture with two banks on each side of a large central disk, the earlier layout alone took up to 12.8138 ms across transports. The alternative rules out all cross-region groups at once and searches the two local barriers separately. The baseline source is retained under SHA `2654af052b285c1a0c29d35817edc1a975eaf021104997bea126b17d3acc9656`; it was benchmarked on 179 fixtures before the non-midpoint extension.

## Timing

Preferred original grouped source: `beacons-groups.cpp`, SHA-256 `c373ed7981cbc6ee653be14dd4b26638051cb32975c367bfc0a02713c94b5678`. GNU++23 -O2 static, GCC 14.2.0, AMD EPYC 9V45, CPU 8. No runtime or compile-time ISA-specific fast path. Fresh process per case; regular data file, piped stdin, or piped stdin and stdout. Nine randomized rounds for exact judge flags per transport; seven for the explicitly non-vectorized build. Each output verified. Wall includes process start and wait. Largest per-fixture median in ms:

|Route|CPU (fixture)|Wall (fixture)|
|---|---:|---:|
|final-native|6.7390 (151-oblique) | 6.8084 (151-oblique)|
|final-pipe|6.6590 (151-oblique) | 7.3514 (151-oblique)|
|final-both|7.2940 (125-holes-shift) | 9.1586 (022-groups)|
|final-base|6.7660 (151-oblique) | 6.8369 (151-oblique)|
|final-base-pipe|6.6130 (151-oblique) | 7.1703 (151-oblique)|
|final-base-both|6.6210 (151-oblique) | 7.2861 (151-oblique)|

**Preferred-margin local screen.** Worst across all six variants/transports: **9.1586 ms = 20.75×** against the 190 ms incumbent. These are local results, not Kattis timing or rank.

Baseline matrix (distinct unchanged SHA, 179 fixtures):

|Route|CPU (fixture)|Wall (fixture)|
|---|---:|---:|
|native|11.7760 (195-dual-wall) | 11.8400 (195-dual-wall)|
|pipe|12.0160 (195-dual-wall) | 12.6063 (195-dual-wall)|
|both|12.1840 (195-dual-wall) | 12.8138 (195-dual-wall)|
|generic|11.9680 (194-dual-wall) | 12.0536 (194-dual-wall)|
|generic-pipe|11.6340 (195-dual-wall) | 12.2657 (195-dual-wall)|
|generic-both|11.3780 (195-dual-wall) | 11.9862 (195-dual-wall)|
