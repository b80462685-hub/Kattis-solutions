# fairandsquare: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fairandsquare) · [Public statistics](https://open.kattis.com/problems/fairandsquare/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fairandsquare.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T13:43:25+00:00; verdict/rank observation finished 2026-12-11T13:44:01+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `c7abbbec50a60954ca7cdae98f985532d73a39c148d2db06af52fd9d84f709f0`.
- Test cases reported: 67/67.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.22 s, #2 0.24 s.
- After: #1 0.01 s, #2 0.22 s.
- Speedup vs post-submission #2: 22×.

## Local validation notes, recorded before judging

# Fair and Square: offline performance and correctness

**Preferred 20× local gate passed, including real pipes.** The fresh anonymous all-languages board is 0.22 s, 0.24 s, 0.25 s. Compare to 0.22 s before submission. No Kattis submission, verdict, rank, verified speedup or GitHub push. A rounded 0.00 judge time would not establish a numeric win.

| Path | Worst family median, process CPU ms | Worst family median, wall ms | 220 ms / slower median |
|---|---:|---:|---:|
| Default regular file | 5.410 (late-divisor-12) | 5.509 (late-divisor-12) | 39.93× |
| Default real pipe | 6.781 (both-gcd-trap-6) | 9.496 (both-gcd-trap-6) | 23.17× |
| Forced scalar regular file | 5.228 (late-divisor-12) | 5.317 (both-gcd-trap-6) | 41.38× |
| Forced scalar real pipe | 6.011 (late-divisor-12) | 8.581 (both-gcd-trap-10) | 25.64× |

These are the final 39-family replay results. Keep a conservative **10.61 ms gate (20.74×)**: an earlier 29-family forced-scalar real-pipe replay reached 10.608 ms wall on late-divisor-6. This is measured headroom, not a proof of maximum runtime over all grids.

Run December 11, 2026 UTC, AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -pipe -static -s. Default needs only baseline x86-64 SSE2 digit masking; `-DSCALAR_ROWS` uses portable integer byte packing instead. Program includes a growable read fallback. Reader on CPU 2. File: 13 timed launches per fixture after one discarded warm-up, warm page cache. Real pipe: 9 timed launches per fixture after warm-up; cat on CPU 0; wall includes the feeder, reader CPU does not. Outputs checked every time.

## Exact algorithm

Each horizontal occupied run in the input is covered by complete horizontal k-intervals, so a valid side k divides the gcd of their lengths, and k² divides the total occupied area. These filters are necessary, not sufficient. Try remaining sides in decreasing order.

To verify k, write Bᵣ for the row’s occupied-column mask and Fᵣ for all columns newly covered by squares whose top is r. Immediately before covering row r, the still-active columns are Bᵣ₋₁ minus Fᵣ₋ₖ: those squares have just completed k rows. Reject any active cell not present in Bᵣ. Every remaining occupied cell must start a new square *now*, so Fᵣ is forced. Accept that row exactly when each run in Fᵣ has length divisible by k: then it splits uniquely into full k-intervals. Keep F in a k-row circular buffer. A zero sentinel row at the bottom rejects overhang. Induction proves both necessity and sufficiency, independent of disconnected pieces, holes and differently aligned squares.

For an unchanged row Fᵣ=Fᵣ₋ₖ, already validated; the circular slot need not be touched. For changed rows, with A=Bᵣ₋₁, B=Bᵣ and old F=Fᵣ₋ₖ, reject (A & ~B) & ~F; otherwise the new slot is F xor A xor B. The 8-bit run table joins boundary-spanning runs and tests internal runs by their gcd. It does not approximate.

## Independent correctness

- All four official samples.
- 9,790 small end-to-end matches against a literal backtracking exact-cover oracle that enumerates every geometrically legal k-square: all 8,190 nonempty 3×4 and 4×3 boards plus 1,600 additional random/structured boards.
- All 39 larger/shape fixtures matched an independent full reference. It fixes horizontal block-start columns for each original occupied run, then checks whether the vertical run lengths of each such start column are divisible by k. This does not reuse the candidate solver’s square-expiration recurrence.
- 37 full 2,500×2,500 inputs plus 1×2,500 and 2,500×1. Adversarial families include late shifts with many area-compatible divisors, dense offset dominoes, staggered opening rows, late damage, whitespace and 10 middle/late traps where **both** horizontal and vertical run gcds are k yet the correct answer is 1.

| Fixture | Answer | Default file CPU / wall median ms | Default pipe CPU / wall median ms |
|---|---:|---:|---:|
| both-gcd-trap-10 | 1 | 3.940 / 4.058 | 5.873 / 8.657 |
| both-gcd-trap-12 | 1 | 3.486 / 3.575 | 5.298 / 8.052 |
| both-gcd-trap-120 | 1 | 0.783 / 0.838 | 2.301 / 5.018 |
| both-gcd-trap-15 | 1 | 2.876 / 2.936 | 4.547 / 7.570 |
| both-gcd-trap-24 | 1 | 2.110 / 2.188 | 3.831 / 6.733 |
| both-gcd-trap-30 | 1 | 2.346 / 2.412 | 4.012 / 6.916 |
| both-gcd-trap-4 | 1 | 3.815 / 3.888 | 5.667 / 8.371 |
| both-gcd-trap-6 | 1 | 4.795 / 4.860 | 6.781 / 9.496 |
| both-gcd-trap-60 | 1 | 1.231 / 1.477 | 2.693 / 5.497 |
| both-gcd-trap-8 | 1 | 3.945 / 4.024 | 5.577 / 8.356 |
| checkerboard | 1 | 0.309 / 0.353 | 1.971 / 4.665 |
| last-defect | 1 | 0.866 / 0.921 | 2.282 / 5.041 |
| last-two-blocks | 2 | 0.754 / 0.875 | 2.217 / 4.958 |
| late-counterexample | 1 | 0.726 / 0.821 | 2.206 / 4.978 |
| late-dense-mismatch | 1 | 1.280 / 1.349 | 2.796 / 5.374 |
| late-divisor-12 | 1 | 5.410 / 5.509 | 6.195 / 9.112 |
| late-divisor-120 | 1 | 0.892 / 0.964 | 1.772 / 4.583 |
| late-divisor-24 | 1 | 2.911 / 2.983 | 4.141 / 6.913 |
| late-divisor-240 | 1 | 0.744 / 0.795 | 1.829 / 4.585 |
| late-divisor-36 | 1 | 1.974 / 2.110 | 3.223 / 6.032 |
| late-divisor-420 | 1 | 0.740 / 0.793 | 1.901 / 4.575 |
| late-divisor-6 | 1 | 4.952 / 5.041 | 5.920 / 8.770 |
| late-divisor-60 | 1 | 1.263 / 1.321 | 2.556 / 5.156 |
| late-many-divisors | 1 | 0.816 / 0.868 | 1.998 / 4.868 |
| single-corner | 1 | 0.713 / 0.775 | 1.618 / 4.232 |
| solid | 2500 | 0.812 / 0.863 | 1.815 / 4.194 |
| staggered-16 | 16 | 0.788 / 0.834 | 1.528 / 3.659 |
| staggered-2 | 2 | 1.340 / 1.405 | 2.056 / 4.370 |
| staggered-3 | 3 | 1.144 / 1.211 | 1.855 / 4.351 |
| staggered-30 | 30 | 0.743 / 0.856 | 1.749 / 4.576 |
| staggered-5 | 5 | 0.963 / 1.024 | 1.943 / 4.734 |
| staggered-8 | 8 | 0.861 / 0.944 | 2.169 / 5.106 |
| tall-line | 1 | 0.336 / 0.385 | 0.404 / 1.703 |
| tiled-channels-18 | 18 | 1.911 / 2.050 | 3.155 / 6.043 |
| tiled-channels-2 | 2 | 3.175 / 3.293 | 4.038 / 6.798 |
| tiled-channels-42 | 42 | 1.130 / 1.250 | 2.327 / 4.952 |
| tiled-channels-60 | 60 | 0.954 / 1.032 | 1.693 / 3.875 |
| tiled-channels-7 | 7 | 3.526 / 3.645 | 4.218 / 6.720 |
| wide-line | 1 | 0.369 / 0.435 | 0.395 / 1.585 |

Frozen solver: `fairandsquare.cpp` SHA-256 `c7abbbec50a60954ca7cdae98f985532d73a39c148d2db06af52fd9d84f709f0`. Separate full reference: `oracle.cpp`. Fixed input and answer hashes are in `fixture-sha256.txt`. Generator/oracles: `check.py small big`, `adversarial.py`, `traps.py`. Timings: `bench.py`, `bench.py scalar`, raw `bench.json` and `bench-scalar.json`.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root verified fixture hashes and matched all 39 independent geometric reference answers in both file and actual pipe modes (78 checks), including ten two-axis gcd traps. The Dreamer’s independent proof agreed with the reference's interval-start algorithm. Conservative local wall gate 10.61 ms versus the vetted 0.22 s incumbent.
