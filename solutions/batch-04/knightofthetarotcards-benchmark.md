# knightofthetarotcards: local and Kattis statistics

[Problem](https://open.kattis.com/problems/knightofthetarotcards) · [Public statistics](https://open.kattis.com/problems/knightofthetarotcards/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](knightofthetarotcards.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T12:13:06+00:00; verdict/rank observation finished 2026-12-11T12:13:34+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `7c8eb8abcf08574063848744252f9de2eb59d1c28bd1a467ad9ff165be143a16`.
- Test cases reported: 53/53.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.25 s, #2 2.55 s.
- After: #1 0.01 s, #2 0.25 s.
- Speedup vs post-submission #2: 25×.

## Local validation notes, recorded before judging

# Knight of the Tarot Cards: exact arithmetic shortest path

[Official statement](https://open.kattis.com/problems/knightofthetarotcards) · [public runtime statistics](https://open.kattis.com/problems/knightofthetarotcards/statistics). Ordinary noninteractive infinite-board problem. Anonymous CLI snapshot 2026-12-11 UTC: **0.25 s** fastest overall, **2.55 s** next. We use 0.25 s, not 2.55 s, for all margins. [Frozen original GNU++23 source](knightofthetarotcards.cpp), **3,781 bytes**, SHA-256 **7c8eb8abcf08574063848744252f9de2eb59d1c28bd1a467ad9ff165be143a16**. Lattice proof, safe reductions and lower-bound certificate (local proof notes).

**Local screen:** across every timed build, input and family, worst median whole-process wall **8.3245 ms**, **30.03×** local headroom; maximum median CPU **4.489 ms**. Both clear the 20×/12.5 ms cutoff. These are local-only figures, not a Kattis timing or rank. No external submission, account use or GitHub push; no intentional delay.

All reachable displacements form either a scaled integer lattice or its checkerboard sublattice. One integer encodes both possibilities: purchases take gcds and accessibility of cards and the goal is divisibility. A projected graph on at most 12 prime-power conditions gives provable A* lower bounds; missing a useful prime can slow the solver but cannot alter its answer. The optimization matters: in paired ablation over ten fixed hard inputs, the unprojected search took 251.5414 ms versus 3.4742 ms on the six-prime cover family (72.40×), and 203.8022 versus 2.4439 ms on the seven-prime family (83.39×). Those ablations ran separately on CPU 4 and are not the freeze gate.

## Verification

- All **3 official samples** matched on both candidate builds, the sanitized build and the independent reference.
- **746,496 exhaustive two-card configurations**: all 6×6 ordered pairs of move types with offsets in 1…3 and every one of the 144×144 starting/second-card displacements. A physical torus BFS tries the actual eight knight moves using no gcd formula. The 12×12 torus is exact for these bounded offsets, not a speculative clipping of an infinite board. Another **8,000** seeded one-to-nine-card cases enumerate all **481,042 reachable bought-card subset states** in total. Both frozen builds match every result, including impossible goals and cases where another card at the start is preferable to the first listed card. See replay/torus.py/.log.
- **135 maximum-size inputs**, all with **n=1,000** and independently checked legal coordinates, offsets and prices. Full reference is unpruned Dijkstra on separate (coordinate gcd, checkerboard) labels, checking normalized x/y coordinates directly. It does not use integer-code divisibility, dominance filtering or projected costs. **120 finite, 15 impossible**; maximum expected cost **29,000,000,000** requires 64-bit arithmetic. Includes three-to-eight-prime cover families, location-dependent gates, 28-step dyadic unlocks, many distinct prime divisors, duplicate and overlapping start-site cards, billion-cost purchases, checkerboard-only obstructions, and relative coordinates as large as two billion. Inputs, expected costs and SHA-256 hashes are in replay/expected.tsv.
- **270** successful maximum-size ASan+UBSan outputs: every original fixture and a rotated/suitably reflected, noninitial-card-shuffled, tab/CRLF and no-final-newline variant. Leak checking alone disabled in this sandbox. Samples were separately checked. See replay/sanitary.log.

## Timing

2026-12-11 UTC; AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -static -s. Second build additionally disables compiler tree vectorization. Neither uses native-architecture flags or SIMD intrinsics. Pinned to logical CPU 3. Eleven shuffled repetitions each on regular-file and actual pipe input; all **5,940** returned answers checked, no discarded runs. Whole process, including startup, parsing and output. Wall includes scheduling and I/O; no substitution of the lower solver CPU value for wall time.

| Build and stdin | Largest family median CPU | Largest family median wall | 0.25 s / wall |
|---|---:|---:|---:|
| GNU++23, file | 4.342 ms | 6.2705 ms | 39.87× |
| GNU++23, pipe | 4.486 ms | 6.5391 ms | 38.23× |
| No auto-vectorization, file | 4.340 ms | 8.3153 ms | 30.07× |
| No auto-vectorization, pipe | 4.489 ms | 8.3245 ms | 30.03× |

Worst wall: pospower-gate-low-2, no-auto-vectorization pipe. Raw runs and per-family medians: replay/bench_raw.tsv and replay/bench_medians.tsv. The possible display rounding of very small judged times does not establish a numeric speedup.

## Replay

From this directory (GNU++23, standard Python):

    export TMPDIR="$PWD/replay/tmp"; mkdir -p "$TMPDIR"
    sha256sum tarot.cpp
    g++ -std=gnu++23 -O2 -static -s tarot.cpp -o replay/prod
    g++ -std=gnu++23 -O2 -static -s -fno-tree-vectorize tarot.cpp -o replay/scalar
    g++ -std=gnu++23 -O2 -static -s replay/reference.cpp -o replay/reference
    python replay/torus.py
    python replay/sanitary.py
    taskset -c 3 python replay/bench.py

The initial unpruned search and research versions are in replay/try.cpp and replay/v2.cpp…v4.cpp; only tarot.cpp is the freeze. For optional regeneration replay/full.py compares the physical-coordinate reference and v4 across the existing inputs, producing replay/expected.tsv; the independent final-source comparisons are replay/sanitary.py and replay/bench.py. replay/ablate.py compares the initial search against prod. All original input generators are preserved.

## Independent root replay

The exact frozen SHA was rebuilt under Kattis GNU++23 -O2 static flags. All 135 maximum-card fixtures independently rehashed and matched their separate unpruned lattice Dijkstra answers by both regular-file and pipe input (270 comparisons). Root reviewed the exact lattice encoding and admissible projected lower bound; the conservative whole-process local wall gate is 8.4 ms against the vetted 0.25 s incumbent.
