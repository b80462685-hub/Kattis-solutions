# mappingthegreatsea: local and Kattis statistics

[Problem](https://open.kattis.com/problems/mappingthegreatsea) · [Public statistics](https://open.kattis.com/problems/mappingthegreatsea/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](mappingthegreatsea.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T07:24:19+00:00; verdict/rank observation finished 2026-12-11T07:25:02+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `5018f670a528b5fdcfa9e255ef3cbb721eba8ff0edbfad6541f490ec3d722b63`.
- Test cases reported: 60/60.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.25 s, #2 0.37 s.
- After: #1 0.02 s, #2 0.25 s.
- Speedup vs post-submission #2: 12.5×.

## Local validation notes, recorded before judging

# Mapping the Great Sea — original offline candidate

[Official statement](https://open.kattis.com/problems/mappingthegreatsea): square binary matrix, 3..2000, count inclusion-maximal all-one rectangles, and count only those that contain a cell covered by no other maximal rectangle. Gyrating Glyphs was rejected from this batch lane because its statement explicitly says it is interactive. The organizer's latest incumbent reference for Mapping was cached at 0.25 s; no new public runtime measurement was obtained by CLI in this environment. No submission or authentication was done.

## Exact algorithm

For each bottom row y let H[j] be the inclusive run height going upwards. Any maximal rectangle with bottom y and height h is exactly a complete consecutive run of columns where H[j] ≥ h, with (1) at least one of those columns satisfying H[j] = h, barring upward growth, and (2) at least one having a zero on the next row, barring downward growth. Horizontal growth is already barred by taking a complete run.

For small h obtain the threshold bitset F by intersecting the relevant row bitsets. The two sets of marked columns within F are E = F minus the next height's bitset, and D = F intersect the below-row zero mask. When adding a subset M of the 1 bits in F as an ordinary binary integer, a marked digit starts a carry. That carry goes to the first zero after its run, independently of other marks therein; zero positions cannot start a carry by themselves. Thus the qualifying run count is popcount((F+E) & (F+D) & ~F), with carries across words and zero end padding. The AVX variants process four/eight words at once. A word generates an outgoing carry if the truncated sum is less than F; it can propagate an incoming carry, without already generating, only if F is an all-one word. The binary mask prefix computation handles these properties directly. If a surviving bottom mark remains at the fixed 18-height cutoff, enumerate only longer-height runs that could contribute, with the usual increasing-height stack on each surviving contiguous component. Each distinct stack height is closed at its first smaller bar, and a bottom obstruction in its interval certifies maximality. This gives O(N²) time even for long-lived dense runs.

For a cell c, its whole horizontal 1-run and its whole vertical 1-run through c can each extend to a maximal rectangle. Therefore if c is private both runs must lie in the same rectangle, and their bounding box must be all ones. Conversely any rectangle containing c lies in that box (its row and column through c bound its extent), so an all-one box makes c private. Within a horizontal run let u and d be the per-column upward/downward inclusive heights, with minima U and D. The horizontal run's entire all-one box is aligned with a vertical run of a cell if and only if a column attains both minima, equivalently min(u+d)=U+D. Such a row witnesses the maximal rectangle whose horizontal bounds are that run and top y-U+1. If an earlier row in that same rectangle had an exact horizontal run at those bounds, it attained the same minima at the same column(s): up increases by row difference and down decreases by that difference throughout the rectangle. As a result counting a witness only when the last row with those bounds is above the current top removes duplicates exactly. Bitwise singleton/pair cases track these witnesses within continuous column/paired-column occupancy; for pairs, signs of the up/down comparisons within one common vertical run are invariant. Wider runs use scalar/vector reductions or segmented SIMD minima. No hashing or floating point.

The implementation has exact portable scalar, AVX2, and runtime-detected AVX-512 paths, with O(N²) storage. Integer counts fit int: each histogram row produces at most N positive stack entries. Input allows arbitrary whitespace; the accelerated parser finds digit glyphs after the header instead of assuming row lengths.

## Reproduction

Run `bash verify.sh` (GNU++23, -O2, static). It builds default and forced AVX2/scalar variants; all have the official sample, 512 exhaustive 3×3 boards plus 688 random boards through 14×14 checked by Python enumeration of every rectangle and every cell it covers. The second oracle enumerates maximal rectangles with an independent conventional stack and checks private cells via exact 2D difference accumulation/prefix sums. For benchmark commands, see `bench.py`; passes taking nontrivial time set the compiler's `TMPDIR` to `.bin` for space. Sweeps use seven trials per fixture, GNU GCC 14.2.0 on AMD EPYC 9V45, process wall time based on files in page cache and child process CPU time, inclusive of input/startup/output. Affinity CPU 5 was chosen for consistent replay. RSS printed by retained generic benchmark script is high-water memory of Python child accounting and not reliable per fixture; do not cite it. Public .25 s is a provisional screen only, never a judged result.

## Result at 08:04 UTC, 2026-12-11

Source SHA-256 `5018f670a528b5fdcfa9e255ef3cbb721eba8ff0edbfad6541f490ec3d722b63`. The official sample, 1,200 independent small cases and 34 different 2000×2000 cases passed in each dispatch mode, plus a replay of a full case with a cross-buffer header, tabs/CRLF and no newline at end. The full families include density .12–.995, long-lived correlated Markov columns, random-phase cyclic resets through the mask/stack boundary, diagonals, stripes, diagonal window, shuffled holes and staggered column shelves.

| Dispatch | Worst median wall | CPU median there | Provisional 0.25 s / local wall |
|---|---:|---:|---:|
| Default, native AVX-512 | 11.3 ms | 11.2 ms | 22.1× |
| Forced AVX2 | 16.0 ms | 15.8 ms | 15.6× |
| Forced scalar | 45.7 ms | 45.5 ms | 5.5× |

The default worst was the expanded whitespace fixture; worst canonical native wall was 11.2 ms. Forced AVX2's worst was p=.75, persistence .75. Thus the 20× local screen clears on the measured native path only. AVX-512 availability/performance on the judge and the fresh positive incumbent remain unverified; no official speedup or rank is asserted.

Raw files: `benchmark-{native,avx2,scalar}.txt` and `oracle-results.txt`. To replay after verification, run `taskset -c 5 python bench.py .bin/final-native .bench/*.in .bin/loose.in` (change the CPU number if needed; replace `native` to compare fallbacks).

## Independent pre-submission replay (2026-12-11 UTC)

The official all-language table was rechecked: 0.25 s first and 0.37 s second before submission. With judge-style GNU++23 static/link flags, both default and forced AVX2 executions passed the sample, 1,200 independent small cases each, and 35 full-size output matches (including noncanonical whitespace). The independent worst wall median was 13.6 ms native. The forced AVX2 worst was 18.9 ms pinned, with an unpinned outlying family median of 25.4 ms. The gate uses 19.0 ms (13.16× vs 0.25 s) as the pinned AVX2 measurement; the scalar fallback is exact but slower. These timings do not establish which path or runtime Kattis will report.
