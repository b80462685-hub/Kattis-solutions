# redoks: local and Kattis statistics

[Problem](https://open.kattis.com/problems/redoks) · [Public statistics](https://open.kattis.com/problems/redoks/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](redoks.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T14:42:52+00:00; verdict/rank observation finished 2026-12-11T14:43:23+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a02d44175b7b6be580c58727320aab3bc72f2eb0dfa75680f804f13e1f95b1a6`.
- Test cases reported: 13/13.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.23 s, #2 0.25 s.
- After: #1 0.02 s, #2 0.23 s.
- Speedup vs post-submission #2: 11.5×.

## Local validation notes, recorded before judging

# Redoks | offline screen

Exact source: `redoks_final.cpp`, SHA-256 `a02d44175b7b6be580c58727320aab3bc72f2eb0dfa75680f804f13e1f95b1a6`.

Fresh public all-language runtime #1 **0.23 s**, #2 **0.25 s**, Dec 11 UTC (signed-out CLI snapshots; see comparator.log). This is an ordinary single-batch problem. No credentials, submissions or repository writes. It is not a judge result.

Two separate pinned-core full replays on AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 static judge-style build. For each of 160 complete legal maximum cases, execution mode and transport, nine shuffled rounds measured wall and child CPU including startup. Real pipes carry the input bytes from the Python parent. Output was captured and compared exactly on every run. Entries below are maxima across fixtures of per-fixture medians, in milliseconds, not a pooled median or fastest run.

| Core | Build | Input | Child CPU | Wall |
|---|---|---|---:|---:|
| 7 | regular | file | 9.683 | 9.938 |
| 7 | regular | pipe | 9.174 | 10.073 |
| 7 | portable | file | 10.514 | 10.805 |
| 7 | portable | pipe | 10.082 | 10.916 |
| 4 | regular | file | 9.626 | 9.967 |
| 4 | regular | pipe | 9.616 | 10.635 |
| 4 | portable | file | 10.288 | 10.456 |
| 4 | portable | pipe | 10.373 | 11.167 |

Conservative local margin: **230 / 11.167 = 20.60×**, across both cores, both transports, both builds. Local timing does not imply a judge rank; only Kattis's displayed, nonzero times would be decisive. No adaptive superlinear fallback exists. The limiting measured case is `35-3` on CPU4 through a real pipe in the portable build (uniform opposite far sectors and constant initial digits). This data just clears the preferred 20× gate, not by a large margin.

Algorithm: the cyclic quadratic potential of the entire array recovers each pre-update sum from the difference after a single no-push range increment. Padded quaternary sectors allow exact byte/halfword bins, with packed cyclic read offsets. See PROOF.md and VALIDATION.md. The portable build excludes the x86 intrinsic path, using GNU fixed-width vector operations plus endian-checked number decoding; no AVX or architecture-specific target is required for it. It was executed on x86-64, not a claimed ARM hardware benchmark. 11,520 final timed processes: two cores × 160 cases × 2 builds × 2 transports × 9 repetitions.

`raw-cpu{4,7}.tsv` records all rounds by case, executable and transport, `bench{4,7}.log` the medians; each field is CPU/wall milliseconds. `fixtures.sha256` records all 320 exact file digests. The proof, generators, independent oracles, exact source and replay instructions are archived together.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root verified fixture hashes and matched all 160 independent maximum workload answers (16 million replies). Conservative local wall gate 11.2 ms versus vetted overall 0.23 s, including the slowest portable pipe family across two cores.
