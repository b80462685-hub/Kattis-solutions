# magicalgcd: local and Kattis statistics

[Problem](https://open.kattis.com/problems/magicalgcd) · [Public statistics](https://open.kattis.com/problems/magicalgcd/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](magicalgcd.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T02:33:53+00:00; verdict/rank observation finished 2026-12-11T02:34:14+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `842515e1749056be94f1dee146109eb65d381860155a909e74885b0c4cf54a0c`.
- Test cases reported: 2/2.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.26 s, #2 0.30 s.
- After: #1 0.04 s, #2 0.26 s.
- Speedup vs post-submission #2: 6.5×.

## Local validation notes, recorded before judging

# Magical GCD: offline optimization

Candidate: `../magicalgcd_rework.cpp`. This rework replaces the offline candidate. The earlier source and gate are archived. No submission had been made at local validation.

[Original CERC statement](https://cerc.tcs.uj.edu.pl/2013/data/c.pdf): each sequence has at most 100,000 values, each at most (10^{12}). The statement does not give a separate total-length or test-count bound.

To regenerate tests, compare all outputs against an independent unpruned suffix-GCD reference, and time seven alternating trials per fixture/executable, use a temporary directory with at least 500 MB free (set TMPDIR if necessary):

```bash
./run.sh
./run.sh verify  # also UBSan and forced scalar reader; prints chain profiles to stderr
```

All performance measurements are static GNU++23 (`g++ -std=gnu++23 -O3 -static -s`), GCC 14.2.0 on AMD EPYC 9V45. Wall time includes full process startup, file input and printing to /dev/null. Comparisons before timing use actual output files, including the million-answer workload. The 0.26 s public #1 is the recorded reference in the approved notes, not a live remeasurement. The result is a local screen, not an official leaderboard result. No finite universal speed factor is asserted because aggregate input is unspecified.

## Exact algorithm

Length-one intervals are covered by the maximum element. Every other interval crosses the midpoint of the smallest aligned dyadic block that contains it, even at the truncated right end of the sequence. Let (B) be the current incumbent and (w) the dyadic width. A crossing interval needs GCD (g > B/w). Its GCD divides that of the adjacent pair at the split, so most splits can be discarded after testing only that pair.

* At width two, an unequal pair has GCD at most half the global maximum. Width four only needs reduced integer quotients less than four, so the ratios are (1:1,1:2,1:3,2:3), up to exchange. At widths eight through 32 the same quotient bound yields an exact rejection table modulo 4096 after stripping common factors of two. It never certifies a candidate; surviving cases still use exact GCD. Rejection during the binary GCD is valid once a positive operand bounds the GCD below the cutoff.
* If the initial crossing-pair GCD is (g), a winner needs length at least (lfloor B/g
floor+1), which can force minimum lengths on the two arms. The algorithm can include these mandatory prefixes before expanding. It retains only the longest arm for every attainable GCD. Arm GCDs only decrease by divisibility; an arm below the cutoff cannot participate in a winner. The GCD of two arm states gives the interval GCD; the algorithm compares all surviving pairs, pruning only by valid upper bounds. Cached dyadic GCD blocks can be consumed when all of their values are divisible by the current arm GCD.
* If the input values are certified to form one divisibility chain, the interval GCD is its minimum, so a monotone-stack maximum rectangle computes the answer. A second specialized method verifies a common odd divisor (c), then computes the best score with odd GCD part (c) by using heights (ccdot 2^{v_2(a_i)}). Any interval containing a value with normalized odd part one already has exact odd GCD part (c); other candidate intervals lie in the remaining runs and are solved exactly by the general method. If all distinct normalized odd parts are certified pairwise coprime, every interval with odd GCD part above (c) lies in a single equal-odd-part run, where the minimum-height shortcut is exact again. Samples decide whether to attempt these specializations, never whether they are valid.

Scores fit in 64 bits ((nmax a_ile 10^{17})). The decimal parser uses a runtime-detected SSSE3 path on x86-64 and otherwise uses a scalar reader. Both accept whitespace and a final token without a newline.

## Workload coverage

The generation suite includes full-size narrow and wide random values; near-Fibonacci values; long all-equal, alternating and phased arrays; several valuation and mixed-factor divisibility ladders; and true threshold-surviving arm chains. Aggregate tests include ten maximally long cases in one file, 100,000 short cases, and one million singleton cases with one million output lines. The independent small oracle evaluates all subarrays directly, not the same dyadic or suffix-state recurrence.

See `benchmark.csv`, `checks.txt`, and `chain_profile.txt` for the final evidence.

Final run: **11.415 ms worst seven-run wall median** (multi_ladder_3), **11.297 ms worst CPU median**, 1.982 ms median of family wall medians, and 36.255 ms worst individual wall run. The same fixtures gave a 99.630 ms worst wall median for the approved source. Relative to the recorded public 0.26 s, this is **22.8× local headroom** on the worst-median screen (13 ms target).

Root replay used exact runner GNU++23 -O2 static flags. Sample, 25,430 oracle cases across two layouts, 99 parser boundary cases and 69 differential stress families passed. Seven runs each; worst median 11.936 ms. Gate uses the slower measured maximum.
