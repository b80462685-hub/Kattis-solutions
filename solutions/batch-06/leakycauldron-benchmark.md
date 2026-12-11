# leakycauldron: local and Kattis statistics

[Problem](https://open.kattis.com/problems/leakycauldron) · [Public statistics](https://open.kattis.com/problems/leakycauldron/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](leakycauldron.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T17:03:28+00:00; verdict/rank observation finished 2026-12-11T17:03:49+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `730ee51908215790c14fc183eaa1a896620dcf378e99e73afc86b2d63e576b00`.
- Test cases reported: 23/23.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.22 s, #2 0.30 s.
- After: #1 0.01 s, #2 0.22 s.
- Speedup vs post-submission #2: 22×.

## Local validation notes, recorded before judging

# Leaky Cauldron: offline speed screen, 2026-12-11 UTC

**No submission, rank, speed win or publication.** The stored signed-out official [statement](https://open.kattis.com/problems/leakycauldron) is a normal single-grid, integer-output problem. [Statistics](https://open.kattis.com/problems/leakycauldron/statistics) at 11:38:15 UTC showed an all-language fastest **0.22 s** and next **0.30 s**; the comparison below is against **0.22 s**. They are public displayed times, not local measurements or enduring records. No competitor code or hidden test data was consulted.

**Source:** `leakycauldron.cpp`, SHA-256 `730ee51908215790c14fc183eaa1a896620dcf378e99e73afc86b2d63e576b00`. Distinct original solution; C++23 with no ISA-specific intrinsics/target flags and no class/struct definitions. GNU g++ 14.2.0, `-std=gnu++23 -O2 -pipe -static -s`; AMD EPYC 9V45. Exact measured binary `a.out` SHA-256 `b10ce371ce0f8f3ca3383d4372a177137238521d9686a66fe1786c91416641ed`. No deliberate delay or timing-floor modification.

## Why this computes every answer

1. Replace every tile's height by the minimum, over paths from the center to the tile, of the maximum physical height on the path. A bucket flood from the lowest available level determines this on **first discovery**: if a predecessor of threshold t first reaches y, then all possible predecessors of lower threshold have already been processed, and the threshold through the edge is max(t,height[y]). Thus actual wetness at height H is exactly a comparison on this new array.
2. For rows i through b, form the column profile p[j]=max(a[r][j], i≤r≤b). A horizontally contiguous interval becomes available at its maximum p[j]. The maximum Cartesian tree, breaking ties in favor of the smaller column index, assigns any such interval to its highest-priority maximum; its full subtree is an interval at the same threshold at least as wide. Charging subtree size times the band height therefore suffices. A one-pass stack computes the same profile when evaluating a band statically. Prefix maxima over all charged areas give all requested levels.
3. For each prospective dominant row k, per-column previous/next strictly greater entries give the intersection [L[k],R[k]] of rows on which a[k][j] bounds every coordinate. Any band inside this intersection containing k has the exact profile of k. Charging that profile at the height of the whole intersection dominates all these bands. A running farthest endpoint recognizes exactly which row pairs are covered.
4. In the kinetic alternative for a fixed top, the next-greater link for each column schedules only genuine increases. Raising a node's priority moves it up through the Cartesian tree by rotations; just before an update or subtree shrink, charge the expiring interval at the height before the new row. Increasing the bottom extends the same interval for free when no node changes. Sequential changes in a single row are safe: each intermediate profile is coordinatewise at least the old profile, so any charge at the preceding height is feasible. A node in the exact previous tree retains its interval and priority until its own update or the first rotation shrinking it, when that expiring interval is charged; enlargement at unchanged priority dominates all earlier versions. Charge every node at the final bottom. The rotation budget falls back to the exact static computation for the full top, so the worst total is O(n²m) after orientation, independent of the number of water levels. Scoring both orientations on an input R×C takes O(RC+R²+C²) time; the chosen orientation then uses O(nm log n+H) further dyadic/bucket preprocessing. With the reusable orientation arrays, memory is O(R²+C²+nm log n+H), statically bounded for R,C≤199.
5. Several exact shortcuts avoid work: four orientations are scored for layout, never for output; every eighth top first supplies a lower envelope of already **attained** areas. In a remaining static band, grouping eight columns and replacing each by its block's maximum across rows of the row-block minima gives a coordinatewise **lower** profile, hence optimistic wet rectangles. If every optimistic area is already attained, the exact band cannot improve the answer. Otherwise compute exact column maxima by two overlapping dyadic ranges. Columns at or above the earliest threshold where the envelope reaches the entire band area cannot improve any answer and split the remaining histogram. All inequalities allow ties.

## Verification

- Official sample with exact output; 1,650 deterministic random odd grids through 9×9, checking **14,719** levels with independent literal flood-fill and exhaustive four-boundary rectangle enumeration. All 256 binary-height 3×3 patterns, another 768 levels. A further 400 literal grids allowing zero ties, 400 reflect/transpose transformations, 400 doubled-height relabelings including unused levels, and 100 arbitrary whitespace, 64 KiB refill-boundary, no-final-newline parser checks.
- **81** structured H=2,500 cases (**75** at the full 199×199; six skinny/aspect-ratio cases). All **202,581** output integers matched `oracle.cpp`: physical rising-water tile activation + independent four-neighbor BFS + **vertical height histograms on each changed level**, no minimax, band pruning, Cartesian rotations, or bucketed rectangle reports. All fixture outputs additionally matched forced-static, forced-kinetic and forced-one-rotation-budget fallback builds. Input and output SHA-256s in `checksums.json`; `replay.py` validates bounds, the last answer and monotonicity.
- Families include unstructured random terrain, flats, checkerboards, concentric walls, ramps, plateaus, thin grids and reflected/transposed inputs, strictly changing and opposite record slopes, rotation cascades, row/column corridors, barriers, rough and braided outward growing landscapes, diagonal wavefronts, asymmetric basins and moving gaps intentionally deceptive to the eight-column block relaxation. Seeds and generators archived.
- Uninstrumented output and six checking binaries matched byte-for-byte. The instrumented default used all four orientations (22,20,19,20 boards), made 3,109 plain and 10,189 kinetic calls, executed 18,269,590 rotations, hit **314 real rotation-budget fallbacks** and skipped 230,124 dominated row pairs. Under a one-rotation fallback budget there were another 12,979 fallbacks. See `branches.json` and `replay-final.log`.

## Performance methodology

`bench.py` times a fresh static process, validating its whole output in every trial. Each family/pin uses one discarded warmup, **13 ordinary-file** measured repetitions and **9 genuine-pipe** ones (separate pinned taskset/cat producer). CPU is the solver child's user+system time from wait4; wall includes launch, piping, output read and child completion. Per-family medians, plus the maximum of those medians; not best-of runs. Host/scheduler, file versus pipe, Kattis's dataset, hardware and rounding may all differ. Exact raw arrays: `bench-a.out-cpu8.json`, `bench-a.out-cpu2.json`. Earlier scouting trials of different code live separately under experiments.

| Solver CPU / pipe feeder | Input | Worst CPU median | Worst elapsed median |
|---|---|---:|---:|
| 8 / 1 | file | 8.736 ms (braided-ridges) | 8.823 ms (braided-ridges) |
| 8 / 1 | pipe | 8.649 ms (braided-ridges) | 10.294 ms (square-front) |
| 2 / 0 | file | 8.813 ms (radial-seams) | 8.898 ms (radial-seams) |
| 2 / 0 | pipe | 9.317 ms (braided-ridges) | 22.174 ms (braided-ridges) |

Conservative maximum: **22.174 ms = 9.92× local screening headroom** vs 0.22 s. No claim of judge speedup; recheck the official incumbent before any separately authorized action.

Root replay verified all 162 input/output hashes and all 81 exact independent oracle outputs under judge flags, via both file and stdin pipe. The adverse 22.174 ms pipe wall is included.
