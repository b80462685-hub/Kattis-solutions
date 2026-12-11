# economicinequality: local and Kattis statistics

[Problem](https://open.kattis.com/problems/economicinequality) · [Public statistics](https://open.kattis.com/problems/economicinequality/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](economicinequality.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T08:34:06+00:00; verdict/rank observation finished 2026-12-11T08:34:49+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `bfe20b79d50e8b6d0c3e922bcdfe50d01e82f3189cd055b1b5025bc47deaa0cd`.
- Test cases reported: 64/64.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.32 s, #2 0.40 s.
- After: #1 0.02 s, #2 0.32 s.
- Speedup vs post-submission #2: 16×.

## Local validation notes, recorded before judging

# Economic Inequality: offline speed candidate

**Passes the offline 20× median screen** on the ordinary public problem. Official [public statistics](https://open.kattis.com/problems/economicinequality/statistics) showed **0.32 s** leader and 0.40 s runner-up in the captured all-language list. One case per input, N and M up to 100,000, one-second CPU limit. Nothing was submitted or authenticated.

Original `economy.cpp`, SHA-256 `bfe20b79d50e8b6d0c3e922bcdfe50d01e82f3189cd055b1b5025bc47deaa0cd`. Exchange fixes Bob's optimum transfer. Min-cut inequalities depend only on how many top-supply banks were selected; histogram evaluation finds the violated cut, and a median-partition water fill jumps directly to its certified exact optimal threshold. A monotone bisection fallback guarantees correctness and is separately force-tested. See `proof.md`.

## Independent validation

- All two official samples.
- 1,200 literal allocation DPs over possible integer transfers from every individual bank, not assuming Bob's optimum or flow cut reduction. All production paths and independent full reference agreed.
- 149 additional independently solved files: 70 medium, 7 adversarial search seeds, and 72 full/asymmetric maximum workloads (66 with both N=M=100,000). Independent implementation uses **column-set cuts** rather than top-bank row cuts; it sorts receiver capacities and binary-searches the result, independently of exact cut jumping, parser, radix, and bucketing. Every native, portable, and forced-fallback result matched. Archives: `full-answers.tsv` and `trace.tsv`.
- Seven hard replica families were made by enlarging tiny known two-jump workloads to N=M=100,000; all replicas actually required both jumps. Eight other full instances force a proper bank subset, rather than total-grant feasibility, to determine the answer. Full fixtures also span maximally wide numeric fields, tight caps, exact-zero grants, wide or concentrated rows, one-bank/two-stakeholder extremes, and balance starts near 10^13. At most three evaluations and two jumps were observed across maximum workloads; no unforced bisection.
- 150 ASan+UBSan checks each with native and portable builds (300 runs), on fragmented parser stress including CRLF, mixed tabs/spaces, and missing final newline. Four separately benchmarked padded maximum files exactly matched their canonical versions in all three modes. LeakSanitizer's sandbox-incompatible ptrace check was disabled; address and undefined-behavior checks remained on.

## GNU++23 -O2 static local timing

GCC 14.2.0 on AMD EPYC 9V45; complete fresh process, including parse/output. 76 full/asymmetric files (including four padded copies) ×11 shuffled trials.

| Build | Worst median CPU | Worst median wall | CPU margin vs .32 s |
| --- | ---: | ---: | ---: |
| Native baseline SSE2 reader | **8.132 ms** | 8.233 ms | **39.35×** |
| Pure portable integer reader | **8.782 ms** | 8.872 ms | **36.44×** |

Both worst medians occurred on `hardreplica2.in`. Raw single-trial CPU peaks in the main batch were 23.160 and 131.644 ms, respectively. A targeted 325-trial retest of slow and high-outlier fixtures had worst medians of 7.997 and 8.648 ms, with individual peaks 34.536 and 32.911 ms, respectively; the previous 131.644 ms outlier on `max42.in` reduced to 20.543 ms maximum in retest. These isolated single-trial timings are retained rather than discarded. Forced bisection's peak CPU in one full sweep was 33.414 ms, as expected slower than the non-forced algorithm. Local estimates are not official judge runtimes.

## Reproduce

```sh
mkdir -p build fixtures
export TMPDIR="$PWD/build"
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static economy.cpp -o build/economy_main
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static -DPORTABLE economy.cpp -o build/economy_scalar
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static -DFORCE_BISECT economy.cpp -o build/economy_binary
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static -DTRACE economy.cpp -o build/economy_trace
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static reference.cpp -o build/reference
python gen.py
python harder.py
python pad.py
python check.py small
python check.py full
python bench.py
python repeat.py
```

See `benchmark.txt`, `timing.tsv`, `raw-timing.tsv`, `repeat.txt`, and `fallback.txt` for evidence. Best Buy was archived separately as a no-go for robust input-domain headroom.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced both official samples, 1,200 literal allocation DPs, and 149 independent column-cut reference comparisons in native, portable and forced-bisection modes. Across 76 large files and 11 pinned trials each, worst wall medians were 6.806 ms native and 7.909 ms portable. The gate rounds the prior more conservative 8.872 ms portable wall median up to 8.9 ms. No individual observed outlier is hidden or treated as a median, and no judge speed is inferred from this local comparison.

## Detailed correctness argument


Public [statement](https://open.kattis.com/problems/economicinequality) and [runtime stats](https://open.kattis.com/problems/economicinequality/statistics): ordinary one-instance batch, N and M up to 100,000, K up to 100,000,000, all transfers integer, 0.32 s positive runtime leader as found in the current snapshot.

## Bob gets his individual maximum

Write `x=min(C_1−B_1, sum_i min(A_i,K))`. Start from any feasible allocation, guaranteed by the statement. If Bob has received less than x, some row pays him less than min(A_i,K). In that row at least one other stakeholder receives a positive payment, since his row sum is A_i. Divert a dollar (or the largest legal batch) from them to Bob. The row sum is unchanged, every upper bound remains satisfied, and the maximum final balance of the other stakeholders cannot increase. Repeat to reach x. Thus the optimum has Bob's final amount B_1+x, and among allocations giving him x one should minimize the maximum amount Y received by anyone else. More generally, if any allocation is found with Bob's cap x and others' caps Y, we can freely extend Bob's amount to x without invalidating the Y bound.

Any possible Y lies between max(max_{j>1} B_j, ceil((sum B_other + sum A−x)/(M−1))) and max_{j>1} min(C_j,B_j+min(sum A−x,NK)). The first inequality is each person's initial balance and the final average. The second follows from the guaranteed feasible allocation after increasing Bob to x: others get at most all remaining granted dollars or NK, whichever is smaller.

## A max-flow reduced to 1D histograms

For a fixed Y not below any initial B_j, cap the other recipients' increments by d_j(Y)=min(C_j,Y)−B_j. Connect the source to each bank i with capacity A_i; each bank to each recipient with capacity K; and each recipient to sink by its cap (x for Bob; d_j(Y) for the others). With S a subset of banks on the source side of a cut, each recipient can independently be placed on either side, costing min(cap,|S|K). Banks outside S contribute their full supply. The min-cut condition for routing the full grant therefore reduces to

```
sum_{s largest} A_i − min(x,sK) <= F_s(Y)
F_s(Y) = sum_{j>1} min(d_j(Y),sK),       s=1,...,N.
```

Among all subsets of s banks, the s largest supplies maximize the requirement, hence testing those N inequalities is necessary and sufficient. Capacities are integers so fractional feasibility is not a loophole (integral max-flow).

Radix-sort the bank supplies in four direct 10-bit passes. Precompute cut requirements and multiples of K. At each Y, put each d_j into bin floor(d_j/K), skipping bins >=N (these caps contribute sK to every tested cut). Each bin stores count and sum; the active bins additionally store the number of people with Y<C_j. A single walk over s=1,...,N produces F_s from the sum of small caps and the count of still-clipped caps. The same walk yields the **right derivative** f_s of F_s as the count of Y<C_j and d_j(Y)<sK. The strict comparison is exactly enforced by bin index <s even when d_j(Y)=sK. Pre-splitting B_j into quotient and remainder gives the moving bin index from the quotient/remainder of Y with only a borrow and two subtractions.

## Certified jumps and exact fallback

Suppose a cut is violated at Y, by deficit D>0. Its right derivative f_s is nonzero, because F_s is concave and nondecreasing; if f_s=0 today the violation could never disappear, contradicting guaranteed feasibility at the upper bound. The tangent line supplies the necessary jump D/f_s. Choose the most restrictive tangent by exact 128-bit cross-product comparison. This heuristic only chooses a cut; the chosen cut's root is computed **exactly**.

Define e_j=max(0,min(C_j,B_j+sK)−Y). The exact added cut capacity after raising the bound by t is Σ min(e_j,t). Hence the least integer t meeting the selected cut is computable by median partition. Given a median v of still-unresolved positive e_j, the lower group contributes its exact sum and the upper group contributes its count times v. This tests Σ min(e_j,v). If it is insufficient, the lower group is constant at every possible future root; otherwise the upper group behaves linearly at every possible root. The unresolved list halves each time, maintaining a fixed sum and fixed high count; the last linear equation is ceiling-rounded. If the rounded tangent step reaches no breakpoint it already solves the exact root and selection is skipped. The root must be no larger than the true global minimum Y, so these jumps cannot overshoot. If the current Y passes all cuts it is exactly optimal. After eight proposed jumps, binary search is a fail-safe on the same monotone cut test. There is also a forced-bisection build for validation. No binary step was needed on the final screened input families.

Integer cut totals are at most 10^18 and all products used to compare tangents use signed 128-bit. The parser reads canonical fields through baseline x86-64 SSE2 when present; the portable decimal parser and shared exact algorithm avoid ISA-specific dependencies. The buffering handles large lines, arbitrary ordinary ASCII whitespace, streams and files without mmap, and a final token without a newline.

With L numerical bits, the worst-case guarded work is O(N+M+(N+M)L), plus median selection for at most eight constraints (amortized linear for the chosen standard introselect on routine inputs, bounded by O(M log M) with its heap fallback). Memory is O(N+M). In practice almost all nontrivial files require one or two jump projections, not L full evaluations.
