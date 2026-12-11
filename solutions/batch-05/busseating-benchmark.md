# busseating: local and Kattis statistics

[Problem](https://open.kattis.com/problems/busseating) · [Public statistics](https://open.kattis.com/problems/busseating/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](busseating.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T13:33:04+00:00; verdict/rank observation finished 2026-12-11T13:33:27+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `d047ae32cf998965e2e8794b7d8a4bf773a92cee514e855c4b95f8a7cced5762`.
- Test cases reported: 34/34.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 9.
- Before: #1 0.21 s, #2 0.26 s.
- After: #1 0.01 s, #2 0.21 s.
- Speedup vs post-submission #2: 21×.

## Local validation notes, recorded before judging

# Bus Seating: exact, at most 18 occupancy levels to inspect

[Official statement](https://open.kattis.com/problems/busseating) · [official public runtime statistics](https://open.kattis.com/problems/busseating/statistics). Ordinary single-batch output. Anonymous CLI snapshot 2026-12-11 UTC recorded **0.21 s** fastest overall and **0.26 s** next. We use 0.21 s for all margins. [Frozen original GNU++23 source](busseating.cpp), 3,946 bytes, SHA-256 **d047ae32cf998965e2e8794b7d8a4bf773a92cee514e855c4b95f8a7cced5762**. Proof and independent reference description (local proof notes).

**Local screen:** across every timed build, input mode and fixture, worst median whole-process wall **8.6961 ms** (**24.15×** local headroom); worst median CPU **8.338 ms**. Both clear the 20×/10.5 ms gate. No judge submission, judge timing, rank claim, push or credential use.

A person who chooses a row at occupancy q over the global minimum a must satisfy 2^(q−a)≤C/(C−n+1)≤n. Even after seating them, all row loads therefore occupy an interval of width at most 18, independently of the 200,000-seat capacity. The solver searches only the lower levels of the favorite, uses word-mask predecessor/successor searches to choose the closest row within a level, and compares dyadic utilities and row-ID tie breaks with one exact 64-bit key. Maintaining each level's extrema particularly helps highly one-sided preferences.

## Correctness checks

- Both official samples checked against the frozen production, no-auto-vectorization and sanitized builds, and the independent positional reference.
- **272,816** literal cases, **2,261,683** individual choices. Python scans all nonfull rows and compares scaled integers without the occupancy-gap lemma. Includes every preference word of length min(7,nk) for 1≤n,k≤4 across several tested C values (hence all shorter prefixes too), 4,500 random cases spanning bitmap boundaries, and high-occupancy/wraparound tests. To avoid a process launch per tiny case, the harness embeds the exact frozen loop and resets data between cases. Another **700 standalone** random inputs use the unmodified binary, variable whitespace and missing terminal newline.
- **246 full fixtures**, all with **m=200,000**; **239 distinct input byte streams** (some small-n distributions coincide). The independent branch-and-bound oracle is a single segment tree on positional intervals; it never uses the 18-gap result, buckets, bitsets or packed key. The 49.2 million expected assignments are stored in replay/expected; input/output SHA-256, parameters and filenames are in replay/expected.tsv. Families include destination sweeps, dense/sparse preferences, strongly skewed endpoints and small bands, two and four clusters, almost-full buses, random preferences, holes at word boundaries, strict dominance C=2n−1 and equality C=2n−2, large n around each summary-index boundary, near-billion C, and huge k.
- **492** ASan+UBSan maximum-size comparisons (original and whitespace modified, with equivalent large-C changes on a subset). Leak checking alone disabled in this sandbox. Every output byte checked. Inputs have independently verified bounds for n,k,m,C and every requested row.

## Timing

2026-12-11 UTC, AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -static -s. Second portable build additionally used -fno-tree-vectorize; no native ISA flags or intrinsics. Pinned to logical CPU 7. Eleven shuffled runs for each fixture × build × regular-file or actual pipe stdin, **10,824** verified cold processes. Reported wall includes launch, reading stdin, computing, formatting and copying up to 200,000 output row IDs through a pipe, and waiting for process completion. Answer comparison is outside timed wall. Raw runs and per-family medians: replay/bench_raw.tsv and replay/bench_medians.tsv. No high measurements discarded.

| Build and stdin | Largest family median CPU | Largest family median wall | 0.21 s / wall |
|---|---:|---:|---:|
| GNU++23, file | 8.338 ms | 8.6141 ms | 24.38× |
| GNU++23, pipe | 8.097 ms | 8.6961 ms | 24.15× |
| No auto-vectorization, file | 8.023 ms | 8.2338 ms | 25.51× |
| No auto-vectorization, pipe | 7.974 ms | 8.6370 ms | 24.31× |

All four worst wall medians were on right2-3067 (200,000 favorites sampled from the two rightmost rows, n=3067, C=n). A separate 11-run, answer-checked ablation on ten inputs recorded the initial non-extrema occupancy bitmap versus the final version: **20.5353→5.2118 ms** on left-2000, **18.8795→5.9369 ms** on narrow-8192-2, and **18.2953→8.4237 ms** on right2-3067. The positional reference took 91.4334, 112.6535 and 103.4040 ms on those three; that comparison also includes its simpler scanf/printf I/O. See replay/ablation.tsv (initial bitmap, positional reference, frozen solver).

## Replay

From this directory (GNU++23, Python standard library):

    export TMPDIR="$PWD/replay/tmp"; mkdir -p "$TMPDIR"
    sha256sum bus.cpp
    g++ -std=gnu++23 -O2 -static -s bus.cpp -o replay/prod
    g++ -std=gnu++23 -O2 -static -s -fno-tree-vectorize bus.cpp -o replay/scalar
    g++ -std=gnu++23 -O2 -static -s replay/tree.cpp -o replay/tree
    python replay/literal.py bus.cpp prod
    python replay/full.py prod scalar
    taskset -c 7 python replay/bench.py
    g++ -std=gnu++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie -no-pie bus.cpp -o replay/san
    python replay/sanitary.py

The already archived inputs can be regenerated with replay/pilot.py (also builds timings using the archived replay/try executable), replay/narrow.py, replay/wide.py and replay/tail.py. These generators use fixed seeds. Their product is local stress testing, not any inference about private judge tests.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. All 246 maximum-arrival independent input and output digests matched, covering 49.2 million row choices. Conservative local wall gate 8.7 ms against the vetted incumbent of 0.21 s; worker timing included both input modes and a no-vectorization build.
