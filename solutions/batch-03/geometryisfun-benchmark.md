# geometryisfun: local and Kattis statistics

[Problem](https://open.kattis.com/problems/geometryisfun) · [Public statistics](https://open.kattis.com/problems/geometryisfun/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](geometryisfun.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T03:43:10+00:00; verdict/rank observation finished 2026-12-11T03:43:47+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `22f2cf883e1c9bd752d8459eba5de83dc199a4a3783a7e55bef5b6b504e4ac3f`.
- Test cases reported: 22/22.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.40 s, #2 0.41 s.
- After: #1 0.04 s, #2 0.40 s.
- Speedup vs post-submission #2: 10×.

## Local validation notes, recorded before judging

# Geometry is Fun: offline alternate

Candidate: `geometry.cpp` in this subdirectory only. The earlier source and gate are archived. [Official statement](https://open.kattis.com/problems/geometryisfun) and [public statistics](https://open.kattis.com/problems/geometryisfun/statistics). Reference for screening: the previously verified 0.40 s listing. There was no submission or judge run.

## Exact algorithm

- Each patch is the convex hull of its vectors and the origin, translated and uniformly scaled. Keep only the lowest and highest point per integral x-coordinate. On larger input hulls, a small initial hull defines interior vertical bands: the convex hull contains the rectangle spanning the common part of two sampled vertical sections. Rational interpolation rounded **inward** certifies the section endpoints, so discarding points inside such rectangles cannot change the final hull.
- A pair meets at factor (F) iff its displacement is in (F(P-Q)). For a nondegenerate Minkowski polygon, the rightward boundary in the displacement coordinate frame has edge directions (e) satisfying (operatorname{cross}(d,e)>0). Along this half of its boundary, (operatorname{cross}(d,v)) increases monotonically. Find the edge straddling zero; for its start (v), the first integer factor is (lceiloperatorname{cross}(d,e)/operatorname{cross}(v,e)
ceil), with a zero denominator denoting impossibility. Small hulls scan the merged directions only to that crossing. For larger hulls, the start vertex before an edge is the sum of the two vertices before that angle in the component edge lists. This permits an exact virtual Minkowski binary search, with integer angular buckets accelerating support lookup. Equal direction patterns use direct corresponding indices. Repeated hulls that differ only by a translation share a premerged shape; their translation differences are restored in the radial predicate. Points and segments use the full supporting-edge and longitudinal interval tests.
- A finite union of closed obstacles blocks a left-to-right crossing exactly when some connected obstacle component spans top to bottom. One direction is the planar crosscut separation; the converse follows, e.g., from the free/blocked grid crossing duality at a sufficiently fine mesh (disjoint compact components have positive separation). Using full-plane pair contacts is safe: a connected chain linking boundary half-planes has a subpath inside the strip between its boundary contacts. The obstacles remain far from either horizontal endpoint of the journey. Thus a minimum vertex cut in the contact graph gives the removal cost. Node splitting puts the exact unscaled area times the price on one arc, and a common factor (F^2) multiplies the cut after the flow computation.
- Activate the first contact edges in groups at actual queried factors. Existing residual flow remains feasible, so augment only if the residual source-reachable set expands to the sink. Packed adjacency bitsets implement residual reachability and Dinic layers. Once the flow reaches the sum of all finite capacities, it cannot increase.
- The input scanner and buffered serializer are exact. AVX2/AVX-512 branches are runtime-dispatched with a scalar fallback. In modular multiplication a double-derived quotient can differ from the true floor by at most one; subtraction on the exact integer product modulo (2^{64}) then gives the signed small remainder and a correction recovers the canonical residue. The run optimization only applies to fully byte-verified repeated query increments; a quadratic's first modular difference is linear and its second difference is constant.

## Reproduction

```sh
g++ -std=gnu++23 -O2 -Wall -Wextra -Wshadow -static -s geometry.cpp -o geometry
g++ -std=gnu++23 -O2 -static -s ../geometryisfun.cpp -o original
g++ -std=gnu++23 -O2 -static -s -DFORCE_RAY geometry.cpp -o geometry-ray
g++ -std=gnu++23 -O2 -static -s internal.cpp -o internal
./internal
python oracle.py ./geometry
python oracle.py ./geometry-ray
python bench.py ./geometry ./original
```

`internal.cpp` uses an independent separating-axis oracle for 48,000 contact fixtures and an exact 128-bit oracle for 576,000 modular outputs per formatting route. The Python oracle explicitly intersects placed polygons and enumerates obstacle removals. The 15 full-size tests verify SHA-256 equality of every output line against the original. They include the stated uniform data distribution and deliberately non-uniform synthetic stresses (e.g. distinct high-vertex hulls, collinear patches, and large tied event batches).

Build: GCC 14.2.0, GNU++23 `-O2 -static`, AMD EPYC 9V45. In the 15-family release sweep, the worst uniform-family nine-run CPU median was 17.69 ms, versus 36.74 ms for the old source on that same input. The deliberately non-uniform distinct-high-hull family had the overall worst CPU median, 20.04 ms versus 46.77 ms before. Several one-off readings exceeded 20 ms, so the approximate 20× comparison against the public 0.40 s is a median local headroom metric, not a strict maximum or a judge claim. See `release.log` and `repeat.log`. The two official samples matched exactly. Normal, forced-ray, and scalar-only configurations each passed the small independent oracle. Both regular-file and piped standard input reproduced the same full output as the scalar fallback on the two hardest structures.

In a 17-run follow-up, the distinct-high-hull stress was 18.587 ms median / 19.721 ms maximum CPU, and the hardest uniform fixture was 15.940 / 16.549 ms. The repeated-primitives fixture still had one 49.251 ms sample despite a 14.071 ms median. The final ASan+UBSan build additionally passed the 1,200-case oracle and three representative full-size inputs (leak detection disabled for the sandbox).

Root replay used exact local GNU++23 -O2 static flags: both samples, 1,200 independent geometry-and-cut cases, 48,000 contact fixtures, 576,000 output-arithmetic checks and 15 repeated full-size output comparisons. Worst wall median 19.74 ms.
