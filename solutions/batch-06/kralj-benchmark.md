# kralj: local and Kattis statistics

[Problem](https://open.kattis.com/problems/kralj) · [Public statistics](https://open.kattis.com/problems/kralj/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](kralj.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T17:33:20+00:00; verdict/rank observation finished 2026-12-11T17:33:39+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `582473808fe08e5fc340ce3fc379c472cd6d9782e47dcb3728d91a5db2037212`.
- Test cases reported: 13/13.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.37 s, #2 0.39 s.
- After: #1 0.04 s, #2 0.37 s.
- Speedup vs post-submission #2: 9.25×.

## Local validation notes, recorded before judging

Frozen submitted candidate SHA-256: `582473808fe08e5fc340ce3fc379c472cd6d9782e47dcb3728d91a5db2037212`.

# Kralj | offline only

Official open.kattis.com/problems/kralj statistics snapshot: current fastest 0.37 s, next 0.39 s, all languages; ordinary runtime ranking. No authentication, submissions or publication.

## Exact algorithm
Let c[i] be the number of elves whose given seat is i, and F[i] the number walking from seat i to i+1. Conservation gives F[i]-F[i-1]=c[i]-1. At least one edge has F=0: the last occupied seat is never passed while it is vacant, and no arrival occurs after it is filled. Thus all minimum-prefix cuts of the cumulative sum of c[i]-1 have flow zero for every arrival order. Cut after one of them: every elf must be placed at or after its given seat in the rotated line. Conversely any assignment in which an elf is available by its seat can be realized by sending elves in the order of their assigned seats: all earlier seats along its path are occupied.

At a dwarf of strength x insert all elves released at this seat. Use the weakest available elf strictly beating x, or the weakest available elf if none beats x. To exchange with any optimal schedule fixing the earlier seats, both the preferred elf and the elf originally assigned here are now available; swap their here/later seats. If the original elf won here, it is at least as strong as the preferred winner and cannot turn the latter's subsequent win into a loss. If the original elf lost here and the preferred elf wins, the added win offsets any possible single later loss. If nobody can win here, the substituted later elf is at least as strong as the preferred weakest elf. Thus the greedy assignment attains the optimum.

The active set uses a fixed hierarchy of unsigned occupancy bitsets, with up to 8 keys explicitly stored in each 8192-strength bucket and a bounded two-level intra-bucket bitset lazily allocated when the ninth key appears. At low maximal backlog an initial coarse grid is attempted, with one-way migration to the main representation if any bucket fills. Strengths in the instance are all distinct, so >= and > have identical answers at a dwarf strength. The last, long, arrival-free suffix may be solved without applying the dynamic greedy to all remaining dwarves: after all elves have arrived, any remaining permutation is feasible. For a suffix with R seats the optimal loss count is the largest prefix deficit (#dwarves less #elves, accumulated from strongest to weakest, including the empty prefix). This follows from Hall's theorem since the possible winning partners are nested; equivalently scan descending strengths and match each dwarf to a preceding uncommitted elf whenever possible. Per global-strength bucket, with delta the net deficit accumulated above it, d dwarves and e elves, delta+d bounds the maximum prefix deficit inside the bucket. Inspections with upper bound no greater than the known loss are skipped. Otherwise the bucket's exact possible excess over delta is d minus the maximum winning pairs internal to the bucket; within the bucket match any dwarf to its smallest available stronger elf, leaving unused elves in place if that dwarf cannot win. Update delta by d-e. The scan computes the exact global maximum.

O(N+U) worst-case time with fixed bucket universe U=122071, 8-slot small bags, at most 2 levels in a dense bucket, at most one global migration and at most one Hall suffix. Ordinary word operations only; default uses baseline x86-64 SSE2, or scalar when unavailable. Regular-file stdin may mmap if guarded by the final page boundary, with independent buffered fread fallback (e.g. pipes). Reads use memcpy for unaligned words. Boundaries 1 and 1e9, n=1 and permutations supported.

## Artifacts
- Frozen: kralj_final.cpp. GNU++23 judge flags: `export TMPDIR="$PWD/build/tmp"; g++ -g -O2 -std=gnu++23 -static -s -x c++ -DONLINE_JUDGE kralj_final.cpp -o build/native`. Alternate builds use -DSCALAR and -DALWAYS_READ. Local GCC 14.2.0, AMD EPYC 9V45.
- Separate std::multiset baseline (reference.cpp), and literal.cpp sending every permutation and computing positions directly, with no greedy, cut or matching assumption. check.py checks 3 official samples and 1400 small seeded orders (N up to 9, includes non-permutations, singleton, one-/two-origin, random, boundary-scale strengths, mixed whitespace). spot.py additionally runs 250 forced Hall/cut cases up to N=10 against literal permutations.
- make_families.cpp builds 23 full N=500000 tests using globally distinct strengths, broad random/dense/clustered values, permutations, complete concentration, alternating seats, jumps, shuffles, cycles, and degenerate wins. extra.py adds 13 maximum-size fog/late adversaries, coherent and shuffled dense lanes, concentrated bucket transitions, extreme values and mixed whitespace. All compare with a separately executed multiset reference.
- Detailed timings: finalbench.txt and final-extra.txt. The per-row columns are instance, reference answer, then CPU/wall milliseconds for baseline x86-64/default, forced scalar, and forced fread, in that order. Each family/variant has 7 executable launches on CPU6, normal file stdin and timed stdout discarded.
- Also checked five actual stdin pipes at maximum N (full-3/16/24/28/34) and the vector-extension branch with >16 MiB of padding on an independently known official sample. Forced-read timings above are regular-file fread, not a pipe-producer microbenchmark.
- Fourth build, both -DSCALAR and -DALWAYS_READ together: all 36 maximum-size reference comparisons passed, worst 7-launch elapsed median 34.945 ms (full-23). Raw rows: allfallback.txt. Conservative all-mode local margin 0.37/0.034945 = 10.59x, not a 20x gate and not a Kattis outcome. Default worst 24.103 ms (15.35x).

Root rebuilt the independent multiset oracle and verified all 36 maximum-size files in both transports under judge flags. Gate retains the 34.945 ms forced scalar/fread wall result.
