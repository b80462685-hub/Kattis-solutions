# fishingcontest: local and Kattis statistics

[Problem](https://open.kattis.com/problems/fishingcontest) · [Public statistics](https://open.kattis.com/problems/fishingcontest/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](fishingcontest.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T14:52:26+00:00; verdict/rank observation finished 2026-12-11T14:52:49+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `1be7ebdf27e744fd56a2a1b106e1fba52cb3402decb56881f4297132bb570041`.
- Test cases reported: 32/32.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.29 s, #2 0.53 s.
- After: #1 0.02 s, #2 0.29 s.
- Speedup vs post-submission #2: 14.5×.

## Local validation notes, recorded before judging

# Fishing Contest: offline speed screen, 2026-12-11 UTC
Ordinary input/output [statement](https://open.kattis.com/problems/fishingcontest) and [all-language runtime leaderboard](https://open.kattis.com/problems/fishingcontest/statistics). Public CLI snapshot at 14:21:00 UTC: **0.29 / 0.53 / 0.75 s**. No judged submission, verdict, rank or speedup by this worker. Frozen original GNU++23 source SHA-256 `c4aea1c7923abeed42e840dcca9a1666ea677ef3078ec6dc3ae13661a0cb3206`.

## Why the short history is sufficient
Record only actual catches, not intermediate moves. A gap of d seconds can connect two distinct sites exactly if their Manhattan distance is at most d (waiting is allowed). At a terminal catch (p,t), suppose an already caught site x other than p can still be revisited in its fish window. The trip from x to p and back consumes at least 2·dist(x,p) seconds. A window spans at most four seconds from its first to last instant, hence dist(x,p)≤2. The state needs only a 12-bit mask for such sites, measured from p. Expired and geometrically unreachable revisits cannot constrain any future extension. A state of equal or better score with a subset of the forbidden sites dominates. One may omit optional earlier pickups without moving any steps, giving genuine lower bounds on unrestricted histories.

For a short gap to a new catch, reject a previously caught copy of the new site, translate old forbidden positions to the new center, discard those which can no longer be revisited before expiration, and add the old terminal when necessary. If none of the older taboo positions can persist, the best score avoiding one banned site equals the terminal maximum unless **every** maximum history still contains that site. In the latter case the maximum minus one is exact: omit that pickup. This permits precomputing the intersection of maximum masks instead of repeatedly scanning all states. A zero-history lower bound can also be carried when postponing a catch at the same site.

For gaps at least max(1,k−1), only the old terminal itself could collide, and even it cannot constrain a further distinct future catch. Long transitions use either:
* a field of Manhattan-neighbor maxima, seeded from eligible prior catches on the appropriate small diamond (omitting the source at the first admissible time). The maximum from a source spreads to the entire grid by its time plus max(k, grid diameter); a known uniform lower bound then skips needless propagation; or
* chronological sources grouped by attained score. Four signed space-time linear bounds reject impossible groups; candidate witnesses and then exact distances decide the rest. Old sources whose score did not improve at that same site are dominated, and sufficiently old sources are reachable everywhere.

A cheap estimate based on official grid size, duration and the number of nearby-in-time sites chooses between these exact transitions. Runtime AVX2/AVX-512 only accelerates deterministic integer operations; the generic route is timed separately. Two optional, input-independent exact certificates may avoid DP: a feasible route collecting *every* site; or a witnessed continuous path collecting one new fish in every nonempty second of each occupied time component after the first reachable one. A failed search is never used as a bound on the answer. These certificates were also disabled for separate correctness checks.

## Independent tests
* Three official examples. **3405** literal small cases (including 405 exhaustive 2×2 configurations); explicit per-second moves/stays and an unrestricted set of already-collected locations. ASan+UBSan scalar rerun: 625 literals and 15 sample/stress fixtures. Leak probing disabled under ptrace.
* **132** independent large/boundary fixtures, including **119** at 100×100, all k values, and 29 supplemental closed forms. Families cover short overlapping windows, wide and sparse horizons, paths, isolated regions with competing scores, time-periodic waves, nearly simultaneous grids with outliers that defeat simple bounds, corner starts, delayed fish, skew dimensions and clipped deadlines. Native, generic, forced AVX2 and certificate-disabled routes check all 135 official/stress answers. Forced long-transition algorithms check 30 samples/stress fixtures each.
* Full reference: a catch-event DAG retains exact time-stamped pickup positions during the last three seconds (not the production relative taboo mask). Gaps one through four explicitly examine candidate histories; for longer gaps use scalar chronological enumeration and direct Manhattan distances. No short-history geometry shortcut, four-plane score-index query, filled-grid shortcut, or route certificate is used by this oracle.
* A second oracle takes every **movement** rather than jumping between catches. Its state stores a suffix of the last k−1 move directions and its score. At a visited active site it gains a point iff no backwards suffix of those moves returns to that site following its release; this encodes automatic greedy pickup exactly, with no past pickup-set mask. It agrees independently on 650 medium configurations and 25 full/boundary workloads.
* 34 reformatted/refill inputs, 300519 integers per route, including tabs/CRLF, EOF without a newline and 64-KiB boundary padding.
* Exact per-terminal audit: 132 fixtures, 4501706 independent per-event optimal catch values. It checks the complete table, not just the final maximum; certificates are disabled.

## Timing
GNU++23, GCC 14.2.0, AMD EPYC 9V45, exact static judge-style flags in build.sh. CPU 8; seven fresh launches per family and transport for native, five each for the fallback profiles, shuffled order, every output verified. The regular and producer-pipe runs write into a temporary regular file; the both-pipe run also drains stdout. Child CPU excludes the producer, while reported wall includes process start and wait. Largest per-fixture median, milliseconds:

|Route|CPU (fixture)|Wall (fixture)|
|---|---:|---:|
|native|11.4290 (119-family) | 11.5375 (119-family)|
|pipe|11.3930 (121-family) | 12.2367 (121-family)|
|both|10.7960 (119-family) | 11.5935 (120-family)|
|scalar|11.2580 (119-family) | 11.3392 (119-family)|
|scalar-pipe|11.4230 (119-family) | 12.0358 (119-family)|
|scalar-both|11.2990 (119-family) | 11.9882 (119-family)|
|avx2|11.3080 (119-family) | 11.3575 (119-family)|

**Local preferred-margin pass.** Worst among all seven measured routes/transports: **12.2367 ms**, or **23.70×** relative to the 290 ms public incumbent. Preferred 20× cutoff is 14.5 ms; 8× floor is 36.25 ms. These are local results, not Kattis timing or rank. Raw rounds, seeds, oracles, replay script and manifests are adjacent.

## Independent root replay

One trailing blank was removed before freezing the judging SHA `1be7ebdf27e744fd56a2a1b106e1fba52cb3402decb56881f4297132bb570041`. The original bytes remain archived. Exact static GNU++23 judge build matched all 132 independent reference outputs on both file and actual pipe (264 comparisons), with all fixture hashes verified. Conservative local wall gate 12.3 ms against the vetted incumbent of 0.29 s.
