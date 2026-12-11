# alwaysknowwhereyourtowelis: local and Kattis statistics

[Problem](https://open.kattis.com/problems/alwaysknowwhereyourtowelis) · [Public statistics](https://open.kattis.com/problems/alwaysknowwhereyourtowelis/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](alwaysknowwhereyourtowelis.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T03:13:31+00:00; verdict/rank observation finished 2026-12-11T03:14:37+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `d2aa0e5c388f2f6c690bebb6db9b151d3a24ff35925fcdb7e05f8ee0ea78e32a`.
- Test cases reported: 54/54.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.54 s, #2 0.55 s.
- After: #1 0.01 s, #2 0.55 s.
- Speedup vs post-submission #2: 55×.

## Local validation notes, recorded before judging

# Always Know Where Your Towel Is

Original offline candidate: `towel.cpp` (GNU++23, static). [Kattis statement](https://open.kattis.com/problems/alwaysknowwhereyourtowelis) and [public time listing](https://open.kattis.com/problems/alwaysknowwhereyourtowelis/statistics). (Nle42), sum at most (2^N-2), public per-case limit 4 s; the fastest listed entry on the observed statistics page was 0.54 s. No submission was made.

## Correctness

Each active value is an exact signed sum of a disjoint set of original values, all divided by a common positive scale. Each singleton starts with itself as its positive support. Taking a positive difference of two active values unions one positive support with the other's negative support; dividing all retained values by one common divisor merely changes the scale. Whenever discarding values or replacing them by differences, the code checks that the new total is still at most (2^{k}-2) for the new active count (k). The pigeonhole promise is therefore preserved, rather than assuming that a specific old equality survives. Two different subsets of active values with the same sum give a nonzero signed relation after cancelling their intersection. The stored disjoint supports recover two different original subsets, with the same positive original sum.

Tiny subset probes, bounded signed search, and birthday sampling accelerate common cases. The main dense-instance accelerator is a four-list adaptation of [Wagner's generalized birthday search](https://people.eecs.berkeley.edu/~daw/papers/genbday.html): enumerate ternary signed combinations of four disjoint groups, join opposite residues in each pair of groups, and match the exact sums of the two pairs with opposite signs. The modulo step is only a filter; the actual equality and nonzero support are required. The cap, partition choice, and modulus affect only which equalities can be found by the accelerator, never whether a reported result is valid.

The deterministic fallback counts all subsets exactly. For a test value (t), let (C(t)) count sums at most (t), with (C(-1)=0), and set (D(t)=C(t)-(t+1)). Initially (D(-1)=0) while (D(S)=2^k-S-1>0), where (S) is the active total. Bisect while retaining endpoints with (D(l)le0<D(r)); this does not require (D) to be monotone. At adjacent endpoints (t-1,t), (D(t)-D(t-1)ge1), so there are at least two subsets summing exactly to (t).

For fast exact counts near geometric inputs, use the idea of splitting off the near-dyadic suffix, as in [Jin–Wu, ICALP 2024](https://drops.dagstuhl.de/entities/document/10.4230/LIPIcs.ICALP.2024.94). This implementation uses the errors computed directly from the actual suffix and fits an integer step (b). Index the high subsets by their binary mask (q). If the selected suffix starts after a prefix of total (P), write its weights as (b2^j+e_j), and let (E_-,E_+) be the total negative and total positive errors. Every subset using high mask (q) sums within ([bq+E_-,bq+E_++P]). Consecutive ranges of masks wholly below or above the threshold can thus be counted or excluded immediately. For each ambiguous mask, the two ordered lists of prefix-half sums give its exact count by two pointers (or one ordered list with binary search for small prefixes). If either half-list has a duplicate, it already supplies a witness. Reconstruction after bisection scans the ambiguous masks for exact pairs; only the last wholly-counted mask could achieve the boundary and then only with the full prefix, which is checked explicitly. Taking the entire instance as the prefix is always a valid fit, so the exact fallback is available with the standard (O(2^{k/2}log S)) meet-in-the-middle time bound. No assumed density or success probability is needed for correctness.

## Reproduction

```sh
g++ -std=gnu++23 -O2 -Wall -Wextra -Wshadow -static -s towel.cpp -o towel
g++ -std=gnu++23 -O2 -static -s -DWITNESS towel.cpp -o towel-witness
g++ -std=gnu++23 -O2 -static -s -DWITNESS tmp-profile.cpp -o towel-profile
g++ -std=gnu++23 -O2 -static -s -DWITNESS -DFORCE_COUNT tmp-profile.cpp -o towel-count
g++ -std=gnu++23 -O2 -static -s reference.cpp -o reference
python verify.py
python bench.py ./towel-profile
python adversary.py ./towel-profile
python retime.py
```

The Python checks sum the two original-index witnesses independently; the small cases also enumerate all subset sums. The independent C++ reference enumerates and sorts raw untransformed half sums and counts all representations of the reported total. The instrumented version only reports witnesses and stages or forces the exact fallback for testing. CPU and fresh-process wall times are logged separately on an AMD EPYC 9V45 with GCC 14.2.0. Comparing local time to the public 0.54 s is a screening ratio, not a judge-speed comparison.

## Final evidence

The three official sample inputs returned valid totals 12, 3, and 53. All 3,500 small exhaustive-oracle cases and 2,225 structured/random cases passed. The former battery was additionally rerun for 800 cases with the deterministic route forced, and for 600 cases under ASan+UBSan (sandbox-incompatible leak detection disabled). The separate full MITM target-count oracle verified every output of the 21-case repeat-timing set. Five targeted forced-fallback instances also completed with witnesses, worst 0.500 s wall in the final rerun.

In thirteen fresh processes per repeat fixture, the worst median CPU was 7.389 ms and the highest CPU / wall readings were 8.624 / 8.771 ms. The sorted/near-dyadic cases with two representations took about 0.4 ms median CPU; max-size nearly-equal cases took about 4.1–4.4 ms. This gives a 62.6× screening ratio even against the maximum repeated CPU time. In the unpinned one-pass exploratory sweep, isolated CPU readings crossed 27 ms (maximum 33.641 ms); the two largest spikes did not reproduce (2.603 / 3.786 ms maximum on thirteen reruns). Logs disclose both; there is no worst-input or judge-time 20× guarantee. None of the 2,225 ordinary structured/random tests needed the full fallback.

Root replay using exact GNU++23 -O2 static flags: three official sample inputs, 1,000 exhaustive-sums checks plus existing structured oracles, and 21 repeat families independently confirmed with MITM, worst root wall median 7.108 ms. Gate conservatively includes the worker's worst repeated wall time when larger.
