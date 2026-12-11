# connectedcaves: local and Kattis statistics

[Problem](https://open.kattis.com/problems/connectedcaves) · [Public statistics](https://open.kattis.com/problems/connectedcaves/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](connectedcaves.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T16:53:31+00:00; verdict/rank observation finished 2026-12-11T16:54:02+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a1b9a2e0d27c72fc5e7fd3f9b7bc83deafbd0895899956b8003a9fee6111d50b`.
- Test cases reported: 23/23.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.26 s, #2 0.27 s.
- After: #1 0.02 s, #2 0.26 s.
- Speedup vs post-submission #2: 13×.

## Local validation notes, recorded before judging

# Connected Caves: offline screen

Public positive fastest runtime: 0.26 s, C++, from statistics.html. This is a local screening comparison only. No Kattis submission and no external push.

## Algorithm
All tunnels lead strictly deeper, so the input is a DAG; stopping is allowed at any cave. Let F[u] be the maximum net profit from u including its own gemstones. Then F[u] = v[u] + max(0, max over tunnels u→w of F[w]-cost(u,w)). Process sinks first, sending each candidate continuation to its predecessor and retaining a maximizing next cave. A predecessor becomes ready when its remaining outgoing-arc count reaches zero. If all arcs increase in numeric label, descending labels already give this order. The zero option models stopping, including at the starting cave, and any ties selected remain optimal. The route follows the stored next cave from 1. Its value is correctly bounded even with 20,000 maximal values (at most 200,000,000). Packed signed 64-bit candidate comparisons put gain in the high bits and next cave in the low 15 bits; an extension tied with stopping is still valid. Parallel arcs are harmless. Runtime O(N+E), working space O(N+E) per case.

The implementation stores reverse adjacency in contiguous arrays. Runtime dispatch uses AVX2/BMI/BMI2 integer decoding where supported; SSE4.1 and plain scalar parsers remain available. No architecture-specific compile flags are required. The executable also accepts ordinary pipes without requiring mmap. IDs are formatted once and the path written directly into a per-case buffer.

## Verification and reproduction
Source SHA-256: a1b9a2e0d27c72fc5e7fd3f9b7bc83deafbd0895899956b8003a9fee6111d50b. Original source at main.cpp and connectedcaves.cpp. AMD EPYC 9V45, GCC 14.2.0. Compile: TMPDIR="$PWD/tmp" g++ -g -O2 -std=gnu++23 -static -s main.cpp -o main. Defining CAVES_SCALAR or CAVES_SSE_ONLY forces alternative parsers on this system. Reference code and deterministic fixtures are independent of solver internals.

Run python gen.py; python gen_more.py; python more_spines.py; sha256sum -c fixtures.sha256. Run python verify.py small; python verify.py big; python parser_checks.py. Set BINARY=./scalar or BINARY=./sse to select the corresponding build.

The small oracle literally enumerates routes and stopping positions: 6,210 systematic reachable DAG / label permutation / binary value / uniform cost variants, plus 4,200 seeded random cases, including zero profit, all-zero values, ties, losses, and repeated tunnels. The one official sample input has three cases. Across the systematic and random suite 3,633 optima equal the initial cave value.

Full-size oracles compute optimal profit by forward incoming-edge DP in the unpermuted construction order, before scrambling labels and edges. An independent checker verifies every printed ID, route length, source, adjacency, score including minimum tunnel cost for duplicate endpoints, and equality to the independent optimum. Twelve full files each contain 10 cases of 20,000 caves and 100,000 arcs, totaling 120 maximum cases. An additional 10-case singleton control is included. The two forced 20,000-cave optimal-path cases use distinct arcs; the parallel-passage case is supplementary. 144 separate separator/zero-padding/page/buffer fixtures were also run both as files and as pipes (288 executions). The entire suite passed on the dispatch, SSE-only, and scalar binaries.

## Local timing
Regular files: CORE=8 RUNS=15 python bench.py main; one warmup, randomized order, 15 runs. Alternative builds: 5 runs after warmup. Pipe control: python pipebench.py main: 7 runs after warmup, solver pinned 8 and cat sender pinned 7. Wall for pipe includes both process launches and sender scheduling. All times ms; full records in final.json, pipe.json, sse.json, scalar.json.

|Family|main CPU|main wall|pipe CPU|pipe wall|SSE CPU|scalar CPU|
|---|---:|---:|---:|---:|---:|---:|
|band|9.634|9.721|11.356|15.557|12.612|24.056|
|forced_spine|11.782|11.917|14.739|18.925|15.711|26.195|
|four_spines|10.563|10.654|12.260|15.866|13.292|25.462|
|hub|8.159|8.284|10.201|14.279|13.247|21.356|
|layer_ties|9.731|9.829|11.933|16.958|12.063|22.900|
|odd_whitespace|9.792|9.926|11.948|16.094|15.017|23.199|
|ordered_grouped|7.854|7.985|9.533|13.015|11.005|15.564|
|ordered_widest|9.078|9.198|10.957|17.248|12.615|14.192|
|parallel|10.402|10.522|12.076|15.495|13.390|24.294|
|random|9.631|9.734|11.218|15.715|13.438|22.421|
|singleton|0.507|0.601|0.553|1.819|0.655|0.445|
|weighted_spine|11.606|11.733|13.486|17.160|18.249|26.687|
|wide_spacing|10.149|10.272|12.768|19.298|14.841|23.652|

Worst regular-file family: forced_spine, 11.782 ms CPU / 11.917 ms wall = 22.07x / 21.82x vs 0.26 s. Pipe solver CPU 14.739 ms (17.64x), end-to-end pipe wall max 19.298 ms (13.47x). Scalar file CPU/wall maxima 26.687/26.884 ms (9.74x/9.67x); SSE-only 18.249/18.483 ms (14.25x/14.07x). Thus regular-file dispatch meets 20x, whereas the portable scalar build and pipe transport do not. All measured routes exceed the 8x floor; nothing establishes judge ranking or runtime.

Root verified fixture hashes and checked all 130 exact optimal witness routes with judge flags in both file and pipe modes. The 26.884 ms measured scalar result is included in the conservative gate.
