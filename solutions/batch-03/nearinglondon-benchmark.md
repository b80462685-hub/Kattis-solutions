# nearinglondon: local and Kattis statistics

[Problem](https://open.kattis.com/problems/nearinglondon) · [Public statistics](https://open.kattis.com/problems/nearinglondon/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](nearinglondon.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T04:43:07+00:00; verdict/rank observation finished 2026-12-11T04:43:41+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `62e4350c276a3c9e7d1a8b36d0cbec6adb11439293661866bab302ac8cba6e38`.
- Test cases reported: 29/29.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.53 s, #2 1.03 s.
- After: #1 0.05 s, #2 0.53 s.
- Speedup vs post-submission #2: 10.6×.

## Local validation notes, recorded before judging

# Nearing London: non-AVX-512 speed revision

Single-file candidate: nearinglondon_avx2.cpp. Parent candidate and original gate/source were not changed. No judge/auth/submission. Compile with `g++ -std=gnu++23 -O2 -static`; use `-DAVX2_TEST` to force the AVX2 route (with scalar fallback on a machine without AVX2), or `-DSCALAR_TEST` to force scalar.

## Exact changes

1. Trial divide the early small primes with exact cutoffs, using 8-lane blocks first so small smooth residuals quickly stop.
2. On late blocks use the prime-specific multiplicative inverse of each prime modulo 2^32, but compute the lane-wise minimum residue (represented with sign bit toggled for AVX2) across 64 primes. Compare against just the first prime's cutoff, which is an upper bound on the others because the primes increase. Only a potential hit does mask extraction and scalar verification against each actual cutoff. The analogous native AVX-512 path has 128-prime late blocks. No false negatives because valid divisibility implies the residue is below its own cutoff, hence also the common larger cutoff; false positives are rechecked.
3. Memoize exact factor lists of large odd residuals after stripping the first 64 odd primes. A hit requires equality of the whole residual, not only its cache index. The list references the immutable occurrence array during factorization. It has at most three factors (including multiplicity), since the least remaining possible prime is 317 and 317^4 > 1e9. This improves repeated residuals but the new validation includes distinct-only asymmetric semiprimes to avoid equating cache wins with a general speed guarantee. Range LCM and its invariants are unchanged.

Scaled Fermat and a fully enumerated exact base-2 pseudoprime shortcut were tried and rejected for mixed-case overhead; neither appears in the candidate. experiments/ preserves only the independent-number-theory data generator and result, not a dependency of the solution.

## Checks and workloads

checks.txt records the exact official sample, 1,800 independent Python math.lcm cases in every dispatcher mode, all queries on the full-size predecessor comparisons, and maximum-width output test. `more.py` adds deterministic legal 100k/100k inputs with independent asymmetric semiprimes (all 100k distinct), alternative mixed semiprimes (also distinct), and high-popcount Fenwick left endpoints. It also recombines the preexisting medium/nested exponent families with these query distributions. All generated inputs are offline, not inferred judge data.

`timings.txt` contains sequential seven-run wall/CPU measures for the prior suite and the independent distinct families. `extra.txt` contains the added medium/nested query stresses. These are local results, with no calibrated relation to the judge score.

Replay from the parent nearinglondon directory:

    g++ -std=gnu++23 -O2 -static test20/avx2_replay/nearinglondon_avx2.cpp -o /tmp/nl-redo-final-native
    g++ -std=gnu++23 -O2 -static -DAVX2_TEST test20/avx2_replay/nearinglondon_avx2.cpp -o /tmp/nl-redo-final-avx2
    python nearing_verify.py /tmp/nl-redo-final-avx2
    python test20/checkextra.py /tmp/nl-redo-final-avx2
    python nearing_verify.py /tmp/nl-redo-final-avx2 generate
    python test20/stress.py
    python test20/avx2_replay/more.py
    python bench.py /tmp/nl-redo-final-avx2 nl-*.in /tmp/nl-test-*.in /tmp/nl-redo-*-highpop.in

Earlier source and gate archived. Root replay exact GNU++23 -O2 static judge-style flags: 1,800 independent LCM cases, all 22 full-size outputs match on native and forced AVX2. Worst root median 27.2 ms native / 28.0 ms forced AVX2; gate uses the largest root/worker median. Public .53 s is not a matched benchmark.
