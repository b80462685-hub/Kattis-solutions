# spiesvsspies: local and Kattis statistics

[Problem](https://open.kattis.com/problems/spiesvsspies) · [Public statistics](https://open.kattis.com/problems/spiesvsspies/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](spiesvsspies.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T17:13:15+00:00; verdict/rank observation finished 2026-12-11T17:13:42+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a052ff6d52b8e88ca532067c9a731ee0542b9aa6de7131212e22bed84aa04124`.
- Test cases reported: 29/29.
- Judge runtime: 0.07 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.30 s, #2 0.44 s.
- After: #1 0.07 s, #2 0.30 s.
- Speedup vs post-submission #2: 4.29×.

## Local validation notes, recorded before judging

# Spies vs Spies: local screen (2026-12-11 UTC)

**Reserve, not a judge result.** The [official all-language runtime table](https://open.kattis.com/problems/spiesvsspies/statistics) in the saved snapshot shows **0.30 / 0.44 / 0.58 s**. Its runtime selector points to the exact `toplist_runtime_0` section. The [statement](https://open.kattis.com/problems/spiesvsspies) is an ordinary batch problem with no score leaderboard or interaction. Nothing was submitted, published, or pushed by this lane.

**Frozen original source:** `spiesvsspies.cpp`, SHA-256 `a052ff6d52b8e88ca532067c9a731ee0542b9aa6de7131212e22bed84aa04124`. Build with `./build.sh`; GNU g++ 14.2.0, GNU++23 `-g -O2 -static` and judge-style link options. No native-only compiler flags. The x86 paths dispatch by CPU capabilities; the same geometry solver also runs with scalar input conversion.

## Why the rays take linear time

Stable radix-sort the point IDs by x, then stable-sort that sequence by y. In the resulting stream equal-y runs are in x order. Appending the same stream into equal-x buckets places each vertical line in y order. For every nonsingleton line store its contiguous bucket, the remaining interval [L,R), and the bucket position of each resident spy. An eliminated spy stays in the opposite-axis bucket as a marked hole.

A live positive-direction query at bucket position k inspects k+1,…,R−1 and sets R=k+1. A negative query inspects k−1,…,L and sets L=k. This enumerates in the required distance order. A marked hole emits nothing, so each spy is eliminated once. A live actor is always inside the current interval; an earlier same-axis trim would have killed it. Both endpoints therefore move only inward. Across all commands, at most 2N positions are inspected (N per axis), including holes. Time O(N+M+2^16) plus reading/writing; memory O(N+M+2^16). No balanced-tree erasures or perpendicular neighbor repairs are needed.

## Verification

- 2 official samples. Python literal model scans the entire live set and filters by perpendicular displacement and a positive dot product, then sorts by scalar distance: 2,541 cases against both the candidate and an independent two-ordered-set C++ oracle. Forced scalar and AVX2-only routes also passed 281 literal cases each.
- 81 separate full/boundary fixtures, 79 with N=M=300,000; all compared byte-for-byte to the independent C++ ordered-set oracle. Coverage includes rows/columns, complete and sparse grids, bands, singleton and paired groups, random layouts, rectangles of many sizes, skewed degree distributions, mixed and repeated rays, and large signed labels. Ten maximum fixtures ALSO have independently constructed closed-form outputs: single-spy-at-a-time peels, disjoint pairs, and zero-hit permutations.
- 80 streams checked all 4,397,412 parsed data fields on each of three configurations against independently computed Python hashes. Includes signed extremes, decimal boundaries, irregular tabs and spaces, CRLF/no final newline, plus signs, and padded tokens. ASan+UBSan checked 281 literal cases and 4 full/boundary cases; LeakSanitizer disabled because ptrace blocks its operation in this environment.
- Deterministic fixtures: `python generate.py && python planted.py && python extras.py` after `g++ -std=gnu++23 -O2 oracle.cpp -o oracle`. Final exact bytes are hashed in `CASES.SHA256`.

## Timings: worst medians across all 81 families

EPYC 9V45; pinned newly launched processes, full input/output and exact comparison each run. CPU is candidate user+system from wait4; wall is from launch to reap. The separate `cat` producer and Python pipe reader are outside candidate CPU but can affect wall. Single files are not concatenated into artificial batches. Each transport's worst CPU family and worst wall family may differ.

| Exact source configuration | CPU ms | Wall ms | Repeats | Core |
|---|---:|---:|---:|---:|
| Native, regular input/output | 15.808 | 17.2126 | 7 | 6 |
| Native, cat pipe input / regular output | 15.598 | 18.5814 | 7 | 8 |
| Native, both pipes | 14.264 | 17.7731 | 7 | 8 |
| Forced scalar, regular | 18.467 | 18.6892 | 5 | 6 |
| Forced AVX2-only, regular | 17.743 | 17.9298 | 5 | 8 |

Conservative native wall ratio against displayed incumbent: 300/18.5814 = **16.15×**. Forced-scalar wall ratio: **16.05×**. These are local proxies, not evidence of leaderboard position, and they miss the preferred robust 20× screen. The additional adversarial rectangle/skew families are included, not discarded. Development timers or earlier 65-family partials are superseded by `frozen.*.json`.

Reproduce on an otherwise available core: `CORE=6 REPS=7 PIPE=0 OUT=redo.json python bench.py`. Use `PIPE=1` or `2` for transports. Add `-DFORCE_BASE` or `-DFORCE_AVX2` to the exact build command to test those fallback paths; set `EXE` for the resulting binary. For literal checks: `ITERS=2500 python verify.py`. `parser_probe.cpp` wraps the frozen source; compile it three times as `parser_native`, `parser_base`, and `parser_avx2` with the corresponding switches, then run `python parser_test.py`.

Root verified the frozen case hashes and all 81 separate complete exact-reference outputs on the judge-style build with both file and stdin pipe input. Forced scalar wall is retained in the gate.
