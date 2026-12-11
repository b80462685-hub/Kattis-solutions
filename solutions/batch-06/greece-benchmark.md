# greece: local and Kattis statistics

[Problem](https://open.kattis.com/problems/greece) · [Public statistics](https://open.kattis.com/problems/greece/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](greece.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T17:42:50+00:00; verdict/rank observation finished 2026-12-11T17:43:16+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `8c96325131378dc228e69ab203514ff03223cf541a03734002fabb9a28b54010`.
- Test cases reported: 45/45.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.18 s, #2 0.19 s.
- After: #1 0.01 s, #2 0.18 s.
- Speedup vs post-submission #2: 18×.

## Local validation notes, recorded before judging

# A Journey to Greece (greece) — local screen only

Official public statement: https://open.kattis.com/problems/greece; runtime statistics: https://open.kattis.com/problems/greece/statistics. This is a fixed three-way verdict, not a scored or interactive problem. The all-languages snapshot shows #1 C 0.18 s, #2 0.19 s. Prospective baseline is **0.18 s**, the incumbent *fastest*, not #2. No submission and no public result claimed.

**Exact final build:** `./build.sh` (GCC 14.2.0, GNU++23 -g -O2 -static and judge link flags; no native target). Submitted-source candidate `greece.cpp`, SHA-256 `8c96325131378dc228e69ab203514ff03223cf541a03734002fabb9a28b54010`. No special instruction set or regular-file requirement.

**Algorithm.** Pay all visit durations in advance; Athens is a required terminal even if absent from the list. An ordinary feasible itinerary gives a cycle in the terminal shortest-path metric by shortcutting repeat visits. With one taxi, rotate the cycle to its taxi leg and delete it: what remains is a Hamiltonian path on *all* terminals, including Athens (it need not be an endpoint). Conversely, closing any such path by taxi and re-rooting at Athens is feasible. A taxi used between nonterminals cannot improve this optimum: the transit portions on either side of the taxi can be shortened by moving its endpoints to the adjacent required stops. A disconnected required terminal is therefore fatal even with a taxi.

One Dial shortest-path tree rooted in Athens gives exact radial lower bounds, pairwise tree-distance upper bounds, and feasible tours. If these do not decide, integer-bucket Dijkstra waves from the terminals meet halfway. While settling origin s at vertex u and radius d, combine with every relevant already-tentative distance t→u. After settling both waves through radius d, any shortest path of length at most 2d is known: split at its central edge (or vertex); the earlier endpoint's relaxation has reached the opposite endpoint when the latter is settled. A pair with a feasible upper bound no greater than the completed diameter bound, or matching the root triangle lower bound, can never improve. Retire a source when it has no unresolved pair. The final optional Held–Karp table stores shortest closed tour and all subset rooted open-path minima. Combining complementary open branches gives the optimal taxi tour because Athens splits every Hamiltonian path into two rooted branches, one possibly empty.

**Verification.** One official sample; 1,200 seeded small Floyd–Warshall and complete stop-order/taxi-leg oracles; 1,300 additional seeded small graph-state Dijkstra oracles with a literal taxi action from every vertex to every vertex, including varied whitespace and 36 scanner buffer-boundary shifts. All passed. Every output on 53 independent maximum-size fixtures (20,000 vertices, 100,000 edges, 15 visits), including exact-budget boundary families, relabelled sparse strips and clustered dense graphs, was checked against repeated binary-heap Dijkstra plus independent two-layer route DP (tracks whether the taxi has already been used). All passed. Inputs, expected outputs, generator programs and SHA-256 checksums are retained.

**Performance.** AMD EPYC 9V45, CPU 4 affinity. Nine distinct process executions per fixture on regular-file stdin. Per-family raw child CPU (user+sys) and wall samples are in `bench-exact-all.json`; `final-all.log` has the medians. Maximum family median: **14.606 ms CPU, 14.7111 ms wall**, both on the relabelled dumbbell near the no-taxi boundary with expanded whitespace. This is **12.32× CPU, 12.24× wall** against the public 180 ms incumbent; passes 8×, not the preferred 20×. Local timings are not a judged speedup. Other exact strategies tested (independent rows, full SIMD distance sweeps, hub bounds) did not improve the robust maximum.

Replay: `./build.sh; python literal.py; CORE=4 REPS=9 python verify.py small bench`. All 53 exact inputs and expected answers are in `cases/`; to regenerate from scratch in a fresh directory with an empty cases/ (leaving the archived fixtures unchanged), run `python verify.py small gen` (the RNG intentionally shares the small-check stream), then `python tight.py`, followed by `python expanded.py`, using a separately compiled `g++ -O2 -std=gnu++23 oracle.cpp -o oracle`.

Root verified 106 digests and all 53 independent complete outputs using judge flags, ordinary file and five stdin-pipe repeats per case. Worst observed pipe median 16.535 ms on relabel_dumbbell_tight.in, retained for selection.
