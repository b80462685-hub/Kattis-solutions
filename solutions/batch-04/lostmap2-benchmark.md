# lostmap2: local and Kattis statistics

[Problem](https://open.kattis.com/problems/lostmap2) · [Public statistics](https://open.kattis.com/problems/lostmap2/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](lostmap2.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T12:43:03+00:00; verdict/rank observation finished 2026-12-11T12:43:22+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `84c7492e7fccaf10b3fd1837b5207e5e8b8cfae600496474cffc91e39c6a4ef3`.
- Test cases reported: 9/9.
- Judge runtime: 0.15 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.25 s, #2 0.30 s.
- After: #1 0.15 s, #2 0.25 s.
- Speedup vs post-submission #2: 1.67×.

## Local validation notes, recorded before judging

# Lost Map 2: offline local screen, 2026-12-11 UTC

**Clears 20× on the frozen 77-family suite.** The saved official overall runtime list has a C++ incumbent at **0.25 s**, so the local cutoff is **12.50 ms**. Worst median across both frozen replays is **9.839 ms child CPU (25.41×)** or **10.973 ms elapsed (22.78×)**. This is not a judge result, measured runner-up ratio, or universal performance bound.

| Input path, 11 randomized sweeps each | Worst family median CPU | Worst family median wall |
| --- | ---: | ---: |
| Regular file | 9.741 ms, res2053 | 9.810 ms, res2053 |
| Input pipe | 9.839 ms, res2053 | 10.973 ms, irregular whitespace |

All 77 fixtures use the maximum text length 400,000; fragment lengths range from 11 up to the maximum 399,999. All outputs were byte-for-byte identical to independent arbitrary-precision shift-bitset answers in all 1,694 measured processes. Coverage includes sparse/dense randomness, disjoint colors, single-anchor fragments, planted matches, periodic known supports with damaged anchors, small and large residue periods, spatial clusters, incompatible single-color supports, multiple moduli, irrational-rotation bands, disconnected arcs, and a three-band intersection. The final corpus includes seven disconnected-arc/three-band fixtures beyond the initial 70. Ordinary and mixed-whitespace/CRLF cases and pipe/file input paths were exercised.

Two official samples, 3,510 exhaustive three-symbol short map pairs, and 1,500 random mixed small/medium pairs passed independent literal enumeration. A forced-transform build was checked on every 41st case of both series and three complete maximum-text inputs. Fourteen separate full inputs passed undefined-behavior/bounds sanitizer checks. See `oracle-final.log`. Early versions took around 0.30–0.33 s on some structured positive-match families, demonstrating why random-only screens would have been misleading. The exact transform remains available for hard unseen inputs, which can run slower than this benchmark gate.

Frozen `lostmap2.cpp` SHA-256 `84c7492e7fccaf10b3fd1837b5207e5e8b8cfae600496474cffc91e39c6a4ef3`. Binary SHA-256 `bbc4e60b6795bd52add95f9c76ecb070cdad20e77ed5a71fa710d1f2ee9125cf`. GNU g++ 14.2.0, flags `-std=gnu++23 -O2 -static -s`, no target-specific flag. AMD EPYC 9V45, CPU 4; child rusage and monotonic wall timings; output pipe in both modes. Raw timings, fixture hash manifest and proof accompany this file. No submission, publication or GitHub change.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. All 77 maximum-text independent answers matched in both file and pipe modes (154 checks). Root reviewed the integer support certificates and exact transform bound. Conservative local wall gate: 11.0 ms against the vetted incumbent of 0.25 s; the exact transform fallback can run slower on other legal inputs.
