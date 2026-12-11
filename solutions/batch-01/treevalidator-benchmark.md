# treevalidator: local and Kattis statistics

[Problem](https://open.kattis.com/problems/treevalidator) · [Public statistics](https://open.kattis.com/problems/treevalidator/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](treevalidator.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T21:23:02+00:00; verdict/rank observation finished 2026-12-10T21:23:41+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f5f77ada877b3e9757227fba006ccb7bf0209a3aaba89708ececdf527a012ae5`.
- Test cases reported: 45/45.
- Judge runtime: 0.08 s.
- Runtime rank: 1.
- Shortest-code rank: 2.
- Before: #1 0.47 s, #2 1.36 s.
- After: #1 0.08 s, #2 0.47 s.
- Speedup vs post-submission #2: 5.87×.

## Local validation notes, recorded before judging

# Tree Validator: local speed validation (2026-12-10 UTC)
Official statement https://open.kattis.com/problems/treevalidator. Public all-language leaderboard https://open.kattis.com/problems/treevalidator/statistics (~20:21 UTC): displayed #1 0.47 s and #2 1.36 s; candidate three-times threshold against prior #1 = 0.1567 s.

Original exact C++17. For a YES claim, first certify the proposed graph is acyclic (N−1 edges, hence a tree), root it, then enumerate its eligible edges inside each set in linear membership time by marking the set and testing each member's parent. A bipartite perfect matching between sets and proposed edges proves this tree valid. If not valid, or if NO claimed, test original existence. Contract forced size-two edges, rejecting any cycle, and deduplicate each remaining set on contracted vertices. Find a matching saturating the sets in the incidence graph. Exactly one vertex is unmatched. Start from it, repeatedly visit the matched vertex of any set containing a visited vertex. If all vertices are visited, each visit adds a valid edge for one distinct set, constructing a tree. Otherwise, each unvisited vertex is matched to a distinct set wholly in the unvisited set of vertices. Those sets demand as many internal edges as there are unvisited vertices, so a tree is impossible. Contractions expand uniquely with the forced forest. Matching uses degree-one peeling, greedy residual initialization and guarded iterative Hopcroft–Karp; linear memory and O(L sqrt(N)) worst-case time for L memberships.

Five official samples byte-exact. Independent Python oracle tries all within-set edges with exhaustive acyclic choices and all proposed-edge assignments; passed 2,200 cases across YES/NO, duplicates, valid and invalid trees. Seven maximum N or maximum total memberships stresses include scrambled path/hyperedge order, perfect and impossible cases, random 3-uniform, and forced forest. Across five runs each, worst 0.0232 s wall / 0.0231 s CPU; the scrambled maximum-membership valid path was 0.0101–0.0141 s wall. AMD EPYC 9V45, GCC 14.2.0 -O3 -std=c++17 with filesystem I/O. Headroom is promising but does not establish a judge speedup; hidden matching subinstances could be harder than tested.
