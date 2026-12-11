# hattershatshop: local and Kattis statistics

[Problem](https://open.kattis.com/problems/hattershatshop) · [Public statistics](https://open.kattis.com/problems/hattershatshop/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](hattershatshop.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T17:52:59+00:00; verdict/rank observation finished 2026-12-11T17:53:21+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `975ba86a75cafd722acef68764dbf7ff56a6931ac791a2399f76a5dc0b9193dd`.
- Test cases reported: 34/34.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.15 s, #2 0.16 s.
- After: #1 0.02 s, #2 0.15 s.
- Speedup vs post-submission #2: 7.5×.

## Local validation notes, recorded before judging

# Hatter’s Hat Shop · reserve (unjudged)

**Local classification: clears an 8× screening floor, not the preferred 20× target.** Signed-out official overall #1/#2 were 0.15/0.16 s at 2026-12-11 17:47 UTC. The 8× cutoff from #1 is 18.75 ms; 20× would require 7.50 ms. No submission, rank claim or repository action.

Release GNU++23 source SHA-256 `975ba86a75cafd722acef68764dbf7ff56a6931ac791a2399f76a5dc0b9193dd`. Exact stripped static binary `b54efce3f1a7e5c4a603aeeb67e367812f9a40350badf3c9c17a8115a444e149`. Build has no target-specific flags or SIMD requirements.

| Fixed cohort | File CPU / wall, ms | Pipe CPU / wall, ms | File / pipe wall ratio vs 150 ms |
|---|---:|---:|---:|
| Canonical release, 162 files, 81 families × two seeds | 11.549 / **11.6472** | 13.642 / **14.3928** | **12.88× / 10.42×** |
| Forced scalar decimal path, 18 additional independent seed files | 11.712 / 11.7834 | 13.016 / 13.3831 | 12.73× / 11.21× |
| Forced general grouping (disables global/single-active/unique-type shortcuts), same 18 files | 11.154 / 11.2409 | 12.750 / 13.1348 | 13.34× / 11.42× |

Numbers are the maximum of **per-input process medians** in each route, not a worst single run or a Kattis prediction. The primary/hard bank uses 9 repetitions on core 3, the secondary/hard bank 5 on core 1, each for actual input/output files and actual input/output pipes (2,268 timed child executions). The harness preloads the feeder before timing, then includes child creation, real transfers, parse, compute, printing, and exit. Disk benchmarks use cached files, not cold storage. All 162 release inputs totaled 961,586,505 bytes, and outputs were verified separately, including bytewise equality, against a separate value/threshold oracle. Smallest controls include N=1 and M=3; the main stress uses maxima up to N=M=200,000. The individual longest elapsed release runs in the two canonical banks were 31.8166 ms file and 34.0144 ms pipe. A separate mixed-version comparison had a 42.3087 ms release pipe sample. No samples are removed from the archived data.

One pilot during co-scheduling showed v2 at 19.0969/28.7892 ms worst-median wall vs 9.203/11.491 ms CPU; a different experimental global scatter version even reached 29.2584 ms pipe wall. Neither build is the canonical candidate; the records are retained to show scheduler sensitivity. The original clean v2 pilot was 8.738/10.393 ms file/pipe; do not rely on that smaller cohort. Final measured reserve values above use two fresh full banks and include the worse legal families. Cross-build tests preserve both positive and negative variants (dev/). To rebuild former v1/v2/v3/v4, compile the corresponding standalone source with the same release flags; v3base additionally uses -DNODECOR.

The independent threshold-search binary was also timed on seven retained inputs without claiming it is the public incumbent. End-to-end file wall medians ranged from 31.93 to 110.05 ms for that checker and 4.91 to 9.18 ms for the release. They use different parsers, so the end-to-end difference is not a pure algorithm microbenchmark. Per-input raw runs in control.json.

## Verification

- Official sample 15, fresh replay; 2,368 full-stdin cases enumerated every feasible allocation of K and scored every hat directly. Release, scalar reader, forced-grouping solver and unrelated threshold-search checker matched; every third case additionally ran with nonrecovering UBSan.
- 401,280 budget/profile checks exhaust all nonempty pairs of design profiles with ≤3 hats each, initial beauty 0..4, and all F=1..4 and K=1..8; routine-level results matched direct evaluation.
- 162 full-scale/control files across 81 shapes and two seeds with the independent oracle; all compared normal, scalar, forced-general and UBSan executables. Thirty-four also carry dual certificates, symmetry solutions, common-increment exact formulas, literal heap resimulation or all-capped answers. Stress includes all-distinct saturation times, tied/near-tied marginals, extreme K, narrow and wide gains, end-of-run threshold ties, sparse/duplicate/unique labels, 255/256/257-sized groups, saturation-budget ±1, grouped and random order, birth of multiple radix passes, and parsed number width. All deterministic records include input SHA, exact answer, seed and raw CPU/wall.
- Five parser edge files through both actual file and pipe for five independent binaries/paths, including 8,800,013 bytes, EOF at a page boundary, no final newline, big runs of whitespace and leading zeros/plus.
- Seven retained gzip fixtures total ~12.35 MiB including their answers. Generators stream the remaining files one at a time; no large scratch collection is required. `replay-final.txt` records a clean replay.
- Earlier drafts and rejected comparative timings are included in dev/. No submissions or external writes. Absolute local screening only.
# Hatter’s Hat Shop · exact offline candidate

An ordinary one-file optimization problem: N,M ≤ 200,000 and K ≤ 10⁹. Adding a decoration to design i increases each hat’s beauty by Fᵢ up to its cap Cᵢ. Return the maximum total final beauty. Only signed-out official statement and statistics were read. No outside solution, account, submission, private tests or repository access.

## Reduction and proof

Write dⱼ=Cᵢ−Sⱼ. With a fixed design receiving x decorations its **additional** beauty is Vᵢ(x)=Σⱼ min(dⱼ,xFᵢ). Each hat's marginal stream is Fᵢ repeated floor(dⱼ/Fᵢ) times, optionally one positive remainder, then zeros. Summing these streams by design gives a nonincreasing sequence Δᵢ(x)=Vᵢ(x)−Vᵢ(x−1). Taking K globally largest marginal values is both an upper bound and feasible: order tied values within each design by increasing step index. The resulting selected steps form a prefix in each design. Zero-valued moves can absorb excess K.

For one design sort the positive deficits in increasing order and consider consecutive distinct saturation steps t=ceil(dⱼ/Fᵢ). Between the previous boundary and t, all live hats contribute exactly Fᵢ at every step. At step t the continuing hats still contribute Fᵢ; ending hats contribute their exact residual dⱼ−(t−1)Fᵢ. Emit the positive marginal and its multiplicity for the intervening constant region and for the boundary. Truncate at K within each design, which cannot suppress any move usable in a feasible K-step allocation. The number of records is at most 2N: up to two per nonempty saturation cluster, or one final truncated interval charged to a remaining hat. Histograms compute the very same formula when the time alphabet is short. Equal or already-sorted profiles, one active design, fully saturated input, a sufficient budget for every design, and domains containing no repeated design labels have exact short paths.

To sum the K largest values without sorting all records, bucket keys by the highest 10 varying bits. Sum multiplicities, locate the bucket containing the boundary in descending order, accumulate all contributions above it, and continue only within that bucket. Every pass discards the examined bits or resolves the answer. Full 64-bit arithmetic on all gains/count products: total beauty ≤ 2·10¹⁴. Full/partial outputs are nonnegative, so accumulation never exceeds that total for completed run contributions.

With the stated word bounds: O(M+N) time and O(M+N) storage, independent of K (and without a repeated global threshold search). Two 9-bit counting passes group 18-bit design labels. Above a fixed size, per-design profiles use three 10-bit radix passes over the 30-bit beauty. A bounded-size comparison sort is used for small buckets only. The per-group fixed radix overhead applies only to groups with at least 256 hats; the aggregate overhead is linear. Global selection requires at most ceil(48/10) bucket passes because N·F ≤ 2·10¹⁴. This fixed-word bound is not a linear-time claim for unbounded operand sizes. In contrast, explicit per-decoration heap simulation may need Θ(K) pops, and even a per-hat/per-design Lagrange threshold search requires repeated machine-width scans. The official leaderboard does not disclose incumbent algorithms; only displayed times are known.

## Independent checks

- **Two fresh full-size banks:** deterministic test descriptions are in bank.py and hard.py. Literal oracle.cpp sorts deficits and searches the dual price; it does not construct runs or apply the candidate weighted selector. For p>0, h=ceil(p/F). If h exceeds the positive hat count, zero steps have gain ≥p. Otherwise put q=floor(d_h/F), with d_h the h-th *largest* deficit. All steps through q have ≥h full contributors, hence marginal ≥p. At step q+2 there are fewer than h hats with any benefit, hence marginal <p. Evaluate V(q+1)−V(q) from sorted-prefix sums to resolve the sole remaining boundary. Binary-search the maximum p with at least K total moves, sum V for moves strictly above that p and fill remaining ties at p. Full-capacity cases terminate directly.
- **Analytic full-scale certificates:** for identical designs concavity gives the even split; evaluate that split literally. Other families plant prefix lengths aᵢ with last marginal ≥λ and next marginal ≤λ. Their total and optionally identified boundary ties are certified exactly without searching, sorting marginal streams, or running the candidate. A single-hat/design family has a common F, all full gains have priority over every remainder. Two families run a small-budget literal global heap and recompute each affected benefit from the individual hats. An all-capped family is immediate.
- **Tiny end-to-end:** exact all allocations of K among m designs, direct sum of min(C,S+aF) only; compares the executable, decimal fallback, forced general grouping, independent Lagrange implementation and sampled UBSan. All possible complete allocations use exactly K, including zero-value suffixes.
- **Exhaustive routine checks:** every nonempty pair of multisets of up to 3 hats each with C=4 and S in 0..4, independently varying F=1..4 and K=1..8: 401,280 budget/profile checks against direct evaluation of every split. Tests use actual release group/selector routines included at build time.
- **I/O checks:** map regular stdin with a guard page, or read the pipe into a growable buffer. None of the shortcuts infer an answer from file size; all required fields are parsed. Test page boundaries with no final LF, leading zeros/plus and mixed whitespace, and >8.4 MB growable pipe input. Native needs no architecture-specific instructions; the decimal decoder uses a scalar fallback on non-little-endian machines. A separately built SCALAR_DECIMAL forces it on x86.
- **Practical scope:** judge measurements may differ materially from isolated local child CPU or parent wall. This is a local reserve, not a judged result. Adverse raw measurements are preserved, including periods of CPU scheduling contention.

## Reproduction

Run `bash replay.sh` in the extracted directory on Linux with GNU++23, Python 3 and zstd. The optional `bash replay.sh timings CORE` regenerates both 81-file cohorts and the fallback families and takes longer. Retained gzip inputs are a convenience only; all cases and answers can be regenerated from the recorded seeds. See RESULTS.md for measured margins, SNAPSHOT.txt for official links, manifest.txt/handoff.sha256 for exact identities. Shell scripts need no network access.

Root confirmed the archived bundle hash, rebuilt the exact solver and independent threshold oracle, and matched every retained full-size witness in both transports.
