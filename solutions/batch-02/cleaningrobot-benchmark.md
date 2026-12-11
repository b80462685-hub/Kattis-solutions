# cleaningrobot: local and Kattis statistics

[Problem](https://open.kattis.com/problems/cleaningrobot) · [Public statistics](https://open.kattis.com/problems/cleaningrobot/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](cleaningrobot.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T22:32:55+00:00; verdict/rank observation finished 2026-12-10T22:33:35+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `6230a42c3e8b9a7702d4f7bc2c0d9af88570da01a453e9f7328df0047f945d05`.
- Test cases reported: 24/24.
- Judge runtime: 0.10 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.53 s, #2 0.59 s.
- After: #1 0.10 s, #2 0.53 s.
- Speedup vs post-submission #2: 5.3×.

## Local validation notes, recorded before judging

# Cleaning Robot: offline speed candidate (2026-12-10 UTC)
Public [statement](https://open.kattis.com/problems/cleaningrobot) and [all-language runtime list](https://open.kattis.com/problems/cleaningrobot/statistics) checked via official GET: #1 0.53 s (Theodore Pan, 2023-05-08), incumbent #2 0.59 s (Jason Yuen, 2021-08-14). A new #1 needs a displayed ≤0.17 s for at least 3× against current #1. No judge submission made.

A bottom-right DP computes the maximum obstacle-free square size for each northwest anchor once. Any solution must visit the unique anchor at the leftmost free cell in the first nonempty row: there is no free cell above or to its left in that row. For fixed k, AVX2 (or scalar fallback) extracts a bitset of legal anchors. Flood fill processes whole horizontal runs, destructive range clearing, and word-level neighbor scans; it records each reachable run expanded horizontally by k−1. Coverage is a vertical length-k OR over those expanded runs. Prefix/suffix OR sweeps within consecutive k-row blocks verify coverage in O(nm/64) word operations after the flood. For k=1, the reachable count suffices. Feasibility is monotone: a smaller square can follow the translated original anchor paths, and its subpositions within any reachable large square cover that square. Any size is bounded by the minimum length of any maximal horizontal or vertical free run, often reducing binary search to a single feasibility test.

The official sample passed. An independent exhaustive legal-placement-graph oracle checked every nonempty 3×3 free-cell pattern (511) and 1,000 seeded randomized cases, transposed or wide (60–143 columns) in some runs, with arbitrary obstruction sets. Reproduce `python3 cleaning_verify.py ./cleaningrobot`; add `generate` to create the full-size stress inputs before invoking bench.py.

AMD EPYC 9V45, GCC 14.2.0, `g++ -O2 -std=c++17` (portable target dispatch without -march=native), fresh process and file input/output to /dev/null, seven runs per family. In full-dimension stress, median wall / max wall (milliseconds): one corner obstruction 22.8/26.3, dense block 30.6/38.1, near-million-cell interior block 32.7/41.2, pinch 21.4/23.1, 999,999 random obstacles 44.1/46.8, 3×1,666,666 skew 26.3/40.0, stripes 37.2/43.5, complete wall 21.2/22.9, multiblock 34.5/69.5. These provide headroom but are not matched against the judge hardware or hidden inputs.
