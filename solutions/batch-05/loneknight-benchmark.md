# loneknight: local and Kattis statistics

[Problem](https://open.kattis.com/problems/loneknight) · [Public statistics](https://open.kattis.com/problems/loneknight/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](loneknight.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T16:12:51+00:00; verdict/rank observation finished 2026-12-11T16:13:10+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `e1d85e8fa89d409642c7f3edd23c3d665a3c8c69328342b73c61650eab4d1b9e`.
- Test cases reported: 14/14.
- Judge runtime: 0.00 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.15 s, #2 0.17 s.
- After: #1 0.00 s, #2 0.15 s.

## Local validation notes, recorded before judging

# Lone Knight: offline screening record, 2026-12-11 UTC

**Status: freeze for independent review, not a judge result.** Source `knight.cpp`, SHA-256 `e1d85e8fa89d409642c7f3edd23c3d665a3c8c69328342b73c61650eab4d1b9e`, 15,227 bytes. No submission, rank, speed win, account access or external write. No deliberate delay or display-floor probe.

Official signed-out [statement](https://open.kattis.com/problems/loneknight) and [overall statistics](https://open.kattis.com/problems/loneknight/statistics) were saved at approximately 13:56 UTC as statement.html/statistics.html. Ordinary fixed-answer batch, no interaction or scoring. First two displayed all-language times at capture: **0.15 s** and **0.17 s**, both C++. The denominator for the offline comparison is the stronger 0.15 s incumbent, not 0.17 s. Different hardware, judge data and centisecond display resolution make local comparisons only screening evidence.

## Verified answer coverage

- Both published samples: 16 queries.
- Every pair of blocked-coordinate subsets in a two-axis closed five-cell square, with all distinct unblocked endpoint pairs; also 340 open geometric boards with a second wider guard band. In total 1,276 nonempty query files / 391,200 decisions, 449,486 explicit physical cells plus 922,814 at the larger margin. Knight-move BFS uses no coordinate shortening or colored graph factoring. Both release builds pass, with ASan+UBSan on every 13th file and all selected parser trials (including a 65,537-character zero padding).
- 65,248 pairs of arbitrary two-color multigraphs, including loops, nondeterminism, odd monochrome cycles, paths, cycles, and partial involutions. The generic referee explicitly builds and labels their Cartesian product. 12,865,384 checked query decisions, 1,674,643 graph-product states, 10,201,480 enumerated product edge pairs; ordinary and ASan+UBSan executions both pass. These are additional abstract-graph tests, not extra official inputs.
- 492 checked maximal files, all with n=q=1000, legal unique rook squares, distinct safe query endpoints and bounded integer coordinates (independently checked by replay/verify_inputs.py). Includes duplicates on individual axes, full free stretches, regular two-lane corridors, bounded corridors with clustered/periodic/single defects, matching graph families, split components, randomized multiscale boxes, edge-of-range endpoints, initially immobile residue aliases and eight CRLF/zero-padded variants. 148 families added *after* freezing final algorithm/thresholds. The independent maximal oracle explicitly labels board cells via the four predecessor knight moves and two-row frontier DSU; it uses wider 8–11-cell free runs with a separate mapping near each interval end, replays at 12–15 cells every seventh file and on both samples, and checks original-coordinate isolated states. It shares the proved residue shortening fact, not the synchronized reachability algorithm. 492,016 decisions including samples; 319,802 YES. First cutoff processed 2,359,766,474 explicit cells; wider reruns processed 292,076,034. Production, portable, ASan/UBSan and bulk-disabled executables all agreed. Full inputs span 36,008–132,112 bytes.
- An earlier discarded iteration wrongly merged two otherwise immobile physical squares having the same clipped coordinates. The raw geometric tests exposed it. Final code tests isolated initial endpoints before *any* quotient/component shortcut. Other earlier code and exploratory timing are not production candidates.

## Complete-executable timings

GCC 14.2.0, GNU++23 -O2 -static -s, AMD EPYC 9V45, CPU 7. The second release build additionally disables compiler loop/SLP vectorization (-fno-tree-vectorize), no ISA-specific implementation. Every input in four conditions, 11 randomized interleaved repetitions; **21,648 total result-checked timed launches**. Metrics are the highest per-fixture median in each condition; wall is subprocess launch-to-completion and CPU is user+system child CPU.

| Build and input | Worst CPU median | Worst wall median | 150 ms / wall |
|---|---:|---:|---:|
| GCC, file | 6.472 ms | 6.5740 ms | 22.82× |
| GCC, real pipe | 6.709 ms | 6.8804 ms | 21.80× |
| Forced portable, file | 6.442 ms | 6.5730 ms | 22.82× |
| Forced portable, real pipe | 6.402 ms | 6.5613 ms | 22.86× |

Worst GCC family was post-freeze holdout `boundp103_boundtwo`; worst forced-portable family was post-freeze holdout `wild123_wild195`. Worst wall medians restricted to the four CRLF or four padded fixtures were 5.0949 or 5.1328 ms respectively. The 21.80× number is across these measured workloads, not a uniform guarantee on legal inputs. A sub-centisecond result could display 0.00; no numeric ratio can then be established by the displayed times.

## What helps and what does not

The baseline is our own same-source implementation disabling folding, strip doubling and sparse junctions, while retaining the exact axis reduction and alternating path/cycle formula. A separate controlled nine-repetition file/pipe ablation (same flags, same parser) found the open regular corridor family `two_two` dropped from 27.648 to 0.851 ms median CPU on a real pipe (32.49×), `ends_two` from 26.257 to 1.160 ms (22.64×), and the concentrated mixed defect family `boundx45_boundx45` from 10.014 to 1.722 ms (5.82×). The shortcuts also cost some (~0.1–0.15 ms on several easy families). This ablation is not the incumbent implementation and does not establish a judge speedup.

Early versions needed up to roughly a thousand axis reductions; the strip method and sparse branching handle these geometries directly. An eager per-component sparse pass regressed on scattered components, prompting aggregate work accounting. The preceding 344-file version measured 7.7069 ms worst wall (19.46×), and a no-strip probe also exceeded 7.7 ms. The final implementation defers expensive junction enumeration and uses a simpler numeric parser. Proof in proof.md. Reproduction instructions in replay/README.md; all original samples, corpus, outputs, source, full raw timing tables, median summaries and manifests accompany it.
