# puzzle2: local and Kattis statistics

[Problem](https://open.kattis.com/problems/puzzle2) · [Public statistics](https://open.kattis.com/problems/puzzle2/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](puzzle2.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T07:52:58+00:00; verdict/rank observation finished 2026-12-11T07:53:40+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f49cd34b229eb64a8ebe4b20d89dc286a0b9d4937ec20ff0be936c6c10697637`.
- Test cases reported: 61/61.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.40 s, #2 0.63 s.
- After: #1 0.01 s, #2 0.40 s.
- Speedup vs post-submission #2: 40×.

## Local validation notes, recorded before judging

# Puzzle II: offline geometry candidate

The study coordinator fetched the official [statement](https://open.kattis.com/problems/puzzle2) and [statistics](https://open.kattis.com/problems/puzzle2/statistics) by CLI; both snapshots are adjacent. The statistics snapshot shows #1 at **0.40 s**. This lane did not submit, authenticate, inspect competitor code, or use a browser. The alternate Not Too Close, Please was not developed because Puzzle II cleared the screen.

## Completeness and numeric design

A positive-length shared boundary contains an overlap of one edge pair. In a valid placement their directions must oppose each other, since interiors of clockwise polygons lie on their edges' right-hand sides. Thus the finite set of normalized integer complex rotation numerators from edge pairs is complete. For one rotation each matching pair permits contact along a translation line and contributes a trapezoidal, piecewise-linear overlap function on that line. Identical support lines are merged exactly; their profile is the sum of the constituent trapezoids. Contributions from different line directions coexist only at line crossings. The code checks every potentially improving crossing and sums **all** line directions matching that exact placement, not just the two defining the crossing.

For generic movement on one line, rotate the coordinate axes so that varying translation is horizontal. Decompose each polygon into horizontal trapezoids by pairing its boundary intersections on each open slab, extending a trapezoid when the same left/right boundaries continue. For a pair of trapezoids vertically overlapping at a given line offset, the interior-overlap horizontal translations at a particular common y form an open interval: from A's left edge minus B's right edge to A's right edge minus B's left edge. As y varies the ends are affine and the interval's width is positive on the open common band. Its union is therefore an open interval with the two extreme endpoints attained as limits at the appropriate y ends. Union across all trapezoid pairs gives exactly the forbidden x set because an interior intersection is open and contains a point off the seams. Merge only **strictly** overlapping forbidden intervals so an isolated tangent pose stays feasible. On each feasible complementary piece the generic contact objective is piecewise linear, so its maximum is at a line-profile breakpoint or a forbidden-interval endpoint. This proves completeness together with the separate crossing pass.

The arithmetic deciding topology uses two rational coefficients in Q(sqrt(k)) for each rotation. Line equality, contact ordering, crossings, tangency, and open interval merging use algebraic sign comparison with a conservative floating interval as filter and an exact integer fallback (explicit wide limbs for the squared-integer comparison). The reported score uses a conservative rounded evaluation; the numerical early-exit allowances are far below the required 1e-3. Disk pruning certifies rational centers/radii against all edges. The fast blocked-domain screen uses only inward-shrunken floating intervals (0.001 in integer-projection coordinate units); their union of fully covered bins certifies exclusion. In this input box projected coordinates are at most 40,000 per polygon, vertical shifts at most 80,000, and slope magnitudes at most 80,000; evaluating their line intercepts and at-band bounds with double gives an error far within that inward margin. The candidate domain comes from the algebraic line profile and is expanded outward. If the screen cannot certify coverage it falls back to the full algebraic union, not to an approximate feasibility test. No native ISA or tuned flags are needed.

## Offline evidence

Build and replay with `bash verify.sh` (GNU++23 `-O2 -static`, Python/NumPy/SciPy for the independent checks; change `CPU=5` if needed). The samples and 140 small cases passed direct independent triangle/SAT event enumeration. The separate C++ triangle/SAT arrangement oracle passed every one of the 61 logged cases (59 stress cases plus 2 official samples): 50-vertex convex, spike, jagged, comb, rotated comb, sliver, and sloping-band cases, plus 48-vertex double-combs. Rectilinear cases also have an independent exact-integer occupancy/directed-border correlation check; the integer shift reduction follows from integer event abscissae, including crossings. For the rotated/scaled rectilinear cases use Euclidean similarity to recover their expected scores. Each generated stress polygon is checked for its legal coordinates, clockwise order, noncollinear triples, and simple boundary intersections.

GCC 14.2.0, AMD EPYC 9V45, CPU affinity 5, seven direct input-file process runs per case inclusive of parse/startup/output. The worst median was **12.864 ms wall / 10.314 ms child CPU** (`double-comb-9.in`), or **31.1×** local relative to 0.40 s; no judge rank or ratio is asserted. `results.txt` columns: name, median wall ms, median CPU ms, minimum wall ms, maximum wall ms, answer. By eliminating the fully blocked region before exact interval construction, the conservative screen cut the previously observed >200 ms on extreme spike cases to single-digit medians. Source SHA-256 `f49cd34b229eb64a8ebe4b20d89dc286a0b9d4937ec20ff0be936c6c10697637`.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build reproduced both official samples, 140 small literal triangle/SAT arrangement cases, and all 59 stress outputs against the separate reference. Including sample runs there were 61 file-based comparisons. For seven pinned launches per case, the worst wall median was 9.130 ms, while the independent prior worst was 12.864 ms. The gate rounds the more conservative value to 12.9 ms. The comparison to 0.40 s is a local screen, not an official judge result.
