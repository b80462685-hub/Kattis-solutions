# indianajones: local and Kattis statistics

[Problem](https://open.kattis.com/problems/indianajones) · [Public statistics](https://open.kattis.com/problems/indianajones/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](indianajones.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T19:33:21+00:00; verdict/rank observation finished 2026-12-11T19:33:41+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `679549682edcf39b02aeafd94ca95c47efde35b954381f72db4e2be6154f2955`.
- Test cases reported: 23/23.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 7.
- Before: #1 0.25 s, #2 0.60 s.
- After: #1 0.02 s, #2 0.25 s.
- Speedup vs post-submission #2: 12.5×.

## Local validation notes, recorded before judging

# Indiana Jones: reserve, not a 20× screen
Offline experiment only; no Kattis submission or competition runtime, rank, speedup, or acceptance is claimed. Official public overall snapshot (2026-12-11): 0.25 s first, 0.60 s second. Comparison below divides 250 ms, the existing first-place runtime, by our local times. Hardware, judge files, language overhead and timer resolution may differ substantially.

Source: indianajones.cpp SHA-256 679549682edcf39b02aeafd94ca95c47efde35b954381f72db4e2be6154f2955. Flags: g++ -g -O2 -std=gnu++23 -static -s, Debian GCC 14.2.0, AMD EPYC 9V45. Runtime dispatch is optional AVX2 ASCII parsing only, with a portable integer decoder on the POSIX judge platform; IJ_PLAIN forces that decoder. No architecture-specific compilation flag. No online-solution source used.

## Timings: worst per-file median across 60 independently checked ten-case files
| Binary and transport | Runs after 1 warmup | Max CPU ms | Max end-to-end wall ms | Public/local wall |
| --- | ---: | ---: | ---: | ---: |
| main, regular input and regular output | 11 | 20.520 | 20.6329 | 12.12× |
| main, real input and output pipes | 11 | 20.899 | 25.5171 | 9.80× |
| forced scalar, regular/regular | 7 | 23.755 | 23.8506 | 10.48× |
| forced scalar, pipe/pipe | 7 | 23.742 | 25.4649 | 9.82× |
| main, regular input to /dev/null | 7 | 20.287 | 20.415 | 12.25× |
| main, pipe input to /dev/null | 7 | 20.189 | 21.265 | 11.76× |

Pinned CPU 8. Times include a new process, child I/O, and (where used) same-core parent feeding/draining both pipes; no pre-expanded test representation was passed to the child. Regular file mode uses warmed inputs and actual regular output, not fsync. Output count checked during timed trials; output contents checked independently before timing. Each raw JSON contains all runs in milliseconds and per-file medians. File and pipe CPU/wall maxima can come from different families. No claim these are upper bounds for every input. Both main file CPU/wall peaks were almostunique; pipe CPU was almostunique, pipe wall jump3. Baseline comparisons use seven-run CPU medians as wall time varies with scheduling: same parser/output with conventional CSR Kahn takes 22.044 vs 10.268 ms on a shuffled chain (perm, regular), but 17.237 vs 20.520 ms on almostunique and 16.067 vs 19.120 on jump3. The specialization is not a universal improvement. The control was slower on 43/60 file child CPU medians and 38/60 pipe child CPU medians. This is a reserve, not a preferred candidate.

## Algorithm and why the shortcuts are sound
Any unique order must have a precedence edge between consecutive elements, since otherwise swapping those neighbors still respects every edge. Conversely a directed spanning path forces a unique order unless some input edge is backward. One source and sink and n-1 edges guarantee a unique incoming/outgoing arc except at those endpoints; the graph is a path plus cycles. Trace the path from both ends and compare its length to n. With n arcs there is one repeated tail and one repeated head. If they share an arc, remove just one copy and use the same path test, checking the discarded arc against the path. Endpoint sums use unsigned modular arithmetic (the code only extracts differences bounded by n).

With more hints try a forced-neighbor matching from all nonsink tails to all nonsource heads. A unique topological order would give a perfect matching; if a row has only one choice its pair is forced. A completed matching forms a path from source to sink plus cycles. If the path spans, test all remaining hints for direction. If matching stalls or is inconsistent we make no inference and fall back to testing the entire graph. Parallel copies are counted as edges where needed; redundant copies may stall but cannot manufacture a spanning solution. Optional shortcut deletes an alternate hint only when two retained primary edges explicitly witness its precedence. Numeric monotonicity certificates and functional exponent-free path tracing avoid larger work in common cases. After non-uniqueness is guaranteed by multiple sources/sinks, cycle detection either contracts functional chains (a whole nonbranching directed cycle is detected in this pass) or peels edges whose endpoints lack incoming or outgoing arcs. The latter is bounded to 12 shrinking rounds with complete Kahn fallback. Any heuristic affects dispatch only, not the set of allowable orders. Worst-case O(n+h) time and space under statement bounds; parser lookup is finite and shared.

## Correctness evidence
- Exact official sample; 4,165 exhaustive labeled simple digraphs through n=4 plus 5,700 random graph/multigraph cases through n=8, checked by literal permissible permutations (9,865 total).
- 12,000 independent medium cases against separate iterative three-color DFS, reverse finish order, and adjacent-edge existence: 2,290 unique, 3,831 missing, 5,879 cyclic.
- 60 files each containing ten large cases, in total 48,007,950 vertices and 59,739,440 hints (600 graphs: 290 unique, 180 missing, 130 cyclic). Max per file 1,000,000 vertices, 1,000,000 hints, 11,888,963 input bytes, and 5,888,950 output bytes. Not all families hit both bounds. All exact answer bytes matched the independent DFS implementation for dispatched, scalar, and undefined-behavior-checked builds.
- 60 additional reverse/relabel/order/whitespace transformations with order/status transformed independently and all outputs equal for those three binaries. 56 explicit parser/chunk/page/leading-zero controls through each binary using both mapped file and pipe. All 60 original input digests independently regenerated by the supplied generator recipes.
- No hidden tests or judge performance were accessed. Source and bundled independent references, fixtures, raw evidence and hashes are frozen together.

## Replay
From the extracted directory: mkdir -p tmp; sha256sum -c files.sha256; ./build.sh; python3 literal.py; python3 medium.py; python3 parser.py; python3 check.py main plain checked; python3 metamorph.py; python3 check-gen.py; python3 baseline.py. Run (cd fixtures; sha256sum -c ../fixtures.sha256) for all fixture files. For timing run CORE=8 RUNS=11 python3 realbench.py main file (then pipe); for plain or baseline use RUNS=7; for /dev/null use bench.py. Change CORE to a CPU permitted by your machine. Rebuilding static artifacts may differ on other toolchains.

Root verified archived fixture and source hashes and all 60 independent ten-case outputs in both transports with the judge-style build. Conservative timing includes both-pipe wall.
