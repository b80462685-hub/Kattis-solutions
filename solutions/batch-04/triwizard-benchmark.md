# triwizard: local and Kattis statistics

[Problem](https://open.kattis.com/problems/triwizard) · [Public statistics](https://open.kattis.com/problems/triwizard/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](triwizard.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T08:43:23+00:00; verdict/rank observation finished 2026-12-11T08:43:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `5047efd2f3545435e2ee9a8a8bcf78634a844776032310d2223c5a5a176b6e7b`.
- Test cases reported: 2/2.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.38 s, #2 0.38 s.
- After: #1 0.01 s, #2 0.38 s.
- Speedup vs post-submission #2: 38×.

## Local validation notes, recorded before judging

# Triwizard Tournament — offline speed screen

Ordinary batch; the signed-out [runtime table](https://open.kattis.com/problems/triwizard/statistics) lists a leading runtime of **0.38 s**. Only the public [statement](https://open.kattis.com/problems/triwizard) and statistics were accessed. No judge submission or account access.

## Correctness

Fix a plank direction. A perpendicular cross-section partitions the floor into intervals of equal plank width (L), so their endpoints sit at multiples of (L). Every plank intersected by such a section lies in one of those strips. Thus the perpendicular room dimension in centimeters must be divisible by (L), and the quotient (r) is the number of strips. The parallel dimension (d) is the required length of each strip.

A strip either takes a length-(d) singleton or a pair with lengths summing to (d). Use as many singletons as possible, up to (r): they are cheaper and cannot occur in a pair of positive lengths. For distinct complementary lengths (i,d-i), the maximum number of pairs is (min(f_i,f_{d-i})), and the even midpoint contributes (lfloor f_{d/2}/2
floor). Complement classes use disjoint stock, so summing these maxima gives the exact remaining feasibility test. Minimize the costs of both directions.

The fast paths are certificates, not approximations:

- Invalid strip geometry or more strips than planks immediately rules out an orientation. The number of planks needed is always at least (2r-min(r,f_d)), even if not enough eligible pairs exist.
- Feasibility can be certified by an arbitrary submultiset, since extra planks cannot destroy feasibility. Once all viable contenders are resolved, scan only their exact singleton frequencies. The suffix pilot may use both ends as the submultiset; the middle's final cursor must coincide with the suffix start, establishing that there is neither overlap nor omission. On failure it restores the prior state.
- A last-digit support set that contains no complementary residue pair implies zero pairs if it covers the entire stock. A vector sweep verifies the selected support, and an out-of-support digit triggers the full numeric path.
- For a cut (hlelfloor d/2
floor), every pair either uses a small plank in ([h+1,lfloor d/2
floor]) or a large plank in ([d-h,d-1]). Count both ranges, including length (d) in the latter for singles. This gives a valid upper bound on the number of strips. If the count is inconclusive, already decoded numbers are merged back into the exact histogram without reparsing.
- Identical pieces are recognized only if raw repetition across exactly all declared pieces is verified. For the generic SIMD decoder, digits are grouped by their separators. The last four digits determine every positive value in scope except 10000, which is the only allowed positive value with four trailing zeros. The narrow parser counts whole numeric tokens, including arbitrary decimal leading zeros; a bit carry traverses precisely the zero run at the start of a token.

## Reproduction and validation

Build with `g++ -std=gnu++23 -O2 -Wall -Wextra -static triwizard.cpp -o build/triwizard`. Source enables GCC O3 and AVX2/BMI/popcnt. Benchmarks used GCC 14.2.0 and AMD EPYC 9V45. `bench.py` compares the complete output with the independent reference after each launch. Timing is per whole 100-case input, not per testcase.

- Official sample exact. `small_test.py` independently enumerates subsets of individual planks (8,000 cases; 100 bundles of 80) and includes CRLF, variable spaces/tabs, leading zeros and a missing final newline.
- `fuzz_large.py` tests 200 randomized medium/large cases against an independent sort/two-pointer oracle. It includes irregular spacing, split physical lines, and long formatted leading-zero runs.
- `gen.py` builds 31 maximum-sized 100-case files, each with **10 million planks**. The second oracle numerically sorts and matches via two pointers rather than sharing the candidate's histogram logic; complete outputs also agree with the Python count reference. Families exercise one- and two-digit values, 10000, late eligibility, a one-pair shortage, exact-k feasibility, skewed or balanced stock, near-identical dimensions, sparse or fail-late residue checks, and arbitrary spacing.
- Key maximum whitespace cases were also read from nonseekable pipes. AddressSanitizer and UndefinedBehaviorSanitizer were run separately.

See `timings.txt` for thirteen shuffled warm regular-file runs per full input. Runs with piping test parser correctness, not a regular-file performance claim. Local ratios are strictly against the displayed public incumbent and do not establish judge runtime.

Final median gate: **19.193 ms CPU / 19.369 ms wall** on canonical single-space data (19.8× CPU vs 0.38 s), and **23.623 ms CPU / 23.803 ms wall** on intentionally mixed-space/tabs data (16.1× CPU). The uniform standard dataset was 12.381 ms CPU. The observed all-family peak was 47.606 ms CPU, so this is not a strict 20× all-run bound.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced the official sample, 8,000 literal subset comparisons and 200 randomized medium/large parser and optimization cases. Each of the 31 maximum 100-case batches matched a newly run numeric sort/two-pointer oracle and the saved independent count-reference output. Worst pinned 13-run whole-output wall median was 20.450 ms on mixed-spacing input; the gate uses 23.9 ms, rounding up the prior more conservative 23.803 ms worst. This build requires AVX2/BMI/popcnt and the local ratio to 0.38 s is not a judge-speed claim.
