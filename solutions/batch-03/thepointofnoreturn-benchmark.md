# thepointofnoreturn: local and Kattis statistics

[Problem](https://open.kattis.com/problems/thepointofnoreturn) · [Public statistics](https://open.kattis.com/problems/thepointofnoreturn/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](thepointofnoreturn.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T05:33:11+00:00; verdict/rank observation finished 2026-12-11T05:33:51+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `bc3518b53ddafa5b7dfdf0ac15588b47900ef05a9bda8a1755393a0fa419ac8a`.
- Test cases reported: 22/22.
- Judge runtime: 0.09 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.36 s, #2 0.36 s.
- After: #1 0.09 s, #2 0.36 s.
- Speedup vs post-submission #2: 4×.

## Local validation notes, recorded before judging

# The Point of No Return: exact offline alternate

Candidate: `point.cpp` in this subdirectory. The previous source and ready marker were not changed. [Official statement](https://open.kattis.com/problems/thepointofnoreturn) (ordinary exact-output batch; 1 s per test), and [public statistics](https://open.kattis.com/problems/thepointofnoreturn/statistics). Reference for local screening: 0.36 s. No submission or judge run.

## Why this computes the actual swap times

Order comparators by column (j) instead of row (i). A pair whose relative order changes has nested, disjoint endpoint sets (i<i'<j'<j). Swapping the order of such comparisons is harmless and preserves each named comparison's swap bit. Just before column (j), positions (1,ldots,j-1) hold the original earlier titles in sorted order. The original book at (j) has insertion rank (r_j=1+\#\{u<j:T_u<T_j\}) among that prefix and itself. The column comparisons swap exactly for (r_j\le i<j): the first such comparison inserts that book, and each later comparison pushes the displaced larger book one position to the right in sorted order. Thus the original row-major swap matrix is known exactly.

The lexical rank stage computes all (r_j). Raw title views allow sorting on short order-preserving packed prefix keys without copying the titles. Keys treat space as the smallest nonterminating symbol and ignore letter case; equal packed keys always use full comparison. Binary and repeated-symbol runs only offer other order-preserving prefixes, not assumptions about the inputs. The general fallback uses a stable radix/trie separation: within every prefix group its incoming order is still the original shelf order, and a title adds the number of earlier elements sent to smaller next buckets. This counts every earlier smaller title once, at the first differing symbol (including the end marker). Sorted, reverse-sorted, and genuinely few-inversion inputs receive direct shortcuts; bounded insertion rank search only accelerates and falls back on budget exhaustion.

Discard columns with (r_j=j), which never swap. In increasing order of (i), activate retained column (j) at (r_j). All retained columns (j\le i) are already active and their prefix count is known; subtract it to get the number of actual swaps in row (i). For the (k)-th swap in the row select active rank equal to that prefix count plus (k). An occupancy bitmap per 64 columns and a 16-way prefix-count hierarchy make this a small exact lookup (scalar Fenwick fallback). Bulk activation can rebuild counters from the bitmap; a row with many queries can enumerate its active suffix once. Queries past the total number of swaps are impossible; feasible queries are radix-sorted by fatigue and answered in row order. The elapsed time at comparison ((i,j)) is
[
  (i-1)(2N-i)/2+(j-i).
]
Use 64-bit arithmetic for counts and times.

## Reproduction

```sh
mkdir -p build
export TMPDIR="$PWD/build"
g++ -std=gnu++23 -O2 -Wall -Wextra -Wshadow -static -s point.cpp -o point
g++ -std=gnu++23 -O2 -Wall -Wextra -Wshadow -static -s -DNO_AVX point.cpp -o point-scalar
g++ -std=gnu++23 -O2 -static -s ../thepointofnoreturn.cpp -o original
g++ -std=gnu++23 -O2 -static -s reference.cpp -o reference
diff -u sample.out <(./point <sample.in)
python ../pn_verify.py ./point
python ../pn_verify.py ./point-scalar
python adverse.py ./point
python bench.py ./point ./original ./reference
```

The Python oracle runs the literal row-major comparisons. The separate large C++ oracle uses an ordered string tree to find insertion ranks and a second ordered tree to select active columns. The benchmark families are all (N=Q=200{,}000), with uniform titles, common prefixes, a chain of prefixes, a binary alphabet, mixed case/space and late sparse fatigue, plus the monotone and all-impossible controls. Each output matches both the original and the independent reference.

GCC 14.2.0, GNU++23 `-O2 -static`, AMD EPYC 9V45. Across 12 full-size cases, the worst nine-run CPU median was 17.61 ms, versus 44.37 ms for the old source on that prefix-chain input. Other representative old → new medians: uniform 32.02 → 15.00 ms, long common prefix 33.50 → 15.54 ms, binary alphabet 38.54 → 16.75 ms, late sparse plateau 18.05 → 10.92 ms. The hardest median stayed 17.69 ms in a 17-run follow-up (18.91 ms maximum on that case). This is roughly 20.4× median local screening versus the 0.36 s public listing, not a strict maximum or a prediction of judge timing. Isolated readings elsewhere crossed 18 ms, including one 48.34 ms CPU reading in the repeated binary-alphabet runs.

See `release.log`, `repeat.log`, and the contents of the shared fixture directory.

Earlier source archived. Root replay exact GNU++23 -O2 static flags: official sample, 1,300 literal-sort oracles, 180 mixed-prefix checks and all 12 full-size matches against two references. Worst wall median 17.81 ms.
