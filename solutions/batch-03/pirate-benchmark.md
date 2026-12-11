# pirate: local and Kattis statistics

[Problem](https://open.kattis.com/problems/pirate) · [Public statistics](https://open.kattis.com/problems/pirate/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](pirate.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T07:44:00+00:00; verdict/rank observation finished 2026-12-11T07:44:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `c63deab191d7034f3c5f684799767ad3aa446f3ec984d9ba4eef3929f1aaf22b`.
- Test cases reported: 70/70.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.40 s, #2 0.41 s.
- After: #1 0.02 s, #2 0.40 s.
- Speedup vs post-submission #2: 20×.

## Local validation notes, recorded before judging

# Pirate Chest: offline exact candidate

The public [statement](https://open.kattis.com/problems/pirate) and [statistics](https://open.kattis.com/problems/pirate/statistics) were fetched with CLI by the study coordinator and saved adjacent. The statistics snapshot shows rank 1 at **0.40 s**. Nothing in this lane was submitted; no authentication or competitor source was used.

## Algorithm and correctness

Write (S=mn) and let (s<S) be the footprint area. If the shallowest cell under the footprint has depth (d), the chest top is at level (h-d) relative to the old water surface. Volume (hs) raises the level by (hs/S), so complete strict submersion is equivalent to (h(S-s)<dS). The greatest feasible integer volume is
[
V(d,s)=sleftlfloor\frac{dS-1}{S-s}\right\rfloor
]
for positive (d,s), with zero handled separately. It is nondecreasing in both arguments. All exact volume/divisibility arithmetic fits 64 bits; the one cross-multiplication/product of the whole volume by S uses GNU's 128-bit integer type. Floating-point ratios only choose optional seed thresholds and never determine feasibility or prune.

Sort cells by decreasing depth with three radix passes and activate them one at a time. Every footprint has a last activation, which occurs at precisely its minimum depth (even with ties). At that activation its footprint contains the pivot, and all its cells are active. Row/column bitsets give each active run around the pivot. To find the largest fitting pivot-covering footprint, consider all vertical bands containing the pivot row. Intersect the horizontal runs containing the pivot column in those rows; this intersection is the widest permissible segment at that band. Both possible orientations of the dimension caps can be evaluated by clipping height/width. The clipped rectangle still fits and can be chosen to contain the pivot. Cumulative upper/lower intersections are nested, so among equal cumulative spans the farthest row dominates. An upper bound from maximal possible height and current width certifies discard, and the same applies with the roles of the axes exchanged. The exact necessary area for improving incumbent (B) is at least (lfloor BS/(B+dS)
floor+1), by ignoring integer-rounding losses in (V); using this threshold only rules out rectangles whose optimistic score cannot improve the answer.

Seeding at selected depth boundaries computes the exact largest fitting binary rectangle area at that threshold (the histogram stack gives the maximal width for each minimum height and both orientations). At all greater depths the computed area is an upper bound; both the area bound and the witness rectangle's actual numeric minimum depth are used. Whenever all areas below an interval upper bound (A) already provably cannot improve the answer in that interval, an optional shortcut seals the interval by checking all legal factor pairs of (A). For each factor pair it obtains the exact best depth with two separated sliding minima; a fixed-sized window intersects at most two aligned blocks and its minimum is the minimum of the two relevant suffix/prefix minima. Sorting/threshold selection, interval sealing, and order of checking candidates cannot alter correctness.

The sweep has a seven-million-step accounting cutout. When reached, it falls back to band minima with the conventional increasing-minimum stack, in (O(mn\min(m,n))) time overall (plus bounded preprocessing). At this point any still unexamined footprint has minimum depth no larger than the current pivot, so the fallback clips larger depths to that pivot depth. This cannot lose a still-unexamined optimum and cannot manufacture an infeasible one. The fallback processes all relevant bands (after transposing if favorable), and pruning by the already obtained feasible value is safe. Total memory is (O(mn)). No specialized CPU instruction set or native tuning flags are needed.

## Reproducible checks and benchmark

Source `pirate.cpp`, SHA-256 `c63deab191d7034f3c5f684799767ad3aa446f3ec984d9ba4eef3929f1aaf22b`. Run `bash verify.sh` (set `CPU=...` if CPU 5 is not available). The three official samples pass. Each of the default and forced-fallback modes passed 2,200 independent direct small exhaustive-rectangle checks; both agree with the separate exact full-size band enumerator on all 72 logged families. This includes rotated 1-by-500 dimensions, both orientations of rectangular full cases, and 500-by-500 narrow-cap, broad-cap, discontinuous depth, densely scattered holes, almost-tied high clusters with bridge outliers, and whitespace (tabs/CRLF/no final newline) cases. A maximum-size 160-board exploratory timing sweep additionally looked for bad families; the saved difficult representatives were included in the independent replay. Optional `fuzz-max.py` requires NumPy and reproduces the exploration.

GNU++23 `-O2 -static`, GCC 14.2.0, AMD EPYC 9V45, CPU affinity 5, seven direct input-file process runs per case inclusive of parse/startup/output. Worst median was **17.234 ms wall / 17.107 ms child CPU** (`bridge-1.in`, 500-by-500). **0.40 s / 17.234 ms = 23.2×** on this local screen, not an official judge result. `results.txt` columns are case, rows, columns, median wall ms, median CPU ms, minimum wall ms, maximum wall ms, and exact result. Forced fallback was verified for correctness, not claimed to match the normal path's timing.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build and forced-fallback build both passed the three official samples, 2,200 independent small cases each, and 72 full-output size/shape family comparisons against the separate band enumerator. Worst pinned seven-run native wall median was 19.080 ms (bridge-1). The conservative gate rounds up to 19.1 ms, giving 20.94× locally against the displayed 0.40 s incumbent. The local comparison is not the judge outcome.
