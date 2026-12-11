# incaseofinvasion: local and Kattis statistics

[Problem](https://open.kattis.com/problems/incaseofinvasion) · [Public statistics](https://open.kattis.com/problems/incaseofinvasion/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](incaseofinvasion.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T08:03:48+00:00; verdict/rank observation finished 2026-12-11T08:04:27+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `2ec06791c3edc68ece6db9985ccff084c8324b5e1d1aad68fc935b0fed92de9c`.
- Test cases reported: 45/45.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.45 s, #2 0.48 s.
- After: #1 0.04 s, #2 0.45 s.
- Speedup vs post-submission #2: 11.2×.

## Local validation notes, recorded before judging

# In Case of Invasion: offline optimization and verification

[Official statement](https://open.kattis.com/problems/incaseofinvasion) and [public statistics](https://open.kattis.com/problems/incaseofinvasion/statistics). The saved anonymous official snapshots confirm an ordinary deterministic batch problem and an all-language first runtime of **0.45 s**, C++ by Yehezkiel Raymundo Theodoroes. The limit is 100,000 vertices, 200,000 roads, 10 shelters, and 10^9 per road weight/site population/shelter capacity. The 20× local screening ceiling is 22.50 ms CPU against the displayed incumbent. Local comparisons are not judge results. No account or judging activity took place, and no competitor source was inspected.

## Constructive exact method

1. **Hall certificate.** At time T, let A(v) list the shelters to which city v can send residents. A solution exists precisely when for every shelter subset B, the population of the cities with A(v) contained in B does not exceed cap(B). To prove sufficiency, construct the finite vertex-capacitated bipartite flow from demand vertices to shelters. A finite source-side cut containing the shelters B can include from the demand side only cities with A(v) contained in B; including all such cities realizes the tightest cut for B. Integer capacities give an integer feasible assignment constructively by augmenting paths. There are at most 1,024 subsets, and their demand sums are one subset zeta transform of availability-mask frequencies.
2. **Maintain a lower bound and a real assignment witness.** The maximum nearest-shelter distance is an initial lower bound. Keep a subset of proven availability edges, and check Hall on this smaller graph. An accepted smaller graph is a witness at the lower bound. For cheap extra edges, the nearest-shelter forest gives explicit paths through crossing roads and an upper metric on shelter locations. Bottom-up and top-down propagation in that forest also extends the best boundary entrance routes without going via the shelter root; optional road sweeps and the bucketed certificate search add only actual paths of length at most T. The bucketed certificate search may rank paths by coarsened length, but an independent raw-length accumulator certifies every added edge. Discarding a witness cannot lead to a false feasible result.
3. **A failed cut becomes a time lower bound.** For a failed B let C be its shelter complement. At least total population minus cap(B) people must be in cities with some available shelter in C. The weighted quantile of exact distances to the closest member of C is therefore a necessary time. Search from C and add the actual nearest-shelter witness. Previously known C witnesses are already valid at the current T; for any trial beyond T, unioning them with newly settled cities gives the exact covered mass up to that distance. If the quota is first met above T, jump to that exact distance. The selected cut is then satisfied permanently. If Hall becomes feasible, the lower bound is attained.
4. **Do not rerun searches in retained Voronoi regions.** Choose any one exact nearest shelter as each vertex's owner. When searching only from C, the exact old nearest distance remains valid everywhere whose owner is in C. For each crossing out of a retained region, seed the first excluded vertex with its exact retained-neighbor distance plus road length. The remaining search stays inside the excluded vertices. This is exact: any path from C to an excluded vertex has a last retained-to-excluded crossing. Every boundary seed is also an actual realizable path. Positive road weights justify ordinary queue settling and all cutoff or batch-order arguments.
5. **Exact gateway and stem reductions.** An unpopulated degree-one shelter stem can be advanced to its unique continuation with a fixed offset. If roots coincide, a single common distance profile and sorted shelter offsets make reachable shelter sets prefixes; weighted quantiles determine the corresponding Hall deadlines. More generally, find candidate gateways using a lowest common ancestor of demand in a nearest forest or a sole boundary vertex of a nearest-owner region. Validate the decomposition on the original graph, not in the forest: remove the gateways to find the exterior components containing shelters, then require every remaining interior component to attach to only one gateway. Detours into such an interior cannot improve exterior distances because they enter and leave through the same gate. For an interior city v with gate g, d(s,v) = d(s,g) + local(g,v) for every shelter s. Its local distance follows from its exact nearest distance minus the exact nearest distance at g. Keep the small exterior and any exterior population explicitly, compute gateway/shelter distances there, and represent interior cities by sorted weighted prefix profiles. The resulting exact Hall test avoids shelter-by-shelter traversals through the interior. Any failed certification falls back to the general method.
6. **Bounded exact fallback.** If the cut-guided work budget is exceeded, obtain all needed shelter distances with the same exact Voronoi search and consider the resulting availability-event order. Incremental rank bisection applies or undoes only crossed events, with a binary partition per step. Equal-distance events may be ordered arbitrarily: the first feasible event prefix is at exactly the first feasible time, whatever the order within a tie. Space remains O(m+n s). The distance and capacity arithmetic supports all stated numeric bounds.

Shortest-path kernels use a portable packed radix queue (or a bounded increment wheel with separately merged boundary seeds); uniform edges enable BFS. Coarsening of exact full searches preserves raw labels and processes each bucket to exhaustion with strict improvements requeued, before any higher bucket. It does not impose an approximate interpretation on the exact closest-shelter distance. A native-endian SWAR input fast path has a forced ordinary-parser build. No ISA-specific code or compiler architecture flag is required.

## Reproduce

Use a fresh scratch directory with ample room, copy this validation directory and put the accompanying source there as incaseofinvasion.cpp. Set TMPDIR to the scratch directory. Fixture generation writes roughly 190 MiB of files.

    python3 gen.py
    python3 extra.py
    g++ -std=gnu++23 -O2 -static -s incaseofinvasion.cpp -o invasion
    g++ -DPORTABLE -std=gnu++23 -O2 -static -s incaseofinvasion.cpp -o invasion_portable
    g++ -DFORCE_FULL -std=gnu++23 -O2 -static -s incaseofinvasion.cpp -o invasion_full
    g++ -std=gnu++23 -O2 -g -fsanitize=undefined -fno-sanitize-recover=all incaseofinvasion.cpp -o invasion_ubsan
    g++ -std=gnu++23 -O2 -static reference.cpp -o reference
    for f in sample*.in; do for exe in invasion invasion_portable invasion_ubsan invasion_full reference; do ./"$exe" < "$f" | cmp - "${f%.in}.out" || exit 1; done; done
    python3 small.py ./invasion ./invasion_portable ./invasion_ubsan ./invasion_full
    python3 medium.py ./invasion ./invasion_portable ./invasion_ubsan ./invasion_full
    python3 verify.py ./invasion ./invasion_portable ./invasion_ubsan ./invasion_full
    python3 bench.py ./invasion 11 > native_o2.csv
    python3 bench.py ./invasion_portable 7 > portable_o2.csv
    python3 bench.py ./invasion 9 > native_replay_o2.csv

The literal small oracle uses Floyd–Warshall and expands each individual person and bed for augmenting-path matching. The independent scalable reference uses conventional Dijkstra from every shelter and a fresh Dinic network at each deadline. It shares no Voronoi reductions, upper-witness generation, subset cut transforms, rank event bisection, or special queues with the candidate.


## Results (Dec 11, 2026)

- Source SHA-256: 2ec06791c3edc68ece6db9985ccff084c8324b5e1d1aad68fc935b0fed92de9c.
- GCC Debian 14.2.0-19 on AMD EPYC 9V45. Measurements include process startup, parsing and output. Files were warmed, complete passes shuffled, and each binary pinned to the same logical CPU. CSVs include process CPU from wait4 and monotonic wall-time measurements.
- Exact agreement on all four official samples, 2,500 literal small oracle fixtures, 121 independent medium/boundary fixtures, and 54 maximum-size families (n=100,000, m up to 200,000). All passed in the default, forced-portable-parser, UBSan and forced-full-distance builds.
- Native, 11 repetitions per fixture: 13.1275 ms median of fixture CPU medians, 52/54 at or below 22.50 ms CPU, and worst 25.119 ms CPU / 25.315 ms wall. Native replay, nine repetitions: 13.6325 ms median of fixture CPU medians, again 52/54 at or below 22.50 ms CPU, and worst 25.713 ms CPU / 25.880 ms wall. The worst fixture in both runs was shgrid2, a randomly relabeled weighted grid with substantially uneven capacities, requiring two additional restricted floods after the initial nearest flood.
- Portable parser, seven repetitions: 12.9815 ms median of fixture CPU medians, again 52/54 at or below 22.50 ms CPU, and worst 25.050 ms CPU / 25.203 ms wall (also shgrid2).
- **Not qualified for the 20× worst-family screen.** The native worst-family comparison is 17.91× primary and 17.50× replay on CPU. No judge result was obtained.

## Independent pre-submission replay (2026-12-11 UTC)

The exact judge-style GNU++23 static build and forced-portable parser both passed four samples, 2,500 literal bed-matching cases, 121 medium and edge-format checks, and 54 full-size exact Dijkstra/Dinic reference comparisons. Worst pinned seven-run native wall median was 28.857 ms (weighted grid, uneven capacities). The gate rounds up to 28.9 ms, 15.57× locally against the 0.45 s public incumbent. This is below the study's preferred 20× local screen and above its mandatory minimum; no judge speed is inferred from it.
