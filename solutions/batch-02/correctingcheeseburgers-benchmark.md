# correctingcheeseburgers: local and Kattis statistics

[Problem](https://open.kattis.com/problems/correctingcheeseburgers) · [Public statistics](https://open.kattis.com/problems/correctingcheeseburgers/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](correctingcheeseburgers.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-10T21:52:15+00:00; verdict/rank observation finished 2026-12-10T21:52:58+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `87b12640dbe14ec238a5b26f04dca8a0438ef79d374fe81b4f5a8a4f6c09aa4d`.
- Test cases reported: 47/47.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.38 s, #2 0.51 s.
- After: #1 0.02 s, #2 0.38 s.
- Speedup vs post-submission #2: 19×.

## Local validation notes, recorded before judging

# Correcting Cheeseburgers • local speed candidate • 2026-12-10 UTC

Original standalone C++17. Deleting labels projects every shuffle to a
shuffle with possibly empty blocks. A correctly adjacent sequence of
consecutive labels can therefore be contracted to one label without
changing optimal distance; every shuffle of the reduced sequence also
lifts without splitting a contracted block. Search the directed
permutation graph simultaneously from the input (forward operations
CADB) and sorted goal (inverse operations BDAC), meeting entire BFS
layers. Use packed four-bit labels, precomputed masks/shifts and
open-addressed exact key sets. Candidates that cannot acquire enough
correct adjacencies in the remaining moves skip the expensive lookup.

The diameter-six termination is an exact finite theorem, not an
assumption about judge data. Two separately implemented complete reverse
BFS runs visited all 10! permutations with layer sizes
1, 165, 14,526, 339,834, 1,754,246, 1,487,508, 32,520. The
included independent dense-rank verifier is reproducible with
`g++ -std=c++17 -O3 certify-diameter.cpp -o certify && ./certify 10`.
Appending high labels and then projecting away those labels shows that
the same upper bound holds for every length below ten.

Both official samples at https://open.kattis.com/problems/correctingcheeseburgers
matched. From a separate complete ten-label BFS, checked a deterministic
layer-stratified sample of 541 maximum-size cases (90 per nonzero
distance). End-to-end subprocess wall medians for distances 0 through
6 were 0.0015, 0.0012, 0.0011, 0.0012, 0.0017, 0.0032, 0.0095 s.
The slowest of these 541 cases was 0.0157 s. AMD EPYC 9V45 / GCC 14.2.0
`-std=c++17 -O2` plus the source optimization pragma.

Official all-language leaderboard individual statistics fetched on
Dec 10 UTC: #1 0.38 s, #2 0.51 s
(https://open.kattis.com/problems/correctingcheeseburgers/statistics).
Recheck just before judge. Local timings are synthetic and cannot
establish the judge ratio.
