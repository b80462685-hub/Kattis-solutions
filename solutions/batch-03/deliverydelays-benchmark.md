# deliverydelays: local and Kattis statistics

[Problem](https://open.kattis.com/problems/deliverydelays) · [Public statistics](https://open.kattis.com/problems/deliverydelays/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](deliverydelays.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T07:13:17+00:00; verdict/rank observation finished 2026-12-11T07:14:03+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `bbec3a50e05febe3dd7f0ef42c3a02f204e379a8b6ea6852577d8c4f23fb62f3`.
- Test cases reported: 75/75.
- Judge runtime: 0.00 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.26 s, #2 0.27 s.
- After: #1 0.00 s, #2 0.26 s.

## Local validation notes, recorded before judging

# Delivery Delays exact offline candidate

Verified ordinary batch [statement](https://open.kattis.com/problems/deliverydelays) and [public statistics](https://open.kattis.com/problems/deliverydelays/statistics). The public minimum displayed **0.26 s** at the read-only check. The problem takes one connected undirected nonnegative-weight graph (n≤1000, m≤5000) and one time-ordered sequence (k≤1000) and outputs one integer. It is not interactive or scored. No online judging or submission was performed.

## Exact algorithm

Only the distance from the shop to each order and each distance between consecutive order locations is needed. Contract zero-weight components, retain minimum edges between the new vertices, and compute a spanning tree. Discard a non-tree edge when its tree replacement is no longer; all replacement paths use retained tree edges. If the result is a tree, distances follow from the rooted tree metric.

Otherwise, construct the block-cut tree. The unique block-cut path identifies the articulation vertices any road path must traverse. A query whose block-cut LCA is an original vertex is the sum of two shop-distance differences. When the LCA is a block, strip the two outer portions by subtracting shop distances at their attachment vertices; only one pair distance inside that block remains. Positive lengths after contraction allow restriction to that block without losing a shortest route. A simple cycle block additionally has a direct two-arc metric from one prefix circuit, avoiding search even in the scalar build.

When topological BFS levels yield small separators, precompute weighted distances from every vertex of a selected whole level. Every edge changes BFS depth by at most one. A query straddling a selected level must pass one of its vertices, so the minimum sum of distances through those separator vertices is exact. Selection is based on coverage per landmark, but any selection is correct. Other queries use balanced bidirectional Dijkstra with the potential of a selected exact-distance landmark. Its reduced edge costs are nonnegative by the triangle inequality. Initial upper bounds are actual routes, and any additional heuristic pruning uses only triangle-inequality lower bounds. Uniform-weight blocks use exact bitset breadth-first layers, with an AVX-512 implementation and a portable scalar fallback. Duplicate queries reuse an already measured exact distance.

For scheduling, any feasible delivery run can be represented as consecutive batches with a trip from the shop and back, where the final return is immaterial. Replace each leg by its shortest distance. Let p[j] be the shop distance to j and P[j] the ordered path-length prefix. For a fixed guessed delay D, let R[i] be the earliest possible return after the first i orders. A batch [j,i] has offset

    X = max(t[i],R[j−1]) + p[j] − P[j].

Its maximum delay is X + max(P[l]−s[l] for j≤l≤i), and its return time is X+P[i]+p[i]. An earlier prior return cannot hurt, so this is an exact DP. The R values are nondecreasing: truncate an optimal longer-prefix schedule and shortcut its final return.

The DP is checked in linear time for each D. Among starts whose previous return is no later than t[i], only the latest can win, because both p[j]−P[j] and the range delay maximum are nonincreasing with j. All other starts have a fixed cost R[j−1]+p[j]−P[j] until they become idle. A later start of no greater fixed cost dominates earlier ones and pops them from the back of a deque. For its head, an infeasible start cannot become feasible while backlogged, since its range maximum can only grow; if later it becomes idle, the latest-idle candidate subsumes it. Thus the first admissible deque entry is the best remaining backlogged start. A sparse max table answers each range query exactly. Binary search finds the least feasible D, using the single-batch delay as a legal upper bound.

## Reproduction

From the problem directory:

    export W=/workspace/shared/delivery-delays-replay
    mkdir -p "$W/data" "$W/tmp"
    export TMPDIR="$W/tmp"
    for script in gen extra harder; do python "validation/$script.py" "$W/data"; done
    g++ -std=gnu++23 -O2 -static -s deliverydelays.cpp -o "$W/final"
    g++ -std=gnu++23 -O2 -static -s -DDD_SCALAR deliverydelays.cpp -o "$W/final-scalar"
    g++ -std=gnu++23 -O2 -fsanitize=undefined -fno-sanitize-recover=all deliverydelays.cpp -o "$W/final-ubsan"
    g++ -std=gnu++23 -O2 -static -s validation/reference.cpp -o "$W/reference"
    python validation/unit.py "$W/final" "$W/final-scalar" "$W/final-ubsan"
    for f in "$W"/data/dd-*.in; do
        "$W/reference" <"$f" >"$W/expected"
        for e in final final-scalar final-ubsan; do
            "$W/$e" <"$f" | diff -u "$W/expected" - || exit
        done
    done
    python validation/paired.py 13 "$W/final" "$W/data"

The independent small Python oracle runs Floyd–Warshall and enumerates every contiguous partition of the orders explicitly. The large C++ reference skips all graph reductions and uses a separate standard Dijkstra per required source and a quadratic exact prefix DP for each tested deadline. Tests include random dense and cheap weighted graphs, lattices, biconnected circles with near-uniform/heterogeneous weights, long shortcuts, dense articulation/bridge chains, zero contractions, repeated locations, and two heavy links between cheap regions.

## Results

GCC 14.2.0, AMD EPYC 9V45, GNU++23 -O2 static. Single-CPU affinity, warmed file input, writes to /dev/null, and shuffled end-to-end subprocess timings.

| Run | Fixtures | Repetitions each | Median of medians | Worst wall median |
| --- | ---: | ---: | ---: | ---: |
| Native primary | 44 | 13 | 3.985 ms | 10.077 ms |
| Native replay | 44 | 11 | 4.000 ms | 10.150 ms |
| Forced scalar | 44 | 9 | 4.109 ms | 10.209 ms |

All fixtures use n=k=1000; m varies up to 5000 to exercise structural and maximum-density cases. The weighted lattice was the worst family in all three runs. Compared to the displayed 0.26 s, these worst medians correspond to **25.80×**, **25.62×**, and **25.47×** locally only. All 44 stress answers matched the independent reference in native, forced scalar, and UBSan builds. The same builds passed 1,600 small literal-partition tests and the two official samples, including CRLF/no-final-newline and oversized input whitespace. The validation CSVs retain scheduler outliers; threshold comparisons are per-fixture medians.

Source SHA256: bbec3a50e05febe3dd7f0ef42c3a02f204e379a8b6ea6852577d8c4f23fb62f3.

## Independent pre-submission replay (2026-12-11 UTC)

The exact source using judge-style GNU++23 static/link flags passed both official samples, 1,600 Floyd–Warshall and literal-partition checks, and all 44 full-size comparisons against the unpruned Dijkstra/quadratic scheduling reference. The worst seven-launch independent wall median was 9.901 ms. The gate rounds the more conservative 10.209 ms measured forced-scalar wall median up to 10.3 ms. This is a local screening comparison against 0.26 s, not a Kattis outcome.
