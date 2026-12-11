# cameramakers: local and Kattis statistics

[Problem](https://open.kattis.com/problems/cameramakers) · [Public statistics](https://open.kattis.com/problems/cameramakers/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](cameramakers.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T08:14:24+00:00; verdict/rank observation finished 2026-12-11T08:14:55+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `b266d9aa5add32079096fc71d5e67ed7033d9c0869c2a5ac263a43d2b60758be`.
- Test cases reported: 17/17.
- Judge runtime: 0.07 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.45 s, #2 0.46 s.
- After: #1 0.07 s, #2 0.45 s.
- Speedup vs post-submission #2: 6.43×.

## Local validation notes, recorded before judging

# ACM Camera Makers: offline certified-radius candidate

Official [statement](https://open.kattis.com/problems/cameramakers) and [all-language runtime list](https://open.kattis.com/problems/cameramakers/statistics). Public best displayed **0.45 s** on the official GET. No judging/auth/submission. Compile `cameramakers.cpp` with GCC GNU++23 `-O2 -static`; CPUID dispatches scalar, AVX2, and AVX-512F/DQ. `-DAVX2_TEST` and `-DSCALAR_TEST` force fallback tests.

## Algorithm and error bound

Work in integer radius ticks of 1/1024. The Morton-window heuristic supplies a feasible upper bound; it is not assumed to be close to optimal. If a disk contains K points, at least one of its members can be brought onto the boundary by translating the center without losing the K points. For a fixed boundary point p, admissible center directions for q form a circular interval whenever d(p,q) ≤ 2R. Its endpoints are computed from the vector q−p and the two square roots of d² and 4R²−d². At tick radius r, 4r²−1024²d² is computed exactly in int64_t before any floating square root. Angular directions use a monotone quotient per quadrant, grid size 2^-38, with each start moved out by one grid step and each end moved out by one grid step. The corresponding perturbation of center position is below one radius tick for the specified coordinate range. The tiny binary64 endpoint error is far below the one-step expansion. An angular yes therefore certifies an unrestricted feasible disk at radius r+1 tick; no rejects any truly feasible anchored disk at r. A nearby-direction prefilter only supplies upper bounds, and the final event sweep checks start-before-end ties.

Visit boundary anchors in a shuffled order and search an anchor more closely only if it can improve the incumbent. True anchored feasibility is monotone: expanding the disk while moving the center directly away from p keeps p on the boundary and contains the old disk. The initial candidate set for each anchor uses a grid whose cell side is at least the incumbent diameter. All necessary neighbors therefore lie in that cell or one of its eight neighbors. Grid-connected components with fewer than K sites cannot help, and components of exactly K sites have the diameter lower bound. Collinear inputs have an exact consecutive-span solution; K=2 checks unordered near pairs directly.

A second, optional occupancy screen upper-bounds possible disk counts for all center tiles by a row-prefix convolution of the exact inter-tile distance kernel. The annular mask keeps only anchor/center tiles whose possible distances overlap the current radius band, and safely expands the angle by the maximum viewpoint error between points and their tile coordinates. Masks are rebuilt or ignored when the candidate radius leaves their band.

For a verified rectangular or sheared lattice subset, every boundary anchor is equivalent by translation. A one-anchor sweep over the infinite lattice supplies a lower bound for all lattice-only disks. A verified full patch can realize any optimal lattice disk translated there and yields a matching feasible upper bound. Nonlattice outliers keep their required neighboring anchor cells in the search. Regular-lattice claims require coordinate congruence and point-presence checks; a heuristic never creates a lower bound on its own.

For the bounded-jitter lattice shortcut, assign each input to its verified distinct grid site and enclose it in an integer-coordinate jitter box. Subdivide one period of possible centers, counting nominal jitter boxes at distance at most r from each center rectangle. This is a safe upper bound; a rejected periodic rectangle eliminates all its translations. For each surviving translation check actual points, using exact squared min-distance to center rectangles. If a positive leaf of side at most one tick does not already have a true center witness, its diagonal is less than two ticks, so the disk still fits at radius r+2. The resulting incumbent is feasible and within four ticks (0.00390625) of the real optimum; if the search exceeds its work budget it falls back to general geometry with a feasible incumbent. There is no assumption that input is on or near a lattice.

## Validation

The official sample is 1.00; candidate returns 1.0009766, within the required absolute precision. The Python oracle enumerates all pair-diameter and triple-circumcircle supports and exact rational closed-disk membership for small cases. Full-size structured cases with independent exact radii and a long-double angle-sweep oracle using sorted x-neighborhoods and opposite-side brackets are recorded in `checks.txt`. The latter tests the result minus/plus 0.0045. See `timings.txt` for repeated fresh-process file-I/O-inclusive measurements against legal 100,000-site K≤20 and 5,000-site K=200 fixtures, including square/skew/jittered grids, holes, collinearity, rings, tightly packed clusters, and uniform/skinny clouds. All comparisons are local and not calibrated judge results.

Replay:

    mkdir -p .bin
    g++ -std=gnu++23 -O2 -static cameramakers.cpp -o .bin/cam-release
    python check.py .bin/cam-release
    python stress.py
    python bench.py .bin/cam-release
    g++ -std=gnu++23 -O2 -static ref.cpp -o .bin/cam-ref
    .bin/cam-ref 3802.4759688 <.bench/uniform-20.in
    .bin/cam-ref 3802.4849688 <.bench/uniform-20.in

## Local timing evidence

GCC 14.2.0, GNU++23 -O2 static, AMD EPYC 9V45, seven fresh processes per workload, timing includes file input and output. Across **17** legal large fixtures, native worst-family median was **27.5 ms wall / 27.3 ms CPU** (uniform 100,000, K=20), a raw 16.4× comparison to the public 0.45 s. This does not meet the local 22.5 ms line for a literal 20× and gives no judge guarantee. Native examples: ~9.3 ms square-grid K=20, ~2.7 ms square-grid K=200, ~26.5 ms jittered-grid K=20, ~21.3 ms jittered-grid K=200, ~7.2 ms skew grid, and ~25.9 ms uniform K=200. Forced AVX2's original narrow-case median was 41.6 ms during a noisier batch; a separate seven-run replay was 24.6 ms narrow, 29.9 ms uniform K=20, and 26.4 ms uniform K=200 (both logs kept).

Every compiled mode passed 900 exact-rational small cases. Four full-size fixtures have exact independent radii; 13 additional ones have negative/positive long-double reference decisions at the opposite sides of the reported-radius bracket.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced the official sample within tolerance. Both default and forced AVX2 builds passed 900 exact-rational small cases each. At full size all 17 default results passed independent reference brackets at ±0.0045 or known exact radii, and the two builds agreed within 0.005. Worst pinned seven-run wall medians were 28.6 ms default and 27.2 ms forced AVX2. The gate uses 30.0 ms, rounding up the prior repeat's 29.9 ms AVX2 worst and preserving the earlier 41.6 ms noisy batch explicitly above. The raw comparison to 0.45 s is not a judge-speed claim.
