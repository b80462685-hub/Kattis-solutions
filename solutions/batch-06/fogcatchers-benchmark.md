# fogcatchers: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fogcatchers) · [Public statistics](https://open.kattis.com/problems/fogcatchers/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fogcatchers.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T18:03:15+00:00; verdict/rank observation finished 2026-12-11T18:03:36+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `5c3b02c0eaf06b4b533a68ba13c5589d297d368dc121b11ed5a26e86b62ce0ec`.
- Test cases reported: 30/30.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 9.
- Before: #1 0.14 s, #2 0.16 s.
- After: #1 0.02 s, #2 0.14 s.
- Speedup vs post-submission #2: 7×.

## Local validation notes, recorded before judging

# Fog Catchers — conditional local reserve; below hard 20× gate

Fresh signed-out [ordinary batch statement](https://open.kattis.com/problems/fogcatchers) and [overall statistics](https://open.kattis.com/problems/fogcatchers/statistics) recorded 2026-12-11 UTC; fastest two displayed times were 0.14 s and 0.16 s. The 8× and 20× local gates are respectively 17.5 and 7 ms. The previous claimed candidate (Toll Roads) failed 8×; this single pivot exceeded 8× on the complete measured suites but **did not clear 20×**. No judging or publishing.

Frozen original source SHA-256: 5c3b02c0eaf06b4b533a68ba13c5589d297d368dc121b11ed5a26e86b62ce0ec. Main reductions are leading-strip restriction for translating nonincreasing-height events, disjoint-lifetime component collapse, and bidirectional time/height bounds that safely eliminate unnecessary queries and writes. The remaining skyline is maintained exactly; see proof.md. Some real speed came from general workload improvements: the original range tree's sparse and tied-day pilots exceeded 24 ms. Rising-height cases that defeated simple per-day updates fell from 28–29 ms to a few milliseconds, but mixed queries still force the full skyline.

## Validation

- Four official samples; 2,930 independent chronological unit-cell games including exhaustive small pairs, same-day ties and overlap. Both production and portable binaries plus the reverse oracle were checked for each; ASan/UBSan ran every 17th.
- 167 additional inputs across **all** six binaries (production, portable, sanitizers, and all three explicitly forced portable skyline backends): block and superblock boundaries, horizontally translated/reflected cases, row permutations, extreme coordinate/date/height motion, 24 independent maximum schedules. No errors. See replay/literal.result and edges.result.
- Full independent oracle expands the *original* rectangles without reductions. It sweeps height downward instead of time forward, applying range minimum of day to compressed spatial cells for every rectangle at this height before querying them. A rectangle is missed iff some covered x has earliest sufficient-height day equal to its own day; strict earlier-day coverage is then absent. This is implemented with separate sqrt decomposition, explicit cells/blocks, comparison sorts, and no production bounds, strip omission or local tree.
- Formal batch: 36 distributions × 3 seeds, each with 1,000 originators × 100 physical fogs, 100,000 per test, including real same-day, medium-width, tiny, large, non-monotone, and sentinel-defeated fallback schedules. Decorated legal token spellings included. 108 inputs, 3,888 exact-output launches, shuffled regular file/real pipe × production/portable × nine repetitions. Every output byte checked. Input/output digests, expected missed counts and all raw outliers retained. No bulk inputs retained.
- Adverse development evidence is retained: v2's indexed conditional-array expression misbehaved in an instrumented build, including on an official sample. The six-element reproducer in replay/conditional-min.cpp and flag transcripts in conditional-evidence.txt isolate the problem. The frozen source uses an explicit unsigned index and two assignments instead, and all final instrumented replays passed. The full oracle also rejected a generated pilot layout outside the input coordinate limit (family 4); original generator and interrupted diagnostics are preserved. The final generator restricts the initial right endpoint and all 108 regenerated cases passed the oracle's legal-input assertions. Pilot timings were not reused for qualification.

## Measurements

GNU++23 -O2 -static -s, GCC 14.2.0, AMD EPYC 9V45, CPU 3. Runtime-gated AVX2 for the production small-block path; PORTABLE plus -fno-tree-vectorize for the independent nonvectorized build. Trials include process startup and captured output; fixture generation, oracle, and correctness check are outside the timed interval. Each duration below is a **maximum of nine-run family medians**. Shared hardware, no inferred judge outcome.

|Route|Child CPU ms|Elapsed ms|0.14 s / elapsed|
|--|--:|--:|--:|
|Production, regular file|10.371|10.5876|13.22×|
|Production, pipe|11.932|12.1469|11.53×|
|Portable, regular file|12.770|12.9573|10.80×|
|Portable, pipe|12.605|15.1717|9.23×|

Largest single elapsed draws were 50.81/59.14 ms production (file/pipe) and 50.23/60.42 ms portable. All adverse statistics are in replay/formal.raw.tsv, not removed; exact per-case medians in formal.table.tsv. No artificial delay or external probe.

## Reproduce from candidate directory

```sh
export TMPDIR="$PWD/replay/tmp" ASAN_OPTIONS=detect_leaks=0
g++ -std=gnu++23 -O2 -static -s fog.cpp -o replay/fog
g++ -std=gnu++23 -O2 -static -s -DPORTABLE -fno-tree-vectorize fog.cpp -o replay/portable
g++ -std=gnu++23 -O1 -g -fsanitize=undefined,address -fno-sanitize-recover=all -no-pie fog.cpp -o replay/asan
g++ -std=gnu++23 -O2 -static -s replay/oracle.cpp -o replay/oracle
for m in 0 1 2; do g++ -std=gnu++23 -O2 -static -s -DPORTABLE -fno-tree-vectorize replay/forced$m.cpp -o replay/forced$m; done
sha256sum -c SOURCE.sha256
python3 replay/literal.py fog oracle portable asan
python3 replay/edges.py
RUN=repeat taskset -c 3 python3 replay/bench.py
diff replay/formal.fixtures.tsv replay/repeat.fixtures.tsv
```

Root verified the frozen source, regenerated 108 hashed maximum schedules and matched all independent outputs via file and stdin pipe with judge-style flags. Conservative gate includes the 15.172 ms portable wall median.
