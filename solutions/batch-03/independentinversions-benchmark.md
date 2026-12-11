# independentinversions: local and Kattis statistics

[Problem](https://open.kattis.com/problems/independentinversions) · [Public statistics](https://open.kattis.com/problems/independentinversions/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](independentinversions.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T07:33:18+00:00; verdict/rank observation finished 2026-12-11T07:33:45+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `320946a50829324f1ee3c6a28d017bcd09fda267bb39cae28160572e13494b7e`.
- Test cases reported: 25/25.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.33 s, #2 0.61 s.
- After: #1 0.02 s, #2 0.33 s.
- Speedup vs post-submission #2: 16.5×.

## Local validation notes, recorded before judging

# Independent Inversions — offline speed screen

The [statement](https://open.kattis.com/problems/independentinversions) is ordinary batch, one permutation of size (3^K), (Kle 11). The signed-out [runtime table](https://open.kattis.com/problems/independentinversions/statistics) listed the leading result at **0.33 s**. Only official public files were accessed; no submission or account activity.

## Exact algorithm

Split every ternary index into a high prefix and an (l)-digit suffix. An independent ordered pair must use distinct, componentwise-different high prefixes (x<y); this determines the ordinary index order independently of the two suffixes. The suffixes must also differ in every digit.

Process a right prefix (y) at a time. Sort its suffix positions by beauty without comparison sorting: scan the global inverse permutation in rank order, appending to the respective prefix. For each suffix position (j) in (y), put its local beauty-rank bit in a bitset initially associated to (j). Process each suffix digit in turn, replacing a ternary triple of bitsets ((A,B,C)) by ((Bcup C,Acup C,Acup B)). After (d) such passes, the bitset for a suffix (u) contains exactly the right ranks whose suffix agrees on all unprocessed digits and differs on all (d) processed digits. Thus after all (l) passes it is the precise allowed-rank mask for (u).

The forward beauty threshold table for (y) gives (r=#{j:B_{y,j}<B_{x,u}}) in one lookup. A packed mask-prefix query for the first (r) bits of the suffix mask then counts exactly the inversions from this left suffix. Each independent pair belongs to just one oriented prefix pair. Wholly separated prefix beauty ranges are handled by taking zero or all (3^l2^l) suffix pairs.

At (K=11) all independent edges number 181,398,528. With (l=5), at most 5,668,704 packed rank queries are needed (32× fewer than visiting every edge); the six-suffix scalar fallback uses at most 2,834,352 queries. The transform costs (O(H l Llceil L/32
ceil)) 32-bit operations for (H=3^{K-l}, L=3^l); local rank tables use (O(HN)) sequential writes in total, skipping right prefixes already handled by range checks, with only one (N)-entry table live. Exact AVX2 logic and hardware popcount/BMI2 accelerate the five-digit path; selection is made at runtime. The six-digit fallback uses scalar unsigned SWAR popcount and has no architecture-specific instruction requirement.

## Reproduction and validation

- `g++ -std=gnu++23 -O2 -Wall -Wextra -static inversions.cpp -o build/inversions`. GCC O3 pragma; AVX2 route needs AVX2, POPCNT and BMI2. For the generic route compile with the same flags plus `-DPORTABLE`.
- Official sample exact. 1,041 independent literal two-loop ternary-pair tests and 48 medium enumerator comparisons; additionally checked beauty-complement pairs against the total independent-edge invariant. Includes extra spaces, tabs, leading zeros, CRLF and no trailing newline.
- 16 full (K=11) comparisons against the explicit independent-edge enumerator in `oracle.cpp`. Families include nested overlapping prefix ranges, interleaved or sorted local ranks, reverse ternary digits, random permutations and monotone/factored permutations. Both normal and forced-portable builds passed all.
- Address and undefined-behavior sanitizers passed the sample and selected full cases; targeted maximum formatted inputs also passed through a pipe.
- See `timings.txt` for 15 shuffled warm regular-file launches per maximum family, GCC 14.2.0 on AMD EPYC 9V45. Each launch diffed exact output. Local ratios against the displayed incumbent are not actual judge results.

Final gate: **8.671 ms CPU / 8.754 ms elapsed** worst family median (38.1× CPU against the displayed 0.33 s). Across all 240 fast launches the observed maxima were **14.278 ms CPU / 15.401 ms elapsed**, still over 20× locally. The architecture-neutral fallback's worst family median was **16.146 ms CPU / 17.458 ms elapsed** (20.4× CPU / 18.9× elapsed); the largest portable CPU sample was 27.509 ms. These are local results. The source hash is `320946a50829324f1ee3c6a28d017bcd09fda267bb39cae28160572e13494b7e`.

## Independent pre-submission replay (2026-12-11 UTC)

With the exact judge-style GNU++23 static/link flags, both modes matched the official sample and all 16 maximum-size literal edge-enumeration outputs on each of 15 timings. The small and medium scripts also passed 1,041 literal cases and 48 enumerator cases. Independent worst wall medians were 8.589 ms optimized and 15.873 ms portable. The local gate retains 17.5 ms, rounding up the prior more conservative 17.458 ms portable value; this is a screening measurement, not a judge outcome.
