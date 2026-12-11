# rapqueries: local and Kattis statistics

[Problem](https://open.kattis.com/problems/rapqueries) · [Public statistics](https://open.kattis.com/problems/rapqueries/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](rapqueries.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T15:22:39+00:00; verdict/rank observation finished 2026-12-11T15:23:04+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `9df0f0aee54cbd95d759f87d5a733d67fe20d9c496a30d70c778ec15888aff28`.
- Test cases reported: 30/30.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.28 s, #2 0.31 s.
- After: #1 0.03 s, #2 0.28 s.
- Speedup vs post-submission #2: 9.33×.

## Local validation notes, recorded before judging

# Rap Queries: offline screen, 2026-12-11 UTC

**Decision: regular-file screen passes; do not claim a robust all-input-path 20× result. No judge submission or repository change.**

Frozen source: `rapqueries.cpp`, SHA-256 `06a17d79507d1a297a0d032a8e23c5f8c048602e0e8a58e2f1882211b73eeffe`. Binary SHA-256 `beda239f0c71a79f0195006371d7b53bab520552be3c4266dc8c60ff0d7e2d72`. Local GNU++23, g++ 14.2.0, flags `-std=gnu++23 -O2 -static -s`, AMD EPYC 9V45. No architecture-specific compile flag. Prior public snapshot: all-language #1 C++ **0.28 s**. The requested 20× screen is 14.000 ms. This is a comparison with the public *displayed* time, not an actual head-to-head speedup or judge prediction.

- **Regular stdin:** 50 full 200,000-query fixtures, 11 randomized sweeps on CPU 4 (550 measured processes). Worst per-family median child CPU **12.721 ms** and elapsed **12.965 ms** on the mixed-length, alternating-whitespace family `ws_one_each`: **22.01× / 21.60×**.
- **Piped stdin:** 12 hard full fixtures, nine randomized sweeps (108 measured processes). Worst per-family median child CPU **14.441 ms**, elapsed **16.646 ms**, same family: **19.39× / 16.82×**. Wall time includes input delivery using Python subprocess pipes; child CPU excludes Python. No tie-breaking or dropping this result to obtain a 20× claim.
- The previous exact sweep had a **19.313 ms** regular-stdin worst median on 16 fixtures, including **hetero**. Frozen-source results for each old and new family are in `file.log` and raw medians can be recomputed from `file-c4-r11.json`; `pipe.log` and `pipe-c4-r9.json` cover pipes.
- Correctness: one official sample; 600 original literal oracle streams; 720 further mixed-length and palette-heavy literal streams (46,800 queries); four type-width boundaries including frequencies 127/128, 255/256, 32767/32768, and 70001 (272 literal queries). Ten regular-file page-boundary/alignment checks with and without a final newline. The 50 full streams (10,000,000 distinct fixture/query positions, with whitespace variants reusing their underlying queries) had all answers compared byte-for-byte by SHA-256 on every timed run to the independent reversed-string sorting + Mo reference in `../reference.cpp`. Timing used ordinary file input or Python input pipes, an output pipe, and standard child rusage/monotonic clocks.
- New adversaries covered uniform/skewed/clustered palettes, cold palettes mixed with 16–53 hot colors, sparse eligible depths, mixed depths and CRLF/tab/formfeed checks. An early version took 26.788 ms on rare eligible depths; compressed rank bitmaps repaired that pathology. Another version took 16.779 ms on whitespace hot/cold palettes; the frozen version exploits a real heavy color to prune provably dominated light occurrences. See `PROOF.md`.
- Optional subsequent speed experiments are **not** the frozen source and are not credited in these results. The source and test artifacts can be identified with `hashes.txt` and `fixture-sha256.txt`.

## Independent root replay

Root stripped only three trailing spaces on previously blank line 116 before compiling; no code change from frozen 06a17d79…. Reviewed SHA 9df0f0aee54cbd95d759f87d5a733d67fe20d9c496a30d70c778ec15888aff28. Exact official sample, 720 medium literal streams (46,800 queries), 4 counter-width (272 queries), 10 page alignment inputs, all 50 full-size outputs rebuilt with independent reference. Pinned nine-run root medians up to 12.876 ms file and 15.348 ms full pipe wall, earlier more conservative 16.646 ms pipe wall vs .28. Strong reserve after Substring Switcheroo; no POST or push.

Conservative selection uses 19.4 ms, rounding up the largest earlier measured regular-file median, rather than only the recent replay.
