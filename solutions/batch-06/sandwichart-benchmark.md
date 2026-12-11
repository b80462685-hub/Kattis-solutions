# sandwichart: local and Kattis statistics

[Problem](https://open.kattis.com/problems/sandwichart) · [Public statistics](https://open.kattis.com/problems/sandwichart/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](sandwichart.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T18:24:03+00:00; verdict/rank observation finished 2026-12-11T18:24:34+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `57b94df6753587c0971111d593c40547720ab758852b79b1e6e34bf3907bc5e6`.
- Test cases reported: 51/51.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.18 s, #2 0.18 s.
- After: #1 0.02 s, #2 0.18 s.
- Speedup vs post-submission #2: 9×.

## Local validation notes, recorded before judging

# Sandwich Art — conditional reserve only

**Offline, never submitted by this lane.** Fresh unsigned overall #1/#2 **0.18/0.18 s** (snapshot Dec 11 2026 18:06 UTC; statistics.html). Original selected GNU++23 source is **packed.cpp**, SHA-256 **57b94df6753587c0971111d593c40547720ab758852b79b1e6e34bf3907bc5e6**. Older pilot.cpp and endpoint-contraction experiment sandwich.cpp are preserved separately, not the selected source. See shortlist.md and proof.md.

Production worst per-family medians over all three final phases: **10.028 ms CPU / 10.2892 ms wall on file, 15.488 ms CPU / 20.0815 ms wall on a real stdin pipe**. At the displayed .18 s this is **17.49× file / 8.96× pipe**, not 20×. The hardest pipe median is the randomly relabeled late disconnected-chain family 4.0, not a tiny early exit. The plain scalar decimal parser (same graph algorithm, no ISA extensions either way) had 12.7055/19.032 ms worst file/pipe wall medians (14.17×/9.46×). Production worst individual walls were 48.5714/34.523 ms; local medians are not judged runtimes. This is only a possible 8×-screen reserve, not a verified win or a hard 20× selection.

**Independent verification.** 3 official samples, 3,000 exhaustive-subset cases (743 yes, 2,257 no), 231 of those through the selected ASan+UBSan binary. 40 different hard inputs near the 1M-token cap; another 12 inputs *exactly* at 1M. SCC oracle with explicit input legality validation and independently predicted answers. Ingredient IDs are shuffled over the full allowed range. The portfolio covers permuted positive/negative paths, broad fanout, a branching tree, unrelated dependencies, cycles, one huge genre, 249,997/499,993 tiny genre lists, competing overlapping genres, size just below/equal to forced closures, late-outside targets, cuts from unreachable tails, shuffled arcs and full-width shuffled labels. Final fallback is always the same general algorithm; no optimistic assumption that the graph has path structure. Six further long-whitespace/no-final-newline cases (up to 8,889,417 bytes, also exercising dynamic growth on pipe) matched on both transports for the selected, scalar and sanitizer builds. Initial standalone LeakSanitizer could not run under ptrace, recorded in replay/lsan-environment-error.log; ASan+UBSan were rerun successfully with leak detection disabled. No sanitizer findings on corrected runs (no source change was needed for the launcher error).

**Replays:** 40 inputs × two parsers × two transports × five replicates = 800 timed selected-family runs; 12 exact-cap inputs × two parsers × two transports × seven = 336. Final eight-input paired round added 160 selected-source launches across both transports and two separately pinned cores. All **1,296** of these answers matched. Across original, contraction, and selected bytes including the comparative runs there are 3,720 timed answers. Builds are GCC 14.2.0, -std=gnu++23 -O2 -static -s (no -march=native). AMD EPYC 9V45. File is seekable, pipe is fed actual bytes from the parent on the same pinned CPU as the child, wall including process startup and feeding; CPU is child user+sys. Shared-host disruptions are retained, not censored.

**Why keep packed:** In the same shuffled comparison on cores 0 and 3, packed was faster at all 32 hard (fixture,transport,core) medians: median 1.47× vs original linked adjacency, 1.58× vs selective endpoint contraction. The latter can need a full general pass after a very late branch; some earlier medians in that series reached 71.059/72.768 ms file/pipe. The first solver's adverse series even reached 107.6411/57.1619 ms during strong host variation. No comparison of those adverse phases alone was used to select the packed version.

Reproduce from this directory (scripts overwrite their own generated reports; copy the directory first to preserve frozen measurements):

    sha256sum -c SOURCE.sha256 && sha256sum -c VARIANTS.sha256
    sh replay/build.sh
    cd replay
    export TMPDIR="$PWD" ASAN_OPTIONS=detect_leaks=0
    taskset -c 1 python3 packedcheck.py
    taskset -c 1 python3 packedfull.py
    taskset -c 1 python3 packedEdge.py
    taskset -c 4 python3 extra.py
    python3 paired.py
    python3 report.py

For the earlier adverse runs, use full.py on core 2, v2full.py on core 4, and adversarial.py on core 3. All input SHA-256/expected answers and raw timings appear in the corresponding *.fixtures.tsv and *.raw.tsv files. All full fixture files are regenerated serially and released; none are retained. No credentials, judges, submissions or publication were involved.

Root verified the frozen source, regenerated 52 maximum and boundary fixtures with matching input digests, freshly built the independent SCC reference, and matched every answer via both file and stdin pipe with judge-style flags.
