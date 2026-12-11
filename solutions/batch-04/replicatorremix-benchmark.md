# replicatorremix: local and Kattis statistics

[Problem](https://open.kattis.com/problems/replicatorremix) · [Public statistics](https://open.kattis.com/problems/replicatorremix/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](replicatorremix.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T12:22:14+00:00; verdict/rank observation finished 2026-12-11T12:22:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f136dae6b2ca78a8ffb676e7c8ce58865b75024492c0799e4a589c54b3c7bd88`.
- Test cases reported: 67/67.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 4.
- Before: #1 0.26 s, #2 3.25 s.
- After: #1 0.02 s, #2 0.26 s.
- Speedup vs post-submission #2: 13×.

## Local validation notes, recorded before judging

# Replicator Remix: optimal stochastic control by ranked partitions

[Official statement](https://open.kattis.com/problems/replicatorremix) · [official statistics](https://open.kattis.com/problems/replicatorremix/statistics). Public snapshots fetched via anonymous CLI, 2026-12-11 UTC. Ordinary noninteractive, single-case numeric-output problem. Saved all-language and C++ runtime leader: **0.26 s** (the following existing entry is 3.25 s). This report uses **0.26 s**, not 3.25 s, as its baseline. No credentials, submission, judge result or repository push.

[Frozen original GNU++23 source](replicatorremix.cpp), 2,163 bytes; SHA-256 **f136dae6b2ca78a8ffb676e7c8ce58865b75024492c0799e4a589c54b3c7bd88**. Optimality, rank calculation, finite precision and complexity proof (local proof notes).

**Local screen:** across every timed build, input route and family, maximum median whole-process wall **9.6589 ms**, 26.92× the 0.26 s baseline; maximum median CPU **9.313 ms**. Both routes clear the 20×/13 ms screen. These are local measurements, not judge timings. No artificial delay; very small inputs terminate immediately and may round to zero on a two-decimal display. A displayed zero would not imply a verified numeric savings ratio.

## What changes the algorithm

The least frequent present label should always be discarded. This follows by majorization for every finite time horizon, not just a one-step comparison of expected progress. Geometric waiting removes retries and empty labels. The resulting recurrence transfers one item from the smallest group to one of the other occupied groups. All inputs across all k reduce to a single normalized expectation per multiplicity partition; a majority admits the exact closed form k(n−maximum). For the nontrivial DP, arithmetic ranks avoid hashing profiles or copying count vectors. Batching all consecutive tails of ones and twos turns nonlocal-looking transitions into contiguous-array weighted sums.

## Independent checks

- All **3 official samples**. The all-distinct n=k=5 output is 14.583333333333 versus 14.5833333333333.
- **12,369 labelled states** for every 1≤n≤10, 1≤k≤6. The literal oracle includes *every* legal discard action and *every* equally likely labelled draw. Untruncated optimum is bracketed between Bellman iterates seeded by zero and the fixed-target strategy, interval width ≤1e−10. Compared all labelled states to candidate output for 440 distinct n,k,canonical-profile combinations. Worst deviation outside the computed floating interval 3.34e−13. See replay/bellman.py and .log.
- **All 6,639,348 count partitions for every legal n=1…60**, including all 966,467 at n=60, compared against a separate long-double post-discard Markov solver (after a uniform draw physically re-sort counts; remove a smallest; eliminate exact self-loops). Its states have *n−1* items, transitions are keyed by explicit cumulative-sum-bitset profiles in a hash map and it uses no candidate rank or majority shortcut. Candidate internals were dumped by replacing just its final print with fwrite of the completed DP, using all-distinct input. For n=1,2 direct outputs were checked. Maximum normalized absolute discrepancy **9.238e−14**, relative **2.164e−15**; see replay/fulloracle.cpp and replay/exhaust.py/.log. Across k≤100 the largest absolute discrepancy is under 9.24e−12 before printing.
- Target/rank arithmetic independently checked for **28,627 partitions / 102,509 transitions** through n=30 by literal tuple transformation. A separate nested-partition enumeration obtains file expectations on the 411 timed fixtures; ordinary production builds, with no instrumentation, check those end to end.
- **548 ASan+UBSan process checks**: every timed fixture and another 137 maximum-n cases after independent beverage relabelling, shuffled order, CRLF and no final newline. No diagnostics. LeakSanitizer disabled for the sandbox, not address/UB checking.

## Timings

2026-12-11 UTC; AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -static -s, no architecture-specific flags. Forced portable variant additionally uses -fno-tree-vectorize; neither build uses target-specific intrinsics. Pinned to logical CPU 4. Each input measured in 11 independently shuffled rounds. Whole process including startup, scanf, computation and printing; actual file and subprocess pipe; all outputs checked. No discarded measured runs. 411 fixtures × 11 × 2 builds × 2 routes = **18,084 fresh processes**.

| Build and stdin | Largest family median CPU | Largest family median wall | 0.26 s / wall |
|---|---:|---:|---:|
| GNU++23 file | 9.313 ms | 9.6589 ms | 26.92× |
| GNU++23 pipe | 8.611 ms | 8.7460 ms | 29.73× |
| No auto-vectorization file | 8.726 ms | 8.8422 ms | 29.40× |
| No auto-vectorization pipe | 8.680 ms | 8.8332 ms | 29.43× |

411 unique n,profile cases cover every legal n, including 137 n=60 cases: all distinct, all equal, tied groups, majority boundaries, balanced and imbalanced multiplicity, various sizes of the collapsed 1/2 suffix block and random compositions. k is chosen from the number of present types through 100. Full outputs and target ranks in replay/expected.tsv; fixtures, raw repetitions and medians are preserved.

## Replay

From this directory (GNU++23, Python with NumPy):

    export TMPDIR="$PWD/replay/tmp"; mkdir -p "$TMPDIR"
    sha256sum replicator.cpp
    g++ -std=gnu++23 -O2 -static -s replicator.cpp -o replay/prod
    g++ -std=gnu++23 -O2 -static -s -fno-tree-vectorize replicator.cpp -o replay/scalar
    g++ -std=gnu++23 -O2 -static -s replay/fulloracle.cpp -o replay/fulloracle
    python replay/rankcheck.py
    OPENBLAS_NUM_THREADS=1 python replay/bellman.py
    OPENBLAS_NUM_THREADS=1 python replay/exhaust.py
    OPENBLAS_NUM_THREADS=1 python replay/fixtures.py
    python replay/sanitize.py
    taskset -c 4 python replay/bench.py

The existing independent answer arrays are also present in replay/tmp, with per-n discrepancy and sizes in replay/exhaust.log. The concatenated float64 buffers (rounded from long double oracle evaluations) hash to 1dacdcbb0df11f6062c5c47c852fb99b583e50a34bc68cf1c0815a97f0b906a3. replay/enum.cpp and replay/block.cpp are development versions, not the freeze.

## Independent root replay

The exact frozen SHA was rebuilt under Kattis GNU++23 -O2 static flags. Matched all 411 normal production inputs against separately produced expectations, with maximum absolute discrepancy 1.01e-11. The proof of the majorization coupling, recurrence and rank-block transitions was reviewed. The conservative whole-process local wall gate is 9.7 ms against the vetted 0.26 s incumbent; not a judge result.
