# uniformsubtrees: local and Kattis statistics

[Problem](https://open.kattis.com/problems/uniformsubtrees) · [Public statistics](https://open.kattis.com/problems/uniformsubtrees/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](uniformsubtrees.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T07:02:53+00:00; verdict/rank observation finished 2026-12-11T07:03:24+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `ec560dd9f35df71883f7909671c44a911e40e3b8c7acccb0cd2d215a617be1b5`.
- Test cases reported: 16/16.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.23 s, #2 0.52 s.
- After: #1 0.01 s, #2 0.23 s.
- Speedup vs post-submission #2: 23×.

## Local validation notes, recorded before judging

# Uniform Subtrees — offline speed screen

Ordinary batch, at most 4,000 nodes, one input tree. The signed-out [runtime table](https://open.kattis.com/problems/uniformsubtrees/statistics) listed the leading result at **0.23 s**, then **0.52 s**. Only the public [statement](https://open.kattis.com/problems/uniformsubtrees) and statistics were fetched. No account or judging activity.

## Exact algorithm

For every host node, store the prefix-closed trie of all positive degree profiles of its rooted uniform subtrees, without the trailing zero. The empty profile is always present. If an exact tail profile (t) appears in (c_t) children, the host supports precisely ((d,t)) for (1le dle c_t). Thus the first-degree (d) transition at the host points to the threshold union of child tries: the trie of tails appearing in at least (d) children.

Compute all thresholds at once. For each column (j) in the supplied child tries, recursively combine their existing (j)-th transitions. The (d)-th threshold answer uses column (j) exactly when at least (d) input tries have that column, and that next transition points to the (d)-th threshold of that column's inputs. Thresholds preserve prefix closure and downward feasibility in (j), so columns can be stored densely. Identical tries are hash-consed with exact vector comparison; no hash is trusted for equality. The empty trie, identical subtries, and unary extensions are shared, and pairwise union/intersection is memoized. An output DFS emits zero terminal before labels (1,2,ldots), which is the required lexicographic order.

Two useful exact invariants also guard the maximum testing:
- The number of distinct profiles is **exactly the number of host vertices**: (1+sum_t c_t=1+sum_{	ext{child}}|F(	ext{child})|).
- The sum of output token counts (including each terminal zero) is (sum_v(1+operatorname{depth}v)), by the same recurrence. A path maximizes this. A profile can have at most three extra decimal digits above one digit per token at (Nle 4000), since the width product at its final level is at most (N). Hence max output is bounded by 16,016,000 bytes; the path fixture reaches 16,004,000.

## Reproduction and validation

`g++ -std=gnu++23 -O2 -Wall -Wextra -static uniform.cpp -o build/uniform`. Source enables GCC O3, uses no architecture-specific instructions. Tests used GCC 14.2.0 on AMD EPYC 9V45.

- Both official samples exact.
- 1,200 independent brute-force rooted connected vertex-subset comparisons, checking degree equality at every level.
- 26 full 4,000-node families compared to `oracle.cpp`, a literal top-down feasibility oracle that rechecks requested child counts rather than constructing tries. Includes path, 4,000-way star, combs, deep heterogeneous and weighted overlaps, wide concentrated levels, complete trees, stem with a dense cap, and skewed random trees. The output-size invariant is also reflected in all fixture counts.
- Address and undefined-behavior sanitizers on samples and selected maximum sizes. See `timings.txt` for thirteen shuffled executions per family with both null output and a real regular-file output sink (complete output diffed on every regular run), including the CPU and wall maxima. The regular-file measurements include writing the full result.

Final worst-family median was **3.489 ms CPU / 3.575 ms wall** (65.9× CPU against the displayed 0.23 s incumbent), on the path with its full 16,004,000-byte output written to a regular file. Null-sink CPU median was 1.580 ms on that path. The path's largest observed regular CPU time was 26.234 ms; the comparison is a family-median local screen, not an all-run or judge bound.

## Independent pre-submission replay (2026-12-11 UTC)

The exact source with judge-style GNU++23 static/link flags passed both official samples, 1,200 literal rooted-subset comparisons, and all 26 maximum-size oracle outputs. The largest output was the 16,004,000-byte path result. The worst 13-run full-output wall median was 4.079 ms; the gate rounds it up to 4.1 ms. The comparison to the 0.23 s incumbent is a local screen, not a judge result.
