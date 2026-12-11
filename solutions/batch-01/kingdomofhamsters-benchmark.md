# kingdomofhamsters: local and Kattis statistics

[Problem](https://open.kattis.com/problems/kingdomofhamsters) · [Public statistics](https://open.kattis.com/problems/kingdomofhamsters/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](kingdomofhamsters.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T21:02:26+00:00; verdict/rank observation finished 2026-12-10T21:02:57+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `99372c00656aa2c4e4718e8ef3a393a20892a05b55f4f98a9a87aa59b1d08803`.
- Test cases reported: 30/30.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.47 s, #2 0.48 s.
- After: #1 0.03 s, #2 0.47 s.
- Speedup vs post-submission #2: 15.7×.

## Local validation notes, recorded before judging

# Kingdom of Hamsters: local speed validation (2026-12-10 UTC)
Official statement: https://open.kattis.com/problems/kingdomofhamsters
All-language public leaderboard https://open.kattis.com/problems/kingdomofhamsters/statistics sampled ~20:21 UTC: #1 0.47 s, #2 0.48 s, displayed. Three-times target against incumbent = 0.1567 s.

Original C++17 computes a provably sufficiently accurate answer (not an exact optimum, but meets the problem's 0.1% tolerance). Let D be the larger coordinate span and let epsilon = 0.00019 D. Greedily retain a chord for each convex boundary chain of length L and turn range theta with L theta <= 4 epsilon and theta <= 1.5 radians. The perpendicular displacement from the chord is at most L theta/4: its directional slope along arc length varies by at most theta, starts/ends at displacement zero, and bounding displacement both forward and backward gives the factor 1/4. The angle cap ensures projection is monotonic onto the chord segment rather than the infinite line. Insert the forced vertex as a chord split for this argument; the bound on both subchains still holds because both length and turn range decrease. Thus replacing five free vertices of an optimal hexagon by their projected points on these chords loses at most 10 epsilon, keeping the forced vertex exact. For projected vertices on a common chord, their ordered parameters form a simplex; the perimeter is convex in these parameters, so some ordered endpoint assignment achieves at least the projected perimeter. The code need not store the split: any resulting repetitions of the forced vertex at the start or end can be dropped, and the remaining non-forced vertices repeated adjacently to pad the path without changing perimeter. Repeated vertices anywhere are allowed by the DP; every resulting tuple describes a polygon on at most six distinct original vertices containing the forced vertex, and inserting missing vertices cannot decrease its perimeter. The true answer is >= 2 D, so the loss is at most 0.00095 of it. Standard floating computations have large slack against the 0.001 requirement.

For each forced vertex, split the retained cycle at the vertex three edges away. Two max-plus passes in each orientation give the best 3-edge path to every retained endpoint. Divide-and-conquer uses monotone argmax: for convex cyclic a <= b <= c <= d, the crossing segments ac and bd have sum at least ad+bc by triangle inequalities at their intersection. The crossing property plus diagonal repeats yields monotone smallest maximizing predecessors. Layer complexity O(m log m) and total O(n m log m + m^2), using m retained vertices. The number m is uniformly modest: rejected arc extensions have total lengths <= 2 perimeter, turn sums <= 2pi, and each balanced-product rejection has sqrt(L theta) > sqrt(0.00076 D). Cauchy–Schwarz and perimeter <= pi sqrt(2) D imply fewer than 272 product rejections, plus at most four angle-only rejections and the final chord.

Samples 2/2 agree to 1e-8 absolute. Independent Python oracle exhaustively enumerated all six-subsets for 425 small convex polygons and used separate full quadratic-per-forced-vertex path DP for 10 medium cases, including skinny and collinear-boundary cases; all passed, worst observed relative loss 0.0000351. Four 2,000-vertex (maximum) tests: near-regular large circle 10.6–13.1 ms wall, thin ellipse 3.0–3.5 ms, two long collinear sides 1.5–1.9 ms, jittered large circle 10.6–11.1 ms (5 executions each). Largest observed child CPU 0.0129 s; AMD EPYC 9V45, GCC 14.2.0 -O3 -std=c++17. End-to-end local measurements do not show what the judge reports; the measured margin is ample for screening.
