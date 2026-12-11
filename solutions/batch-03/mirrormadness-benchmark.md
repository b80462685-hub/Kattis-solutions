# mirrormadness: local and Kattis statistics

[Problem](https://open.kattis.com/problems/mirrormadness) · [Public statistics](https://open.kattis.com/problems/mirrormadness/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](mirrormadness.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T06:03:14+00:00; verdict/rank observation finished 2026-12-11T06:03:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `5946ccb7d944ff0cdb4e7df6dd78a1898c4eec3b80b95ce40fbab1cc36cfe77a`.
- Test cases reported: 21/21.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.27 s, #2 0.31 s.
- After: #1 0.03 s, #2 0.27 s.
- Speedup vs post-submission #2: 9×.

## Local validation notes, recorded before judging

# Mirror Madness: separate offline variant

The approved original, its status and its gate were left untouched. No judge submission or authentication was attempted. The [official statement](https://open.kattis.com/problems/mirrormadness) gives a 7-second CPU limit; the [public statistics](https://open.kattis.com/problems/mirrormadness/statistics) still listed 0.27 s first and 0.31 s second when checked.

## What changed

Sweep even columns directly using lists of vertical edges. Each vertical edge toggles the two incident horizontal edges in a dense active set. Every boundary lattice point with exactly one odd coordinate is enumerated once: vertical-edge points at even x, active horizontal-edge points at odd x. Traversal ordering at a single x does not matter because two distinct points at the same x cannot be on the same diagonal. Along each nonsingular diagonal, intersections in x order alternate entrance and exit of the polygon, so consecutive pairs are exactly the feasible laser segments. Coordinates on a hit wall are integral, with one even coordinate and one odd coordinate, and the integer diagonal distance to the next such wall preserves this condition. The ray never hits a vertex.

**Directed-residue invariant.** For the current direction (dx,dy), the odd residue dx*x − dy*y modulo 4 is constant along a flight. Reflection flips the sign of the even wall coordinate in that expression, changing it by a multiple of 4. Thus its value always equals sx − sy modulo 4. At any boundary point, the inward normal sign is fixed; the remaining direction sign is uniquely determined by the odd tangential coordinate and this residue. Therefore a diagonal pair has exactly one direction for the starting orbit parity: it points right if its corresponding x−y or x+y intercept is congruent to sx−sy, and left otherwise. This permits **one directed successor per point** instead of two undirected links, packed together with the point in 8 bytes. Returning to the starting point guarantees returning to the starting state. Repetition takes a geometric series of buffer copies; rectangles use direct wall distances.

The counters are sized by the perimeter: at most 500,000 boundary points and horizontal span at most 500,000; differences of either diagonal intercept from the corresponding starting-point intercept are at most 500,000 by the shorter boundary arc. The algorithm is linear in perimeter plus output, with bounded arrays. Input and output use portable standard I/O plus little-endian word arithmetic (the measured build was x86-64).

## Verification and timing

- Both official sample outputs exact.
- 1,330 randomly generated simple orthogonal polyomino polygons matched an independent full-edge-scan ray tracer byte for byte. Cases vary cyclic listing, positive/negative translation up to close to 1,000,000, both starting-wall orientations and bounce count.
- Nine maximum-output cases (500,000 actual lines, 7.50–7.75 MB each) matched the original byte for byte: regular comb, transposed comb, irregular comb, diagonal staircase and transpose, full square, long-orbit rectangle, offset notch, skinny inward notch. The large staircases have 499,996 vertices; the comb perimeter is 999,992 and the staircase perimeter is 1,000,000.
- Seven file-fed trials per family and binary, GCC 14.2.0 GNU++23 -O3 static on AMD EPYC 9V45. CPU is the child user+sys time measured with wait4. Every pipe run drained all output bytes, with no truncation. Full min/median/max from the comparison with the old approved source are in final-bench.txt; /tmp/mm7 is this source, /tmp/mm5 is an intermediate variant, /tmp/mm1o3 is the approved source with identical compiler settings.

| Family | Original pipe CPU median | Variant pipe CPU median | Variant pipe wall median |
|---|---:|---:|---:|
| comb | 21.13 ms | 12.46 ms | 14.04 ms |
| comb transposed | 13.85 ms | 12.40 ms | 14.06 ms |
| frame | 10.57 ms | 7.61 ms | 9.13 ms |
| irregular | 9.58 ms | 9.05 ms | 10.43 ms |
| notch | 8.38 ms | 6.29 ms | 7.79 ms |
| rectangle | 6.69 ms | 5.75 ms | 7.27 ms |
| square | 3.66 ms | 3.38 ms | 4.80 ms |
| staircase | 15.70 ms | 14.20 ms | 15.83 ms |
| staircase transposed | 15.65 ms | 14.01 ms | 15.50 ms |

Worst family median with actual pipe output was 14.20 ms CPU (19.0× local headroom against 0.27 s) or 15.83 ms wall (17.1×); the CPU measurement narrowly misses the exact 13.50 ms / 20× line. Output directed to /dev/null had a worst family median of 13.10 ms CPU (20.6×), but is not the preferred estimate. Wall-time outliers up to 38.66 ms indicate environmental noise; the table uses family medians rather than selecting fastest runs. No measured judge speedup.

```sh
g++ -std=gnu++23 -O3 -static -s mirror_sweep.cpp -o /tmp/mm7
g++ -std=gnu++23 -O3 -static -s ../mirrormadness.cpp -o /tmp/mm1o3
for i in 1 2; do /tmp/mm7 <sample$i.in | diff -u sample$i.ans -; done
python test.py random /tmp/mm7
python test.py generate /tmp/mm-cases
python test.py bench /tmp/mm-cases /tmp/mm1o3 /tmp/mm7
```

# Mirror Madness: packed sweep

This is a new offline variant of `../opt_sweep/mirror_sweep.cpp`. The approved original and its gate were not changed. No judge submission or login. The [public problem](https://open.kattis.com/problems/mirrormadness) permits perimeter 1,000,000 and 500,000 outputs; the incumbent display used for local comparisons is 0.27 s.

## Exact changes

- Emit a length-two horizontal edge's sole boundary hit directly by marking the incident vertical edge at its left end. These edges never enter or leave the active set. Bits packed into the existing vertical records indicate which endpoints supply midpoints and which endpoints belong to longer edges. For an all-short horizontal section, no dynamic active-set updates are needed. All vertical points at an even x are processed before any midpoints at x+1, so diagonal pairing order is unchanged.
- Decode coordinate pairs with SSSE3. A byte-classification mask identifies digit runs, then a shuffle right-aligns the two magnitudes for pairwise decimal arithmetic. The canonical six-digit path uses precompiled shuffles; the variable-width path uses exact lookup descriptors. Wider whitespace is scanned in parallel over 32 bytes. These fast paths verify separators, minus signs, digit runs and token ends; scalar parsing is used for unmatched layouts.
- Write a signed pair of six-digit coordinates using two word stores; all other magnitudes/signs use the exact previous integer formatter. Period detection, replay and the geometric successor invariant are unchanged.

The parity/diagonal correctness argument is in `../opt_sweep/README.md`. Array bounds are unchanged apart from input lookahead padding and small lookup tables. This variant targets x86-64 with SSSE3.

## Verification

- Both official sample outputs exact.
- 2,653 independent small full-edge ray-tracing oracles. Of these, 1,323 additional cases vary decimal-width thresholds, signs, CRLF, tabs, no trailing newline, and unusually wide whitespace.
- 23 full-output fixtures, each with 500,000 emitted lines. These combine the prior nine shapes with translated/transposed staircases and combs, CRLF, and an 11 MB tab/space variant. The full outputs match the older exact sweep; the tab/space output is compared with the canonically formatted equivalent.
- Five of these max cases also independently passed a sorted-diagonal tracer that stores both predecessor/successor candidates, follows the explicit direction, and reflects by the hit edge orientation. It does not use the directed-residue rule, the sweep, or period copying.

## Reproduce

Compiler: GCC 14.2.0, GNU++23 `-O2 -static`; measured on AMD EPYC 9V45. The benchmark runs the prior sweep and release alternately, draining stdout to EOF and measuring child CPU and end-to-end wall separately, with 15 trials per executable and fixture/destination.

```sh
g++ -std=gnu++23 -O2 -static -s ../opt_sweep/mirror_sweep.cpp -o /tmp/mmr0
g++ -std=gnu++23 -O2 -static -s mirror_packed.cpp -o /tmp/mmrdeliver
for i in 1 2; do /tmp/mmrdeliver < sample$i.in | diff -u sample$i.ans - || exit; done
python ../opt_sweep/test.py random /tmp/mmrdeliver
python extra.py oracles /tmp/mmrdeliver
A=/workspace/shared/mirror_revisit_inputs
B=/workspace/shared/mirror_revisit_extra
python ../opt_sweep/test.py generate "$A"
python extra.py generate "$B"
python large_oracle.py /tmp/mmrdeliver "$A"/{staircase_transposed,irregular,rectangle}.in "$B"/{cross-zero,stair-tabs}.in
python bench.py /tmp/mmr0 /tmp/mmrdeliver "$A" "$B" 15
```

## Release timings

Full forward and reverse fixture-order runs are recorded in `release-bench.txt` and `release-bench-reverse.txt` (use `MIRROR_REVERSE=1` for the latter). Each cell is the end-to-end pipe wall median in ms; no best-of-run substitution.

| Fixture | Prior sweep, forward | Packed, forward | Prior sweep, reverse | Packed, reverse |
|---|---:|---:|---:|---:|
| Original transposed staircase | 15.44 | 11.71 | 16.42 | 12.24 |
| Tab/space staircase | n/a | 14.79 | n/a | 16.03 |
| Mixed-sign staircase | 16.66 | 14.40 | 15.22 | 12.83 |
| Maximum 8 MB full-negative transposed staircase | 18.74 | 17.02 | 16.04 | 11.59 |

The ≤16 ms wall target was not replicated across all stress families and both runs. First-pass maximum was 17.02 ms (15.86× below the public 0.27 s). Reverse-order maximum was 16.03 ms (15.63 ms on standard coordinate formatting). In both orders, 22 of 23 fixtures were below 16 ms. Forward and reverse transposed-staircase CPU medians fell from 13.86 to 10.14 ms and from 14.76 to 10.56 ms, respectively. Neither public/local comparison predicts an on-judge result.

Earlier source and gate archived. Root replay exact GNU++23 -O2 static flags: two official sample outputs, 2,653 independent small oracles, five independent full traces, and 23 full-output reference comparisons with nine repeated timings. Worst wall median 15.94 ms.
