# fickettconjecturepolyomino: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fickettconjecturepolyomino) · [Public statistics](https://open.kattis.com/problems/fickettconjecturepolyomino/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fickettconjecturepolyomino.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T13:13:48+00:00; verdict/rank observation finished 2026-12-11T13:14:02+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `ae806d2ae53c5efcfd0e9c3fb376ecd3ba368a8c4ffac4ecd5d9ca15008b820c`.
- Test cases reported: 7/7.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.25 s, #2 0.29 s.
- After: #1 0.01 s, #2 0.25 s.
- Speedup vs post-submission #2: 25×.

## Local validation notes, recorded before judging

# Fickett's Conjecture for Polyominoes: exact local screen

[Official statement](https://open.kattis.com/problems/fickettconjecturepolyomino) · [public runtime statistics](https://open.kattis.com/problems/fickettconjecturepolyomino/statistics). Ordinary noninteractive, multi-case geometry task. Anonymous public CLI statistics snapshot 2026-12-11 UTC: fastest overall **0.25 s**, next **0.29 s**. All ratios below use 0.25 s. [Frozen original GNU++23 solution](fickettconjecturepolyomino.cpp), 5,798 bytes, SHA-256 **ae806d2ae53c5efcfd0e9c3fb376ecd3ba368a8c4ffac4ecd5d9ca15008b820c**. Correctness, integer bounds and quadratic-complexity proof (local proof notes).

**Local screen:** across files, routes and builds, worst median whole-process wall **8.5272 ms** = **29.32× local headroom**; worst median CPU **8.147 ms**. Both clear the 20× cutoff (12.5 ms). Not a Kattis timing, verdict or rank. No external submission, account use or GitHub push.

The speedup is algorithmic: evaluating all overlaps cell-by-cell at every placement is unnecessary. For each vertical shift, the second finite differences of the overlap of two row intervals have just four nonzero entries. Two prefix sums recover an entire row of possible translations. On small boards the coefficients can instead be evaluated simultaneously using exact base-128 multiplication. Only the parallel and quarter-turned orientations require a search.

## Independent checks

- The official sample file, including its **two outputs**, matched on production, forced no-vector, ASan/UBSan and an independent physical-placement oracle.
- Examined all **65,535** nonempty occupancies in a 4×4 matrix, retaining all **2,685** legally connected row-and-column-convex placements, plus **3,000** seeded randomly generated and asymmetrically padded cases. **2,287 distinct dihedral shapes** among those 5,685 cases. The literal oracle positions occupied-cell sets, directly checks all eight neighbours for border membership, and counts all overlaps explicitly under each of four rotations. Production and scalar outputs matched exactly. See replay/literal.py/.log and replay/tiny/.
- Independent full oracle directly rotates the grid four times, marks border cells by inspecting all neighbours, shifts full row bitsets for every integer translation in each orientation, and counts intersecting cells. It uses no interval/radix identity, orientation pruning, eroded interval formula or memoization. Exact line-by-line agreement on **1,663,101** outputs in **114** input files. **105** files use at least 90% of the cubic-size budget, **95** at least 99%; the maximum is exactly 10⁷. Shapes reach 215 on one side and files reach 100,000 cases. Independent input validation checks nonemptiness, connectivity, convexity of every row/column and both published aggregate caps. See replay/legal.tsv, replay/full-answers.tsv, replay/independent.cpp, replay/validate.cpp and complete replay/answers/.
- Families include random convex silhouettes, dense and sparse independently varying monotone sides, all-distinct or deliberately repeat-heavy profiles, both sides of the digit-packing switch, square/rectangular symmetries, diagonal and elbow shapes, ellipses, asymmetric missing corners, thin and extreme-aspect-ratio shapes, peripheral padding, CRLF and a file with 64 KiB numeric separators and no final newline.
- **115 complete files, 1,668,786 outputs** also passed address and undefined-behavior sanitizers. The official sample was then checked separately. Leak detection alone disabled in this sandbox. **1,000,000 additional arithmetic scans** checked 10,000,737 synthetic coefficient pairs against direct scalar rational comparisons, including 33,594 truncated equal extreme-column coefficients and 200,390 initial numerators over the packed-comparison cutoff. See replay/sanitize.log and replay/packedcheck.log.

## Timings

2026-12-11 UTC, AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -static -s, no architecture tuning. The second build disables compiler tree vectorization. Neither uses architecture-specific SIMD instructions in source. Pinned to logical CPU 3. Eleven shuffled repetitions of every family on each build and actual file/pipe input; capture and check every full stdout. Wall includes process creation and all input/output; CPU includes user and system time of the solver. No repetitions discarded. **5,016 fresh processes**.

| Build / stdin | Largest median CPU | Largest median wall | 0.25 s / wall |
|---|---:|---:|---:|
| GNU++23, file | 7.898 ms | 7.9930 ms | 31.28× |
| GNU++23, pipe | 7.847 ms | 8.1469 ms | 30.69× |
| No auto-vectorization, file | 7.835 ms | 7.9330 ms | 31.51× |
| No auto-vectorization, pipe | 8.147 ms | 8.5272 ms | 29.32× |

The slowest median in all four configurations was the mixed 10×11 family at the boundary between the two correlation algorithms. Detailed runs and hashes: replay/bench_raw.tsv, replay/bench_medians.tsv, replay/full-answers.tsv. Pilot timings were exploratory and are not the freeze measurements.

## Replay

From this directory, the saved inputs and independently computed complete answers are ready:

    export TMPDIR="$PWD/replay/tmp"; mkdir -p "$TMPDIR"
    sha256sum fickett.cpp
    g++ -std=gnu++23 -O2 -static -s fickett.cpp -o replay/prod
    g++ -std=gnu++23 -O2 -static -s -fno-tree-vectorize fickett.cpp -o replay/scalar
    g++ -std=gnu++23 -O2 -static replay/independent.cpp -o replay/oracle
    BUILDS="prod scalar" python replay/fullcheck.py pilot extra edges
    python replay/sanitize.py
    g++ -std=gnu++23 -O2 replay/packedcheck.cpp -o replay/packedcheck && replay/packedcheck
    taskset -c 3 python replay/bench.py

The physical oracle may optionally be compiled with -mpopcnt on a supporting machine (used to accelerate the original exhaustive oracle, not the candidate). For a clean oracle regeneration use a new replay/answers output directory. Original fixture generators are replay/pilotgen.py, replay/extra.py and replay/edges.py; the data and raw outputs are already archived.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root verified the integer correlation, symmetry and packed coefficient bounds, then checked all 114 saved independent input and output digests and 1,663,101 exact fractions. Conservative local wall gate 8.6 ms against the vetted incumbent of 0.25 s.
