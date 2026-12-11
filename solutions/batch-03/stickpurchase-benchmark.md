# stickpurchase: local and Kattis statistics

[Problem](https://open.kattis.com/problems/stickpurchase) · [Public statistics](https://open.kattis.com/problems/stickpurchase/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](stickpurchase.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T05:43:14+00:00; verdict/rank observation finished 2026-12-11T05:43:43+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `703abba043be4a4c60d2f3bb9d0645723a4a0ef538bdf59c33d3a4565400f828`.
- Test cases reported: 30/30.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.37 s, #2 0.38 s.
- After: #1 0.04 s, #2 0.37 s.
- Speedup vs post-submission #2: 9.25×.

## Local validation notes, recorded before judging

# Stick Purchase exact rework

Official normal batch [statement](https://open.kattis.com/problems/stickpurchase) and [public statistics](https://open.kattis.com/problems/stickpurchase/statistics). Read-only audit: the displayed public minimum is **0.37 s** (Andrew He). No online judging or submission was performed. The prior source and any existing markers are unchanged.

## Exact algorithm

For threshold t, a plot [a,b] has overlap of at least t iff the start window [a,b−t] contains an eligible start of a length-t segment. The eligible starts form the union of [x,y−t] over sticks of length at least t. On the n−t+1 sites, one absent run of g sites excludes exactly g(g+1)/2 nonempty start windows. Therefore start with all windows, subtract triangular costs of gaps, and sum over t up to the maximum stick length.

For the general solver, discard contained sticks by scanning in increasing start order and retaining only strict right-end records. Now starts and ends of the retained sticks both increase. When a stick of length d is scanned, only the previous eligible interval matters for each threshold t≤d. A decreasing-length stack gives the disjoint threshold bands of the predecessors: pop lengths less than d, charge each popped band, then charge the final band to the stack's remaining top or to the left boundary. This works since the current stick thereafter supersedes every popped predecessor for its entire range. For a fixed predecessor ending at y, the new missing run has length max(0,x+t−y−1), so a band cost is the difference of two sums of triangular numbers. Without a predecessor the gap is always x. The final stack assigns the right-boundary gaps, each equal to n−y for that threshold's last stick. Arithmetic is signed 64-bit, including the exact numerator.

For bounded reach, an independent SIMD-friendly evaluation uses one lane per threshold. At site s, let Y be the largest end over all starts up to s. Then s is a feasible start for every t≤Y−s. Remember the most recent feasible site p(t) and count p(t)+1 valid left endpoints for a plot ending at s+t, when s+t≤n. Every such plot is counted once for each achieved t. Lanes accumulate at most 512 values before widening to 64 bits, so signed 32-bit lane values cannot overflow. The special unit-stick branch is the one-threshold gap formula.

Input is streamed in reusable line-aligned blocks, with four independent SIMD parsing ranges and scalar fringes. The AVX-512 path optionally normalizes runs of whitespace with runtime-gated VBMI2. The AVX2 and portable scalar dispatches need neither AVX-512 nor VBMI2. A scalar streaming tokenizer also handles a record larger than the reusable block. The ordinary solver has O(N+M+input bytes) time and O(N+buffer) space; the bounded path uses at most 64 lanes.

## Independent tests and replay

From the problem directory:

    export W=/workspace/shared/stick-replay
    mkdir -p "$W/tmp" "$W/data"
    export TMPDIR="$W/tmp"
    python rework_validation/prior_families.py generate "$W/data"
    python rework_validation/newgen.py "$W/data"
    python rework_validation/lengths.py "$W/data"
    python rework_validation/stacks.py "$W/data"
    CXX='g++ -std=gnu++23 -O2'
    $CXX -static -s stickpurchase_rework.cpp -o "$W/final"
    $CXX -static -s stickpurchase.cpp -o "$W/old"
    $CXX -static -s rework_validation/reference.cpp -o "$W/reference"
    $CXX -static -s -DNUM_EXACT stickpurchase_rework.cpp -o "$W/native"
    $CXX -static -s -DNUM_EXACT -DSP_AVX2 stickpurchase_rework.cpp -o "$W/avx2"
    $CXX -static -s -DNUM_EXACT -DSP_SCALAR stickpurchase_rework.cpp -o "$W/scalar"
    $CXX -DNUM_EXACT -fsanitize=undefined -fno-sanitize-recover=all stickpurchase_rework.cpp -o "$W/ubsan"
    python rework_validation/unit.py "$W/native" "$W/avx2" "$W/scalar" "$W/ubsan"
    for f in "$W"/data/sp-*.in; do
        "$W/reference" <"$f" >"$W/reference.out"
        for e in native avx2 scalar ubsan; do
            "$W/$e" <"$f" >/dev/null 2>"$W/exact.out"
            cmp "$W/reference.out" "$W/exact.out" || exit
        done
    done
    python rework_validation/paired.py 15 "$W/final,$W/old" "$W/data"

The independent small Python test literally intersects every possible purchase with every distinct stick. The large C++ oracle activates sticks in descending length in a balanced ordered tree; an adjacency's lifetime is summed only when that pair is split or the activation completes. This differs from the solver's increasing-start monotone sweep/threshold lanes. The oracle uses 128-bit sums and compares exact numerators, not floating-point tolerances. The old program's 37,000,000-byte fixed buffer is not benchmarked on any file at or above that size.

## Results

GCC 14.2.0, AMD EPYC 9V45, GNU++23 -O2 statically linked, default runtime dispatch or forced AVX2. All numbers are wall-clock medians per fixture, from single-CPU affinity, warm regular-file stdin, output to /dev/null, and shuffled runs including subprocess launch and exit.

| Experiment | Families | Median of medians | Worst median |
| --- | ---: | ---: | ---: |
| Native, paired, 15 runs each | 32 | 14.455 ms | **18.321 ms** |
| Native, standalone replay, 11 runs each | 32 | 13.440 ms | **17.347 ms** |
| Forced AVX2, 9 runs each | 32 | 12.215 ms | 21.673 ms |
| Unchanged old source, paired, 15 runs each | 31 | 27.964 ms | 46.725 ms |

All 32 families have N=M=2,000,000. The native worst was width 65 in both experiments: 20.20× and 21.33× versus the displayed public 0.37 s, a local cross-machine comparison only. The forced AVX2 worst was padded tabs; excluding two nonstandard padding variants, its worst median was 17.337 ms. Exact numerator matches are recorded in exact_numerators.txt for all 32 full families in native, AVX2, scalar, and UBSan builds. All four builds also passed 2,359 literal brute-force cases, all three official samples in LF/CRLF/no-final-newline form, three oversized whitespace tests, and an independently calculated N=2,000,000, M=1 full-span case.

Earlier source archived. Root replay exact GNU++23 -O2 static flags: three official samples, 2,359 literal oracle cases, all 32 full-size exact numerator comparisons in native/forced AVX2, nine timings per family and binary. Worst wall median 19.572 ms; gate includes earlier padded AVX2 measurement.
