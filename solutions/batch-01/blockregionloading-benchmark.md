# blockregionloading: local and Kattis statistics

[Problem](https://open.kattis.com/problems/blockregionloading) · [Public statistics](https://open.kattis.com/problems/blockregionloading/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](blockregionloading.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T20:00:40+00:00; verdict/rank observation finished 2026-12-10T20:01:09+00:00.
- Verdict: Accepted. Speed target: 3×.
- Source SHA-256: `c473c1d0f72d73260db09242c59fbc1a3c7a26197417a2717687a94c951a0cac`.
- Test cases reported: 16/16.
- Judge runtime: 0.25 s.
- Runtime rank: 1.
- Shortest-code rank: 10.
- Before: #1 0.78 s, #2 1.03 s.
- After: #1 0.25 s, #2 0.78 s.
- Speedup vs post-submission #2: 3.12×.

## Local validation notes, recorded before judging

# Block Region Loading local validation

Public [statement](https://open.kattis.com/problems/blockregionloading) and [statistics](https://open.kattis.com/problems/blockregionloading/statistics) fetched by GET on 2026-12-10 UTC. Displayed all-language #1/#2 were 0.78/1.03 s (both C++). One third of #2 is about 0.343 s.

Expand each query prism by the common cube radius and count centers in the resulting closed prism. Turn each dimension into rank order, keeping equal points as distinct objects. An inclusive value interval becomes a half-open rank interval containing all equal boundary points. Use a coarse three-dimensional prefix-count table for the fully covered blocks. Count the disjoint boundary fringes by scanning each in its own coordinate order and filtering the other two dimensions. Small boxes instead scan along the shortest axis; pure slabs reduce to one rank difference. Fixed-width radix sorting and coordinate bucket indexes cut sorting and bound lookup. Fringe kernels use runtime-selected AVX-512, AVX2, or scalar C++. Apart from rank lookup, at most six rank blocks need exact scans per query, with O(B³ + N) memory for B coarse buckets per axis.

2026-12-10 18:40 UTC: both official examples and 500 independent point-by-point random instances (36,231 query results) passed. Every answer of five maximum N=Q=200,000 stress workloads was also compared with an independently written kd-tree; all agreed. AMD EPYC 9V45, GCC 14.2.0, `-std=c++17 -O2`. Child CPU medians over five local invocations, output captured: random boxes 0.1857 s, collinear centers 0.1788 s, coplanar centers 0.0963 s, slabs 0.0602 s, small boxes 0.0750 s; largest observed 0.1916 s. Cumulative benchmark child max RSS 43,776 KiB. Forcing AVX2 with a pipe for input gave 0.2227 s median on random boxes and 0.2080 s on the collinear case, with identical answers on all five patterns. The judge CPU's available instruction sets are not verified; fallback correctness does not guarantee equivalent runtime. These are local synthetic results, not Kattis hidden-suite timings; no judge acceptance or speedup is claimed.
