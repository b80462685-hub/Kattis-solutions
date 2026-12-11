# satisfaction: local and Kattis statistics

[Problem](https://open.kattis.com/problems/satisfaction) · [Public statistics](https://open.kattis.com/problems/satisfaction/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](satisfaction.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T23:33:08+00:00; verdict/rank observation finished 2026-12-10T23:33:37+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a68eb4740d6bdc5113685ba07549827debc4ef00c0253ea94d22edb46176b4b4`.
- Test cases reported: 4/4.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.26 s, #2 1.76 s.
- After: #1 0.05 s, #2 0.26 s.
- Speedup vs post-submission #2: 5.2×.

## Local validation notes, recorded before judging

# Satisfaction Guaranteed: local 6× screen (2026-12-10 UTC)
Official statement https://open.kattis.com/problems/satisfaction; public all-language leaderboard https://open.kattis.com/problems/satisfaction/statistics (~23:03 UTC): #1 0.26 s, #2 1.76 s. 8× local cutoff 0.0325 s.

Original exact C++17. A path carries a canonical reduced decision diagram with complemented edges; memoized AND constructs branch conditions, and reachability plus forced literals are computed recursively from the two child conditions. One feasible child forces the node variable, while two feasible children permit it both ways and intersect their forced sets. For checkpoint-only blocks under fixed literals (or an exact union of small cubes), accelerated paths use bit-parallel extremal assignments for unate formulas, implication reachability for recognized 2-CNF, and decomposition of the top-level connective into groups with disjoint variable support. Random-looking fixed patterns can only certify both values by giving actual witnesses; when insufficient they never cause an inference, and exact decision diagrams are used. No probabilistic answer.

Official sample exact. Independent brute force enumerates complete assignments and executes each complete program, passing 360 random programs. Seventeen large workload families, mostly 5,000 statements at 20 variables, include deep nesting, both branches, long connected mixed-polarity CNFs, nearly independent equality factors sharing variables, satisfiable/unsatisfiable constraints, nested noncube conditions, and hard BDD variable-order layouts. Optimized and exact generic BDD outputs separately agreed on all seventeen entire stress inputs. Worst family median 0.0101 s and worst individual 0.0154 s wall in five repetitions per family (25.7× local headroom by worst median). AMD EPYC 9V45, GCC 14.2.0 -O3 -std=c++17, including startup and real I/O. Untested adversarial path diagrams can be larger; no official runtime claim.
