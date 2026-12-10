# Lake Viewing: correctness and benchmark

[Kattis problem](https://open.kattis.com/problems/lakeviewing) · [Kattis runtime statistics](https://open.kattis.com/problems/lakeviewing/statistics)

**Kattis, 2026-12-10:** one C++ submission; Accepted, 26/26 cases, 0.02 s.

| All-language runtime position | Before (18:22 UTC) | After (18:23 UTC) |
| --- | ---: | ---: |
| 1 | 0.10 s | **0.02 s** (Hidden user) |
| 2 | 0.10 s | 0.10 s |
| 3 | 0.10 s | 0.10 s |
| 4 | 0.14 s | 0.10 s |

The new entry was **5× faster than the runner-up** by Kattis’s displayed times (0.10 / 0.02). These are judge-reported, rounded timings, not matched-hardware reruns of competitors’ code. This is a per-problem runtime position, not an account rank.

## Local checks

- Official sample and 10,000 seeded small cases checked against BFS on the graph of lakes.
- Stress input: 200,000 lakes with one billion waypoints each, 200,000 paths, and 8,977,807 bytes. Generate a randomly labelled path through all lakes, shuffle its edges, and add one edge between the endpoints of an existing path at a different waypoint. Python’s `random.Random(4206)` drives both shuffles.
- AMD EPYC 9V45, GCC 14.2.0, `g++ -std=c++17 -O2 lakeviewing.cpp -o lakeviewing`. End-to-end wall time from a cached regular file, including process startup and output verification: 5 warmups, then 31 runs; median **9.18 ms**, min 8.36 ms, max 32.98 ms. Do not compare these local figures directly with Kattis's times.
- SHA-256 of judged source: `a174d2dffc956f4c8fc0109b6893399cb7d54fdb5b960cb4291c3318a9904518`.

## Why it works

Make one vertex per lake and one edge per connecting path. If this graph is disconnected, some lake cannot be reached. Otherwise choose a tree rooted at the first lake. Walk around its cycle; whenever you reach a waypoint with a tree path to a child lake, take that path, recursively walk the child's cycle and descendants, then return along the same path. This walks every lake arc once, while reusing only paths (which is allowed). Thus a disjoint-set union suffices: the algorithm does not have to store waypoints or construct the walk.

Union by size and path halving give amortized inverse-Ackermann time per path. Bulk input uses a 16 MiB buffer; the stated aggregate limits give under 10 MiB of standard whitespace-delimited input. Aside from buffers, space is linear in the number of lakes.
