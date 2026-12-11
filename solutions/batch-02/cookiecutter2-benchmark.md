# cookiecutter2: local and Kattis statistics

[Problem](https://open.kattis.com/problems/cookiecutter2) · [Public statistics](https://open.kattis.com/problems/cookiecutter2/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](cookiecutter2.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T00:12:58+00:00; verdict/rank observation finished 2026-12-11T00:13:45+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `72c74de0c4e1dfd6e57ff53a80d6feb9a13b07cc94ec307070ab4b519c1289cb`.
- Test cases reported: 70/70.
- Judge runtime: 0.35 s.
- Runtime rank: 1.
- Shortest-code rank: 4.
- Before: #1 1.05 s, #2 1.81 s.
- After: #1 0.35 s, #2 1.05 s.
- Speedup vs post-submission #2: 3×.

## Local validation notes, recorded before judging

# Cookie Cutter 2 • local speed candidate • 2026-12-10 UTC

Original standalone C++17. Slide any useful cut until it touches a chip,
then sweep directions through that chip. Chip-count changes occur only
at pair directions; the swept area can also have an interior extremum
when the pivot is the midpoint of the square chord. On opposite sides
that makes the sector's area constant; on adjacent sides the direction
is the reflection of the corner-to-pivot vector about a coordinate axis.
The implementation includes all such directions and square corner
directions, and may award all co-linear chips to either tested side.

Encode exact direction order using rounded scaled octant slopes:
distinct fractions of denominators <=9999 differ by at least
1/9999^2, strictly more than one key unit at scale 2^27.
Coarse angle buckets are sorted only if their chip count and area can
improve the incumbent. A bucket has angular width below 1/255 radians,
and a rotation by angle delta changes area fraction by at most delta:
each swapped wedge has radius at most sqrt(2) times the square side,
and the signed area change is bounded by the larger swapped wedge.
These facts make pruning deterministic, including ties.

Official sample returned 0.375. A rational square-clipping oracle
validated 1,750 final-source random small instances. Twelve 3,000-chip
full-size families were cross-checked against an independent unpruned
radix-sweep implementation. Over 9 trials per family, worst local
median was 0.08980 s on a two-line near-collinear workload; three
uniform medians were 0.07096–0.07487 s. Other medians ranged
0.04705–0.08157 s; slowest trial 0.09342 s. GCC 14.2.0 C++17 -O2
plus source O3 pragma on AMD EPYC 9V45. Includes process startup and
input/output, not a direct measurement on Kattis hardware.

Official [all-language table](https://open.kattis.com/problems/cookiecutter2/statistics)
fetched Dec 10 UTC: #1 1.05 s, #2 1.81 s. Worst local median meets the
0.13125 s prefilter. Only a judge result can establish #1 and 6×.
