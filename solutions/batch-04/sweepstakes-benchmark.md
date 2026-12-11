# sweepstakes: local and Kattis statistics

[Problem](https://open.kattis.com/problems/sweepstakes) · [Public statistics](https://open.kattis.com/problems/sweepstakes/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](sweepstakes.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T09:53:39+00:00; verdict/rank observation finished 2026-12-11T09:54:06+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `24738e360b1bf8224f96f0b37d52b5220aa743284ba5d832b27983fc79e33bd2`.
- Test cases reported: 46/46.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.28 s, #2 3.61 s.
- After: #1 0.02 s, #2 0.28 s.
- Speedup vs post-submission #2: 14×.

## Local validation notes, recorded before judging

# Sweepstakes: resumed offline numerical audit

**Frozen candidate**: `sweep_hybrid.cpp`, SHA-256 `24738e360b1bf8224f96f0b37d52b5220aa743284ba5d832b27983fc79e33bd2`.
Earlier candidate `../sweep.cpp` preserved unchanged (`5b98e0fadc84b658daf55556cde5b45808de5429ee1aca810b3659050bed3617`). The small-period outer inverse can now use a full FFT instead of summing every retained frequency separately for every requested coefficient. That change targets small dense boards with large selected subsets and near-boundary totals, absent from the original 13-family worst-case measurement.

- [Official problem](https://open.kattis.com/problems/sweepstakes); local public snapshot `../statement.html`, SHA-256 `0e882af43415c663a63dcada3f17a5c4906b53efc7842e9a5310ce3319b7d87f`.
- [Public statistics](https://open.kattis.com/problems/sweepstakes/statistics); snapshot `../statistics.html`, SHA-256 `7882b493d793c710521f3bb3614920031c69387492ed4e5e4ce342e62a45ab1e` lists fastest **0.28 s**. This is a pre-judging local comparison with the public incumbent. No private tests, judge result, rank, submission, repository changes or authentication.

## Why the answer is the requested conditional probability

Let A be the count in the selected cells, B the count in the complement. These are independent Poisson-binomial variables. We return P(A=k)P(B=t-k) divided by the sum of those products. Outside the feasible count range the product is zero. If all probabilities are equal the conditional count is exactly hypergeometric, and mode-outward adjacent-probability ratios avoid underflow. If either side's expectation vanishes, its count is identically zero; t=0 and t=N are also deterministic.

For Bernoulli probabilities u, the positive-frequency characteristic function is Φ(θ)=∏[1+u(exp(iθ)-1)]. Write b=u/0.2∈[0,1] and x=0.2(exp(iθ)-1), with |x|≤0.4. The log characteristic function is the sum, over h≥1, of (-1)^(h+1) x^h (Σ b^h) / h. The row-plus-column probability model gives all global power sums through degree 48 by the binomial theorem in O(48(m+n)+48²), independent of grid area. Query power sums need only its cells. Subtraction of subset from global log characteristic functions gives the complement. Inversion uses either a direct sum over retained frequencies or an inverse FFT; both are the same discrete inverse. A low-mean subset instead uses the usual nonnegative Bernoulli coefficient recurrence, and scaling by its period cancels in the normalization.

## Deterministic approximation checks, separated from floating-point evidence

- For variance V, |Φ(θ)|≤exp(-2V sin²(θ/2)) by squaring each factor. The frequency cap discards only terms of magnitude ≤exp(-32)=1.27×10⁻¹⁴. After division by period, that bound is also a per-coefficient absolute error, rather than one multiplied by the number of frequencies.
- Bernstein's one-sided inequality at distance d=12+sqrt(144+72V) from the mean is exp(-36). The subset period precludes wrap unless the sum exceeds its upper cutoff (or covers the whole support). For the complement and any requested j=t-k, either the period covers the whole complement support, or every aliased coefficient lies beyond that distance from the mean. Their total is ≤2exp(-36). The largest period fits the precomputed angles: V_total≤40,000; P(total=t)≥10⁻⁵ and Bernstein with exponent 12 imply |t-E total|≤4+sqrt(16+24 V_total)<985. The selected count and its mean differ by at most 500, so the outside period request before rounding is <3,200 and the rounded period ≤4,096 (table period 8,192).
- Subset trigonometric truncation is chosen for the maximum absolute angle actually used by either inverse. For the outside frequencies the grid rounding of sin(θ/2) is at most π/L; when V>16 both possible definitions of L are ≥8sqrt(V), since d>8sqrt(V) and complement cardinality ≥V/.16. For |y|<1 the tail after degree h is bounded by count·|y|^(h+1)/[(h+1)(1-|y|)]. On the global side count≤250,000 and |y|≤0.4; even at degree 48 this is <2.8×10⁻¹⁶. The dynamic stop uses 10⁻¹⁵ globally and 10⁻¹⁶ for the subset. The low-mean DP drops only terms beyond its upper Chernoff cutoff exp(-35).
- Endpoint coefficients trimmed below 10⁻¹³ do not imply a 500× amplification in the normalization: each is weighted by a different complement coefficient, whose sum is ≤1. More generally, if pointwise PMF errors are ε_A and ε_B on a support of size at most 501, both the error in a single product and the error in the total normalization are at most ε_A+ε_B+501 ε_A ε_B. Since the promised denominator is at least 10⁻⁵, exact-arithmetic truncation, frequency cuts and aliasing are below the 10⁻⁶ output tolerance even with the additional 5×10⁻⁸ decimal rounding. IEEE/libm roundoff is checked independently below, not asserted as a formal cross-platform interval proof.

## Independent tests, including adversarial conditioning

- 2 official samples and **6,500** saved answer rows (13 original 500-query families) compared to the frozen hybrid; maximum absolute discrepancy **5.00000000015×10⁻⁸** allowing the saved reference's rounding. The earlier baseline's literal event enumeration also covered 600 prior seeded attempts; this is not counted as new hybrid testing.
- Fresh independent, straightforward positive Bernoulli DP for each subset, complement, and whole board: **7,150 queries on 650 boards**, including both extreme legal endpoints; worst absolute discrepancy **4.99980998×10⁻⁸**, least observed conditioning mass **1.01787519659×10⁻⁵**.
- **112 additional 500-query workloads**, including near-uniform boards, full 500×500 grids, many small complements and adaptive-period boundaries, sparse/zero probabilities, concentrated high/low selections, variable and near-maximal subsets, and tabs/CRLF. Checked **3,024 selected query distributions** by an independent non-Fourier reference: group identical probabilities, form binomial PMFs by positive outward recurrence from their modes, and combine by positive convolutions. Discarded terms <10⁻²⁵, immaterial at the guarantee. The cross-check P(A+B=t) agrees with independent whole-board group convolution (<10⁻¹¹). Every one of the **56,000 full query distributions, totaling 26,885,408 scalar probabilities**, was subsequently compared in full to positive convolution with no periodization or Taylor expansion (`allrows.py`, `allrows.tsv`, `allrows.log`); identical input compositions are cached only inside each family. Worst absolute error on all entries was **4.99999782×10⁻⁸**. All rows were also separately checked for count, range, finiteness and normalization. Lowest conditioning probability **1.00054739618157×10⁻⁵** (<0.055% above the guarantee); worst error **4.99999782×10⁻⁸**. Exact per-family numbers in `hybrid_extended_checks.tsv`. The two oracle suites do not reuse the candidate's Fourier moments or inverses.
- `sanitary.py` / `sanitizer.log` document **142** successful ASan+UBSan processes over the full fixture corpus, whitespace variants, empty query sets and exact-threshold inputs.

## End-to-end timing

GCC 14.2.0, GNU++23 -O2 static, AMD EPYC 9V45, CPU 3, 125 input families × 11 shuffled trials/build. Each run is a separately launched process, real fixture stdin, complete stdout captured through a pipe. CPU is child user+system; wall includes process and pipe overhead. All raw observations retained. Same fixture set for baseline and hybrid.

| Frozen build | Worst median CPU | Worst median wall | Worst wall family | Incumbent/wall |
|---|---:|---:|---|---:|
| Original | 13.167 ms | 13.4695 ms | fringegrid133t1 | 20.79× |
| Hybrid | **9.690 ms** | **10.0137 ms** | fringegrid133t1 | **27.96×** |

On that hardest family, the full hybrid inverse reduces median wall by 25.7%. Preliminary shorter runs on the initial 64-family set had worst hybrid median wall 11.9229 ms (23.48×); do not select a single best repetition as the result. Robust 20× offline threshold is 14 ms, not an actual or guaranteed judge 6× result. Process scheduling and hidden workloads can differ. `hybrid_raw.tsv`, `hybrid_medians.tsv`, their `solver_` baseline counterparts, and `final_timing_run.log` hold raw data and summaries.

## Reproduce

From this directory (all temporary build files stay local):

```sh
export TMPDIR="$PWD/tmp" OPENBLAS_NUM_THREADS=1
mkdir -p tmp
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -pipe -static -s sweep_hybrid.cpp -o hybrid
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -pipe -static -s sweep_frozen.cpp -o solver
SOLVER=hybrid taskset -c 3 python independent.py physical make
python replay_records.py hybrid solver
python allrows.py
SOLVER=hybrid REPS=11 taskset -c 3 python independent.py bench
SOLVER=solver REPS=11 taskset -c 3 python independent.py bench
g++ -std=gnu++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer sweep_hybrid.cpp -o sanitized
python sanitary.py
```

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced both official samples, 6,500 legacy reference rows, 7,150 direct positive Bernoulli DP queries, and all 26,885,408 scalar probabilities across 112 new families against the separate positive-convolution oracle. Maximum absolute error was about 5.0e-8; the smallest tested conditioning mass was 1.0005474e-5. A pinned nine-launch replay across all 125 families reached 9.685 ms worst wall median. The gate rounds the prior more conservative 10.0137 ms to 10.1 ms against the public 0.28 s incumbent; this is only an offline screen.
