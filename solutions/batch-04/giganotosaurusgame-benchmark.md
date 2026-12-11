# giganotosaurusgame: local and Kattis statistics

[Problem](https://open.kattis.com/problems/giganotosaurusgame) · [Public statistics](https://open.kattis.com/problems/giganotosaurusgame/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](giganotosaurusgame.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T09:03:53+00:00; verdict/rank observation finished 2026-12-11T09:04:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `ec4da720306e9af64a373819d3d1725d995f0cae04ce8ee1fcb56cbeae0e9f69`.
- Test cases reported: 107/107.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.31 s, #2 0.33 s.
- After: #1 0.01 s, #2 0.31 s.
- Speedup vs post-submission #2: 31×.

## Local validation notes, recorded before judging

# Giganotosaurus Game: local solution and verification

In zero-based coordinates, after exactly `t` moves of which `j` were jumps, the dinosaur is at `i=t+j(j+1)/2`: every move advances one, and jump number k advances an additional k. Let D(t,j) count living paths ending there. Out-of-range positions and obstacles are false in the mask. Initially D(0,0)=1 and D(0,j>0)=0. A path reaching an empty in-range cell has a unique last move, giving D(t,j)=D(t-1,j)+D(t-1,j-1) there, and zero otherwise. The j=0 column is the unobstructed walking prefix. A feasible j obeys j(j+3)/2<n because t≥j.

From a state at i one can win by walking precisely when i=n−1, or by jumping precisely when n−j−2≤i≤n−1. These are distinct final moves even when both exit. The algorithm sums each eligible transition; no outside state is extended. For j=0 the same formula is handled directly. Reduction modulo 1,000,000,007 commutes with the recurrence and the sum. The two addends to any vector update are nonnegative and below P, hence their sum is less than INT_MAX. The winning-transition sum fits signed 64 bits.

Compute 16 adjacent jump columns at a time in increasing t. A four-lane vector is the current values in four adjacent columns; a cross-vector shuffle makes the previous time step's immediate-left neighbours. The left boundary of each 16-column group is the preceding group's saved final column from t−1. Bit streams of empty cells begin at offset j(j+1)/2 per column. Fetching 32 successive bits per lane once per 32 iterations makes mask testing a shift rather than a gather. Zero padding after position n−1 handles the unused ends of columns. Store only the time suffix needed to sum winning transitions. Starting this store at cut≤max(1,n−T(last lane)−j−W−1), rounded down where positive, includes every feasible winning source with t≥1; excluded t≤0 is impossible for j≥1. For W=16, last≤445, so the 8500 time slots and 10000 extra mask bits cover all offsets, even for unused lanes: T(j+15)−T(j)=15j+120. Complexity O(n√n) arithmetic and O(n) words (W fixed). Uses GNU vector language operations, not optional CPU instructions or processor-specific flags.

## Independent checks
- Four samples extracted from the official statement.
- Independent Python literal forward game recursion (terminal won/lost): every map up to n=10 (1,023 inputs) and 400 seeded arbitrary n≤699 maps.
- Separate scalar backward position/jump reference, starting from all outside positions equal to one, verified 109 additional near-threshold lengths and 11 full-size maps of length 100,000. Each large map was also checked in three further legal whitespace layouts.
- Full-size maps: empty, completely blocked beyond start, alternating, blocked tail, density 1% and 20%, single middle cactus, long runs, triangular blockers, a staircase with one path, and an irregular repeating pattern.
- Public snapshot: ordinary problem, all-language fastest 0.31 s (C++), 2026-12-11. No authenticated operations, submission, judged runtime or leaderboard claim.
- Judge-style build: `TMPDIR=$PWD/build g++ -g -O2 -std=gnu++23 -static -s -x c++ -DONLINE_JUDGE giganotosaurusgame.cpp -o build/fast`. Reference: same build replacing source with `reference.cpp` and output with `build/ref`. GCC 14.2.0, AMD EPYC 9V45. Run `python replay.py gen check bench` and `python extra_checks.py` from this directory. The .ans fixtures were computed by the independent backward DP.
- Initial 7-launch per-family worst median 12.830 ms CPU / 13.117 ms wall (see build/initial.log). Larger-metric local headroom 0.31/0.013117=23.63×; local numbers are not judge results.

## Recommended faster source (24-column edition)

`giganotosaurusgame_fast.cpp`: SHA-256 `ec4da720306e9af64a373819d3d1725d995f0cae04ce8ee1fcb56cbeae0e9f69`. This is the same proof with W=24; explicitly unrolling the six packed-vector groups makes it easier for GCC to keep their state in registers. For j≤445, T(j+23)−T(j)=23j+276≤10511; allowing the j+W+1 terminal band, up to 31 alignment bits, and 32 future bits leaves ample room in the 12288 padding/tail. No target attribute, ISA probe, or nonbaseline compile flag necessary. The portably compiled binary does not require AVX2. The original 16-column source is retained offline as `giganotosaurusgame_w16.cpp` with SHA-256 `3b250dcfb932feb23b87620ca67cc68b669a37a6fca74fdae5095fe49211393d`.

Compile with the same judge-style flags to `build/fast24`. Verify with `python extra_fast24.py` and `taskset -c 6 python replay_fast24.py check bench` (select another available logical core as needed). For scalar-reference fixture regeneration run `for f in fixtures/*.in; do build/ref <"$f" >"${f%.in}.ans"; done`. The 24-column version matched four official samples, 1,423 independent small worlds, 154 near-threshold/tiling-length worlds, and 11 full-size worlds in four whitespace layouts apiece. A separate undefined-behavior/bounds-instrumented build matched all 11 full outputs. The empty full-size map's 21,467,606 is also confirmed by summing binomials: j contributes C(U,j)+C(U+1,j+1)−C(L,j+1), U=n−1−T(j), L=max(j,U−j−1), for each U≥j.

13 pinned whole-process launches per full-size family: worst median 9.291 ms CPU / 9.399 ms wall; 32.98× local using the slower metric vs public #1's 0.31 s. See `build/fast24.log`. This is local screening, not a Kattis result.

## Independent pre-submission replay (2026-12-11 UTC)

The exact 24-column judge-style GNU++23 static build reproduced four samples, 1,423 literal small-game oracles, 154 triangular/tile-boundary maps, and all 11 maximum-size outputs plus three whitespace variants each. The 13-run pinned worst wall median was 8.701 ms. The gate uses 9.4 ms, rounding up the prior more conservative 9.399 ms, against the 0.31 s public leader. The comparison is local only and does not establish a judge time.
