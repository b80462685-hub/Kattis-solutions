# studentcounsel: local and Kattis statistics

[Problem](https://open.kattis.com/problems/studentcounsel) · [Public statistics](https://open.kattis.com/problems/studentcounsel/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](studentcounsel.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T16:23:18+00:00; verdict/rank observation finished 2026-12-11T16:23:53+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `8f44f73545ab826a5bec6fbe9d305298125f1d3329b4977645572a8f9291ac41`.
- Test cases reported: 33/33.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.22 s, #2 0.23 s.
- After: #1 0.02 s, #2 0.22 s.
- Speedup vs post-submission #2: 11×.

## Local validation notes, recorded before judging

# Student Counsel: conditional reserve, below 20× robust gate

Frozen original `schedule.cpp`, SHA-256 `8f44f73545ab826a5bec6fbe9d305298125f1d3329b4977645572a8f9291ac41`. Ordinary constructive batch. Signed-out [statement](https://open.kattis.com/problems/studentcounsel) and [overall statistics](https://open.kattis.com/problems/studentcounsel/statistics) archived. At the 2026-12-11 ~15:43 UTC refresh the all-language table showed **0.22 s / 0.23 s**, both C++. Use 0.22 s for offline screening. No submission, rank, speed-win, or publication claim.

**Result.** With the ordinary packed reader, production cleared 20× on worst local median *child CPU* (9.935 ms; 22.14×); **not on launch-to-completion wall** (14.826 ms; 14.84×). Across the three builds / both transports worst wall was **17.8887 ms, 12.30×**. Retain as a reserve; do not stage it as a 20× candidate. Transport is material: one legal input uniquely requires at least 600,000 intervals / 12,000,014 output bytes with standard compact decimal formatting. This cannot generally be fixed just by choosing fewer intervals.

## Algorithm and validation

The exact one-person optimum is min(a,b,(a+b−c)/2), where a,b are the available lengths and c their intersection length. Partition common time at one chronological cutoff, then trim each person's exclusive allocation to the optimum. The cutoff is located by a linear two-pointer scan with sparse prefix bookmarks. No global sort, numeric approximation, or guessing of witnesses. Full derivation and the 400,000-per-person output bound are in proof.md.

* Both official sample witnesses independently validated, as were our distinct constructions. Optimal durations per friend: 6 and 49.5 minutes.
* 2,481 small interval pairs: all 31×31 nonempty support-set pairs over five unit minutes, plus seeded random cases, with positive affine lifts including coordinates near 1e9. Literal DP enumerates attainable pairs of assigned half-minute durations, choosing A/B/unused independently at each half minute. It also checks every produced interval and global disjointness. Doubled per-person optimum checksum 16,257,537; production, portable, unpacked, pattern-init, ASan/UBSan all pass.
* 77 full stress files, 68 with both N=M=200,000, six with one column at 200,000 and just one opposing interval, three multiscale island cases. Total 29,066,675 input availability intervals / 554,597,513 bytes. Includes nested, identical, strictly disjoint, touching, interleaved, mixed, irregular signed/zero-padded whitespace, every cap regime, both role orientations, and four inputs attaining exactly 400,000 output intervals for one person. Including a separate holdout of 32 files. The independent referee explicitly sorts all endpoints, tallies exclusive/shared capacities, binary-searches the achievable one-person duration in tenths using two individual deficit inequalities combined into a shared-capacity check, and verifies interval format, cardinality, exact containment, pairwise disjointness, equal duration, and optimality. 31,609,835 witness rows across 77 outputs per build. All five builds match in exact bytes; hashes/objective/counts in replay/answers.tsv.
* 72 parser-specific mixed-width cases per build with page-aligned ends, no trailing delimiter, a token longer than the 256 KiB streaming buffer, mixed whitespace/plus/zero padding, and true pipes chunked as narrowly as a single byte. Four builds agree with file and independent witness validation.

## Complete-executable measurements

GNU++23 GCC 14.2.0 -O2 -static -s, AMD EPYC 9V45, CPU 1. Production packed parsing uses scalar unsigned word arithmetic and explicit little-endian loads; anti-vectorization build adds -fno-tree-vectorize; additionally test conservative character-at-a-time build with -DSCALAR -fno-tree-vectorize. Real file and Python-subprocess OS pipe input; stdout captured via pipe for both. Wall includes launch, transfers, output capture, process exit. SHA-256 of every output checked after the timed interval. 11 seeded shuffled repetitions per input/build/transport, **5,082 timed launches**. Per-condition highest fixture medians:

| Build / input | CPU ms | Wall ms | 220 ms / wall |
|---|---:|---:|---:|
| Production / file | 9.9350 | 13.7918 | 15.95× |
| Production / pipe | 9.3940 | 14.8260 | 14.84× |
| Anti-vectorized / file | 9.8050 | 12.5132 | 17.58× |
| Anti-vectorized / pipe | 8.9860 | 14.6766 | 14.99× |
| Unpacked / file | 13.2370 | 17.2112 | 12.78× |
| Unpacked / pipe | 11.3580 | 17.8887 | 12.30× |

Independent algorithm ablation with identical input parser, constructor and output writer: sorting endpoint events to locate overlap/threshold instead of merging increased median CPU from 7.859 to 54.821 ms on cross_2, 8.229 to 54.249 ms on rand_0, and 9.192 to 54.381 ms on the forced 12 MB output required_2 (7 repetitions on CPU 6). No claim about any competitor's algorithm.

## Reproduce

From this directory set TMPDIR=$PWD/replay/tmp (create it if needed). Losslessly compressed stress fixtures are pinned by SHA. `python3 replay/pack.py verify` validates without unpacking; `python3 replay/pack.py restore` restores the full 555 MB working set, and `python3 replay/pack.py pack` reclaims space after verifying both representations. Alternatively generate from replay/boards.py then replay/holdout.py, verify against the exact manifest. Compile replay/verify.cpp and schedule.cpp using g++ -std=gnu++23 -O2 -static -s to replay/verify and replay/prod. Baseline flags above for replay/portable and replay/unpacked, -ftrivial-auto-var-init=pattern for replay/pattern. Use -std=gnu++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie -no-pie for replay/san. Run:

    BUILDS='prod portable unpacked san pattern' python3 replay/full.py
    BUILDS='prod portable unpacked san pattern' python3 replay/small.py
    BUILDS='prod portable unpacked san' python3 replay/parser.py
    taskset -c 1 python3 replay/bench.py
    taskset -c 6 python3 replay/ablate.py

Earlier releases and adverse benchmark data are retained (in particular, whole-pipe accumulation's slowdown in replay/pipe3.tsv). The 77-file forced, holdout and irregular-format cases are all included in the final gate rather than filtering down to favorable CPU or input conditions.
