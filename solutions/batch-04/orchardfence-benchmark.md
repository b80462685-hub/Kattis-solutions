# orchardfence: local and Kattis statistics

[Problem](https://open.kattis.com/problems/orchardfence) · [Public statistics](https://open.kattis.com/problems/orchardfence/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](orchardfence.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T12:32:56+00:00; verdict/rank observation finished 2026-12-11T12:33:16+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `6f99406711eda55fe95fe6c5ce32723743f9572e6157aea85b9ad40827ef02b8`.
- Test cases reported: 22/22.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 4.
- Before: #1 0.44 s, #2 0.45 s.
- After: #1 0.02 s, #2 0.44 s.
- Speedup vs post-submission #2: 22×.

## Local validation notes, recorded before judging

# Orchard Fence: expected perimeter with a uniform error certificate

[Official statement](https://open.kattis.com/problems/orchardfence) · [public runtime statistics](https://open.kattis.com/problems/orchardfence/statistics). Ordinary single-case numeric-output geometry problem. Anonymous CLI snapshot, 2026-12-11 UTC: fastest overall **0.44 s**, next **0.45 s**. Local ratios use **0.44 s**. [Frozen original GNU++23 source](orchardfence.cpp), **2,152 bytes**, SHA-256 **6f99406711eda55fe95fe6c5ce32723743f9572e6157aea85b9ad40827ef02b8**. Proof and independent edge-probability oracle derivation (local proof notes).

**Local screen:** across every timed build, input route and family, largest median whole-process wall **16.2137 ms**, **27.14×** local headroom; maximum median CPU **15.894 ms**. Both clear the 20×/22 ms cutoff. These are local results, not a Kattis timing or rank. No external submission, account use or GitHub push.

The general solver is a **deterministic certified approximation**, not a claim that the real-valued answer is exactly represented. For each of 1,024 directions it computes expected projected width using the exact order-statistic weight formula. An edgewise trigonometric identity gives a uniform relative discretization bound of tan²(π/4096)<5.883×10⁻⁷, even for arbitrarily thin or collinear hulls. With quantization and floating-point allowances the bound stays below **6×10⁻⁷**, against the required **10⁻⁶**. The first sort is updated incrementally; each unordered point pair can change order at most once in the entire angular sweep. k=1,2,3 and k=n use direct formulas.

## Verification

- All **3 official samples** passed in both production and no-vector builds.
- A literal oracle enumerates every nonempty subset of **220 layouts**, computes its hull independently, and aggregates by subset size: **147,230 actual subsets**, **1,414** size-specific expectations, and **2,828 cold candidate checks**. Maximum observed relative discrepancy 5.87954×10⁻⁷. The independent edge oracle differed from this literal enumeration by at most 4.45×10⁻¹⁶ relative.
- Full exact-formula comparison on **320 legal maximum-size inputs**, all with **2,000 centers**, covering 32 layouts and ten k values per layout. For each layout the independent long-double angular sweep examines **3,998,000 directed pairs**, total **127,936,000** pair contributions. It determines the number of possible remaining centers per hull edge by exact integer half-plane tests, consolidates their lengths, and weights them using the exact binomial coefficient formula with 60-decimal-digit arithmetic. It also checks the no-touch and no-overlap premise. Maximum observed relative error **5.882762×10⁻⁷** (square boundary, k=1,999), near the analytic worst-case bound. Cases deliberately include lines aligned with sample axes, nearly aligned and halfway between samples, skinny rectangles, jittered/parallel/collinear lines, regular grids, clusters with distant outliers, circles, alternating shells, curves and independently random orders. Each includes k=1,2,3,4,19,274,1000,1999,2000 and a seeded additional interior k.
- **352 successful ASan+UBSan outputs**: all 320 full fixtures plus 32 rotate/reflect, reorder, CRLF and no-final-newline variants. Only LeakSanitizer disabled for the sandbox. Proof/error audit, explicit expectations and discrepancies are in proof.md, replay/expected.tsv and replay/candidate-errors.tsv.

## Timing

2026-12-11 UTC; AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -static -s. Second build additionally disables tree vectorization. Neither uses native-architecture flags or SIMD intrinsics. Pinned to logical CPU 3. Eleven shuffled repetitions each on file and actual pipe, full process lifetime including startup, parsing and output. All **14,080 outputs** checked; no measured repetitions excluded.

| Build and stdin | Largest family median CPU | Largest family median wall | 0.44 s / wall |
|---|---:|---:|---:|
| GNU++23, file | 15.894 ms | 16.0122 ms | 27.48× |
| GNU++23, pipe | 15.865 ms | 16.2137 ms | 27.14× |
| No auto-vectorization, file | 15.417 ms | 16.2031 ms | 27.16× |
| No auto-vectorization, pipe | 15.429 ms | 15.9609 ms | 27.57× |

Raw measurements and per-family medians: replay/bench_raw.tsv and replay/bench_medians.tsv. The maximum measured wall median was random layout 4, k=1,000, in production pipe mode.

## Replay

From this directory (GNU++23, standard Python):

    export TMPDIR="$PWD/replay/tmp"; mkdir -p "$TMPDIR"
    sha256sum orchard.cpp
    g++ -std=gnu++23 -O2 -static -s orchard.cpp -o replay/prod
    g++ -std=gnu++23 -O2 -static -s -fno-tree-vectorize orchard.cpp -o replay/scalar
    g++ -std=gnu++23 -O2 -static -s replay/coeff.cpp -o replay/coeff
    python replay/literal.py
    python replay/fixtures.py
    python replay/check.py
    taskset -c 3 python replay/bench.py

The existing inputs, full-size reference coefficient vectors and individual expected answers are preserved, so an independent candidate replay does not require regenerating oracles. Smaller displayed judge times could round to zero; they would not verify a numerical ratio.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. All 320 N=2,000 inputs matched the independent exact-probability references within the certified tolerance (maximum relative difference 5.883e-7, against the judge tolerance 1e-6). The root also checked the uniform directional quadrature bound and order-statistic weight derivation. Conservative local wall gate: 16.3 ms against the vetted incumbent of 0.44 s.
