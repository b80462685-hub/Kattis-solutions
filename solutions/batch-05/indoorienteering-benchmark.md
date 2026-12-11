# indoorienteering: local and Kattis statistics

[Problem](https://open.kattis.com/problems/indoorienteering) · [Public statistics](https://open.kattis.com/problems/indoorienteering/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](indoorienteering.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T15:53:00+00:00; verdict/rank observation finished 2026-12-11T15:53:42+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `73901d025d44043a7672f82a4105c355ecdbd5b8ce75a96da4a97d63ea1714e7`.
- Test cases reported: 51/51.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.42 s, #2 0.45 s.
- After: #1 0.03 s, #2 0.42 s.
- Speedup vs post-submission #2: 14×.

## Local validation notes, recorded before judging

# Indoor Orienteering — verified local speed screen

[Official statement](https://open.kattis.com/problems/indoorienteering) and [runtime statistics](https://open.kattis.com/problems/indoorienteering/statistics). This is an ordinary batch decision problem: does a Hamiltonian cycle through all 2–14 locations have exactly the requested metric length? The all-language public #1 in the saved snapshot is **0.42 s**, #2 **0.45 s**. The baseline below is the faster 0.42 s. No authenticated operations, submission or GitHub push by this lane.

Frozen `indoorienteering.cpp`, SHA-256 `73901d025d44043a7672f82a4105c355ecdbd5b8ce75a96da4a97d63ea1714e7`. Exact GNU++23 build with GCC 14.2.0, `-g -O2 -static` and judge link flags; see `build.sh`. Scalar, no CPU-specific compiler flags or instructions required.

## Algorithm

Use location 0 as an anchor. For the other locations write p(i)=d(0,i) and define the savings s(i,j)=p(i)+p(j)−d(i,j). Removing the anchor turns the cycle into a free-endpoint path through the other n−1 locations. Its original cycle length is exactly **2Σp(i) minus its n−2 edge savings**. Subtract a common baseline and divide by the gcd of the savings differences; these operations preserve exact feasibility after adjusting the requested total.

A subset/last-vertex DP gives exact minimum and maximum path savings. If the target lies within 63 of an extremum, a second DP tracks each attainable integer slack in one 64-bit word. Otherwise split a path through a middle vertex into two disjoint arms of balanced size, each at most six vertices besides the middle. Generate all attainable arm sums by endpoint; append its last edge to the middle. A path exists exactly when one arm sum is the target minus a complementary arm sum. Both distinct vertices and endpoint compatibility are enforced by the masks. Hashes only choose a bucket; full 64-bit equality is required. Crowded buckets switch to a different mixer and, if still dense, ordered exact lookup. Frequent equal four-point sums trigger exact deduplication of partial lengths.

Additional rejection tests use only necessary conditions: a cycle selects n distinct raw edges; if almost all have one residue, at most one exceptional edge can alter the total; a small set or short circular interval of edge residues restricts all n-edge sums; a separated handful of exceptional weights can be enumerated with exact remaining min/max bounds. Failure to find a rejection certificate always continues to the exact path solver. The n=2 doubled-edge case is handled separately. Signed 64-bit arithmetic covers all n≤14, L≤10^15 inputs.

## Tests

- **2 official samples** and **900** small randomly generated legal metrics, exhaustively checking original tour permutations with all vertices distinct.
- **65** intermediate instances, n=9–13, including odd/even split sizes, independently checked.
- **205 maximum n=14 cases.** A separate oracle enumerates permutations of each complementary half, evaluates each half directly in the *original* distance matrix by walking its vertices, sorts both lists, and tests sums with two pointers. It uses neither the savings transform, optimized DP generator, modular filters, hash buckets nor duplicate compression. Random wide costs, near-extremum and planted lengths, line/tree/cycle/Manhattan/Hamming metrics, repeated and almost-additive lengths, thin high-bit perturbations, deliberately unfriendly multiply-hash spacing and relabelled clusters included. All 205 outputs matched. Among them 44 additionally passed a separate raw-cost lattice/bitset oracle, with 23 complete achievable-length bitset runs.
- **26** independent closed-form tests at L=10^15 and L=10^15−1, n=2 through 14, with CRLF, irregular whitespace and no final newline. **270** original-oracle results replayed on an additional build disabling the modular prefilters and near-extremum bitset, thus testing the exact fallback without relying on those optional shortcuts.

## Performance

AMD EPYC 9V45; regular-file stdin; independent fresh process per measurement; CPU is child user+system. Isolated CPU 0, 11 executions of **each of the 205** maximum cases (2,255 runs): maximum family median **14.765 ms CPU / 14.8728 ms wall**, both on a perturbed planted target in a 3D Manhattan metric. Relative to 420 ms these are **28.45× CPU / 28.24× wall**.

A separate five-run-per-family pass on CPU 2 had up to **16.247 ms CPU / 36.2458 ms wall** under wall-clock contention. The CPU margin there was **25.85×**; the contended wall-clock margin was **11.59×**. Use **16.247 ms** as a conservative local CPU gate. These are local results, not Kattis runtime, rankings or a universal hardware-independent bound.

Raw timings: `final205.json` and `compact.json`; exact inputs and expected answers: `cases/`, `middle/`, `limits/`; hashes and methodology: `screen.json`. Replay: `./build.sh; python verify.py small; g++ -O2 -std=gnu++23 oracle.cpp -o oracle; python verify.py oracle; python limits.py; python forced.py; python bit_audit.py; CORE=0 REPS=11 python bench.py`.

Root replay verified 592 archived digests and 270 independent answers in both judge-style file and stdin-pipe modes. The archived 36.246 ms contended wall result is used for conservative screening.
