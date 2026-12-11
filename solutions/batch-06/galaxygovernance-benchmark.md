# galaxygovernance: local and Kattis statistics

[Problem](https://open.kattis.com/problems/galaxygovernance) · [Public statistics](https://open.kattis.com/problems/galaxygovernance/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](galaxygovernance.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T19:13:18+00:00; verdict/rank observation finished 2026-12-11T19:13:43+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f18d37ddcb8c52e0d5746f195121755c42da4ffeb2cbdffa8acfafec2c168946`.
- Test cases reported: 33/33.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.18 s, #2 0.19 s.
- After: #1 0.03 s, #2 0.18 s.
- Speedup vs post-submission #2: 6×.

## Local validation notes, recorded before judging

# Galaxy Governance: local screening only

Public fastest displayed C++ runtime in statistics.html: 0.18 s; next entry 0.19 s. No Kattis submission and no verified judge speedup.

## Algorithm
Every induced sub-DAG has a sink, whose undirected degree in that subgraph is at most k by the promised indegree bound. Enqueue all vertices of degree <=k, then enqueue every remaining vertex the first time its live degree falls to k. The sink argument ensures this deletes all vertices. In reverse removal order, at most k adjacent vertices have colors already. The least excluded positive color is therefore at most k+1, and is distinct across every edge. Adjacency is stored as compact offset ranges. For small k the forbidden set is a machine word; otherwise a vertex-stamped mark array is used. Even the latter scans at most one more than the number of already-colored neighbors. Total O(n+m) time and storage. Trivial no-edge and k=n-1 shortcuts are valid.

## Reproduction
Source SHA-256: 2c705c1bdcca77a3765440004b44b0cf7e385c3f54e6de6cffd5c3f15618bf65. Original implementation; GCC 14.2.0, AMD EPYC 9V45. Compile: TMPDIR="$PWD/tmp" g++ -g -O2 -std=gnu++23 -static -s -o main main.cpp. Source also at galaxygovernance.cpp. No compiler target flags required; SSSE3 number-pair decoding has a runtime-gated scalar fallback.

Generate: python gen.py; python gen_more.py. Test: python verify.py small; python verify.py large. Verify fixture hashes with sha256sum -c fixtures.sha256. Literal output oracle checks the length of the coloring, color bounds, and inequality on each input edge (valid color vectors are not unique). Two official samples; 146 exhaustive graph/k checks (all labeled graphs through four vertices with k computed by a brute induced-subset enumeration and also maximum permitted k); 2,400 seeded randomized DAGs, permuted labels and edges, arbitrary whitespace/unterminated final line, tested on both pipe and regular files across the suite; 19 full-size stress families. Inputs use official limits n<=200000,m<=500000.

Timing: CORE=2 RUNS=15 python bench.py for randomized order, 1 warmup + 15 runs per family, solver CPU via wait4 and overall wall via monotonic clock. CPU2. Control: python bench_pipe.py (7 runs, writer pinned to CPU3, wall includes producer startup and scheduling). Times in milliseconds:

|Family|regular CPU|regular wall|pipe solver CPU|pipe pipeline wall|
|---|---:|---:|---:|---:|
|all_distinct|1.384|1.516|1.618|3.039|
|balanced_local|12.243|12.360|13.339|15.863|
|balanced_random|12.324|12.514|13.476|16.998|
|balanced_spine|11.914|12.053|12.332|15.013|
|cliques|10.078|10.257|10.460|13.159|
|deg1_path|8.311|8.471|8.390|10.490|
|deg1_tree|6.642|6.758|6.911|8.839|
|deg2_band|14.481|14.622|13.958|16.019|
|deg2_random|10.147|10.297|10.595|13.372|
|deg3_band|15.000|15.156|15.270|17.881|
|deg3_grouped|10.943|11.091|11.782|14.529|
|deg3_pathpower|13.109|13.280|14.233|16.850|
|deg3_random|12.462|12.572|13.634|16.599|
|deg3_whitespace|13.138|13.280|14.425|17.138|
|deg50_dense|9.967|10.111|10.102|12.605|
|empty|0.617|0.734|0.722|1.995|
|large_cliques|9.345|9.497|9.346|11.880|
|multi_hub|9.975|10.133|10.267|12.359|
|regular5|9.895|10.035|10.638|13.288|

Worst regular-file family (shuffled degree-3 band): CPU 15.000 ms, wall 15.156 ms, or 12.00x CPU and 11.88x wall against displayed public 0.18 s. Worst pipe: solver CPU 15.270 ms and full pipeline wall 17.881 ms, 11.79x and 10.07x respectively. Above 8x local floor, below 20x target; leaderboard/local comparisons are only screening proxies, not judge measurements. Raw samples are in final.json and final-pipe.json.

Root preserved the exact original, removed one trailing blank before judging (new SHA-256 `f18d37ddcb8c52e0d5746f195121755c42da4ffeb2cbdffa8acfafec2c168946`), rebuilt with judge flags, and verified all 19 maximum legal coloring witnesses in both transports.
