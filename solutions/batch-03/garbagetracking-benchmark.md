# garbagetracking: local and Kattis statistics

[Problem](https://open.kattis.com/problems/garbagetracking) · [Public statistics](https://open.kattis.com/problems/garbagetracking/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](garbagetracking.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T05:04:07+00:00; verdict/rank observation finished 2026-12-11T05:04:32+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `c8fcff6bb240a7bc82cf4f6b0f102ca5c0a9d53938ee50310d60bbed3f5fe7cd`.
- Test cases reported: 13/13.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.34 s, #2 0.36 s.
- After: #1 0.04 s, #2 0.34 s.
- Speedup vs post-submission #2: 8.5×.

## Local validation notes, recorded before judging

# Garbage Tracking exact fused sweep

Official normal batch [statement](https://open.kattis.com/problems/garbagetracking) and [public statistics](https://open.kattis.com/problems/garbagetracking/statistics). Read-only audit: public minimum displayed **0.34 s**. This directory is entirely offline validation. The original source and its gate were not changed.

## Why it works

Normalize signed rectangle extents by sorting each pair of bounds. A robot of weight c on [l,r] × [b,t] contributes c to each horizontal street (x,y)→(x+1,y) for l≤x<r, y=b,t. It contributes c to each vertical street (x,y)→(x,y+1) for x=l,r, b≤y<t. Equal endpoints have the required multiplicity: an empty direction contributes no street, but two traversals of a coincident side each contribute c.

At row y the horizontal state contains both endpoint-row deposits through and including y. Its prefix H(x) counts starts strictly before x. For vertical streets maintain, at each column, rate impulses +c at b and −c at t; record both the impulse and its y-weighted moment. An impulse δ at ordinate u≤y contributes δ·(Y−u) to the integrated vertical state at Y=y or Y=y+1. Therefore the vertical prefix at those ordinates is Y A(x)−M(x), with A and M the sums of impulses and their moments over columns <x. The event at y=t uses H(r)−H(l) plus the vertical difference with exclusive endpoints r+1 and l at Y=t. The event at y=b−1 uses the same horizontal difference and the vertical difference at Y=b, and subtracts it. (At the first coordinate, the lower prefix is zero.) Exactly one y sweep processes the two kinds of streets and combines two records per query.

Vertical local prefixes and block aggregates are exact; a rate across all columns is at most 2Rc, safely signed 32-bit, and moment/answer sums are signed 64-bit. For horizontal block width 8 the full integral is at most 8·2Rc < 2³². Width 16/32 unsigned mode is selected only when a final total across every block fits in a uint32_t; every previously seen block integral and every local prefix is nonnegative and no larger. Unsigned local correction arithmetic can thus be reduced modulo 2³² and unambiguously lifted at lookup. A separate signed width-32 mode checks that total positive and negative endpoint ramp masses each fit in int32_t; the incoming rate and signed local correction are combined in 64 bits. Edge-heavy rows may sum their point impulses in a scratch block before applying them; this is just addition. There are no coordinate-alphabet assumptions beyond the official bounds.

The solver uses runtime dispatch, not compiler-wide -march=native. It has an AVX-512 path and portable scalar sweep; input uses a scalar decoder or AVX2/AVX-512 and an independent scalar fringe. The macros GT_AVX2 and GT_SCALAR are only validation controls. Time is O(input bytes + R + Q + W²) with W=4501 and small sweep blocks, space O(input bytes + R + Q + W).

## Reproduce

From the Garbage Tracking problem directory, choose a scratch path on /workspace/shared and run:

    export W=/workspace/shared/garbage-local-replay
    mkdir -p "$W/tmp"
    export TMPDIR="$W/tmp"
    g++ -std=gnu++23 -O2 -static -s garbagetracking_rework.cpp -o "$W/rework"
    g++ -std=gnu++23 -O2 -static -s -DGT_SCALAR garbagetracking_rework.cpp -o "$W/scalar"
    g++ -std=gnu++23 -O2 -static -s -DGT_AVX2 garbagetracking_rework.cpp -o "$W/avx2"
    g++ -std=gnu++23 -O2 -static -s garbagetracking.cpp -o "$W/original"
    g++ -std=gnu++23 -O2 -static -s rework_validation/ref.cpp -o "$W/reference"
    python rework_validation/gen.py "$W/data"
    python rework_validation/unit.py "$W/rework" "$W/scalar" "$W/avx2"
    "$W/rework" <rework_validation/sample.in | diff -u rework_validation/sample.out -
    for f in "$W"/data/legal-*.in; do
        "$W/reference" <"$f" >"$W/expected"
        for e in rework scalar avx2; do
            "$W/$e" <"$f" | diff -u "$W/expected" - || exit
        done
    done
    python rework_validation/pair.py 11 "$W/rework,$W/original" "$W/data"

The Python oracle walks each robot's unit street edges and independently sums covered dictionary entries. It includes signed and degenerate cases, edge-touching rectangles, byte-fringe cases without final newline, tab spacing, and 24 larger cases that enter the SIMD parser. The dense C++ oracle uses two orientation-separated, independently materialized 4502×4502 64-bit street grids and 2D sums, not the fused sweep or its block formulas. The full suite includes structured and uniform signed/positive data, maximum weights and span, boundaries, reverse directions, zero widths/heights, concentrated rows and columns, and whitespace variations.

## Local evidence

GCC 14.2.0, AMD EPYC 9V45, AVX-512 admitted at runtime, static GNU++23 -O2 executables. The primary paired CSV holds 11 executions of each binary/fixture, shuffled after one warm-up, single CPU affinity, regular-file stdin and writes to /dev/null. These are end-to-end wall and child CPU medians. The same source also passed 1,225 independent edge-by-edge cases and all 20 dense reference cases in each of native, forced AVX2 lexer plus scalar sweep, forced scalar, and a separate UBSan build; sample matched in all four modes. The 20 stress cases comprise 18 with R=Q=200,000 and two one-sided maxima.

Native worst median among the 19 canonically spaced inputs: **16.868 ms** (constant-rate-wide), equivalent to **20.16×** the displayed 0.34 s cross-machine comparison. Padded whitespace worst median: **17.626 ms / 19.29×**, and a separate replay was **17.259 ms / 19.70×**. Full-suite median of fixture medians **15.407 ms** vs the unchanged original **25.749 ms** on the same host; worst medians **17.626 ms** vs **30.723 ms**. The padded fixture is the only one over 17 ms in the 11-run paired result. Startup and scheduling variability are reflected in the per-fixture ranges. The forced AVX2-lexer/scalar-sweep fallback reached a worst tested median of **30.2 ms**, so this is not a hardware-independent 20× result and no online speed claim is made.

# Garbage Tracking: AVX2-only fused sweep

Separate candidate: ../garbagetracking_avx2_rework.cpp. Neither the original approved source/gate nor the earlier fused rework was replaced.

The same exact one-row-sweep geometry is documented in ../rework_validation/README.md. The new path uses only AVX2 for both integer decoding and the sweep. The portable fallback and AVX-512 implementation remain available. Compile with -DGT_AVX2 to remove the AVX-512 route from both decoding and sweep, or with -DGT_SCALAR to force scalar.

## Exact changes

- Four independent input ranges begin and end at token boundaries. Two AVX2 vector pairs advance them together; each uses byte-shuffle tables and the same decimal/sign rules as before. Each range's residue is scalar. Whole records are then consumed in original order, including records that straddle range boundaries.
- Horizontal local linear ramps are updated in vectors of eight lanes. A common block can update the difference of the two ramps once. Width 16 is used only when the previous final-integral check certifies that every block integral fits unsigned 32-bit; width 8 always fits. Its 64-bit outer prefix uses exactly recovered block totals.
- Vertical blocks store exclusive local prefixes of eight columns. A point impulse at local index j adds its rate and weighted moment precisely in the lanes >j; whole-block totals are updated once. One row scan supplies prior-block rate/moment totals. Endpoint lookups only read those two totals and the local prefixes, then evaluate the exact integral at y or y+1. Queries no longer reconstruct vertical prefixes one lane at a time.
- The AVX2 route needs neither BMI2 nor AVX-512 (the latter remains an optional dispatch in the default build). A forced AVX2 compiler assembly audit can check that the solver uses no ZMM or AVX-512 mask registers.

## Replay

From the problem directory with earlier generated data available under /workspace/shared/garbage-local-replay/data (see ../rework_validation/README.md):

    export W=/workspace/shared/garbage-local-replay
    mkdir -p "$W/tmp"
    export TMPDIR="$W/tmp"
    for e in new earlier; do
        if [ "$e" = new ]; then x=garbagetracking_avx2_rework.cpp; else x=garbagetracking_rework.cpp; fi
        g++ -std=gnu++23 -O2 -static -s "$x" -o "$W/$e-native"
        g++ -std=gnu++23 -O2 -static -s -DGT_AVX2 "$x" -o "$W/$e-avx2"
    done
    g++ -std=gnu++23 -O2 -static -s -DGT_SCALAR garbagetracking_avx2_rework.cpp -o "$W/new-scalar"
    g++ -std=gnu++23 -O2 -DGT_AVX2 -fsanitize=undefined -fno-sanitize-recover=all garbagetracking_avx2_rework.cpp -o "$W/new-ubsan"
    g++ -std=gnu++23 -O2 -static -s rework_validation/ref.cpp -o "$W/reference"
    g++ -std=gnu++23 -O2 -S -DGT_AVX2 garbagetracking_avx2_rework.cpp -o "$W/forced.s"
    ! grep -Eq 'zmm[0-9]|%k[0-7]' "$W/forced.s"
    for e in native avx2 scalar ubsan; do
        "$W/new-$e" <rework_validation/sample.in | diff -u rework_validation/sample.out - || exit
    done
    for f in "$W"/data/legal-*.in; do
        "$W/reference" <"$f" >"$W/expected"
        for e in native avx2 scalar ubsan; do
            "$W/new-$e" <"$f" | diff -u "$W/expected" - || exit
        done
    done
    python rework_validation/unit.py "$W/new-native" "$W/new-avx2" "$W/new-scalar" "$W/new-ubsan"
    export GLIBC_TUNABLES=glibc.cpu.hwcaps=-AVX512F,-AVX512BW,-AVX512VL,-AVX512DQ,-AVX512_VBMI2
    python rework_validation/pair.py 13 "$W/new-avx2,$W/earlier-avx2,$W/new-native,$W/earlier-native" "$W/data"

Benchmark machine and compiler: AMD EPYC 9V45, GCC 14.2.0, single-core affinity and shuffled simultaneous comparison in batches, with subprocess timings including launch, file input, writes and exit. AVX2-only timings are restricted instruction timings on this host, not a hardware-independent performance guarantee.

## Results

13 shuffled repetitions per binary/fixture, all 20 prior stress families:

| Static GNU++23 -O2 binary | Median of wall medians | Worst wall median | Worst child CPU median |
| --- | ---: | ---: | ---: |
| Earlier, forced AVX2 | 24.584 ms | 29.599 ms | 29.444 ms |
| New, forced AVX2 | 15.027 ms | 17.934 ms | 17.746 ms |
| Earlier, native dispatch | 15.513 ms | 17.846 ms | 17.625 ms |
| New, native dispatch | 15.206 ms | 18.338 ms | 18.169 ms |

The padded-whitespace fixture was the forced AVX2 worst. Every fixture median cleared 21 ms on the forced AVX2 route, a 39.4% reduction of the worst median in the paired comparison. Individual wall samples include scheduling outliers, as retained in the CSV; the threshold comparison is for fixture medians, not a hard per-run limit. Against the 0.34 s displayed public time the all-family forced AVX2 worst gives 18.96× locally, not an online result. The sample, 20 independent dense-grid cases, and 1,225 independent edge-by-edge cases passed in all four builds (native, forced AVX2, forced scalar, and forced AVX2 with UBSan).

Earlier source and gate archived. Root replay exact GNU++23 -O2 static flags: official sample, 1,225 independent oracles, 20 full-size native and forced AVX2 reference comparisons, and nine paired timings each. Worst wall median 18.158 ms.
