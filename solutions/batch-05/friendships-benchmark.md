# friendships: local and Kattis statistics

[Problem](https://open.kattis.com/problems/friendships) · [Public statistics](https://open.kattis.com/problems/friendships/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](friendships.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T15:13:13+00:00; verdict/rank observation finished 2026-12-11T15:13:40+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `0340bc3cce0827cddb8e6ed96827270fd13eff1170699067f560fa0c3dc4506a`.
- Test cases reported: 28/28.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: 9.
- Before: #1 0.24 s, #2 0.26 s.
- After: #1 0.03 s, #2 0.24 s.
- Speedup vs post-submission #2: 8×.

## Local validation notes, recorded before judging

# Friendships: offline 20×-class screen
Public all-language leaderboard: 0.24 s first, 0.26 s second (official, anonymous CLI snapshots, 2026-12-11 14:33 UTC). All ratios below use 240 ms, not the current second place. Source SHA-256 ed3164d568af44fec2f177d20a4b3cdc0467b2e0cee4df6603973efa981c7f8f. No Kattis submission, verdict, rank, or judge speedup is claimed. These are local results with modest margin at 20×; not universal worst-case timing guarantees.

## Measurements
Debian GCC 14.2.0, g++ -g -O2 -std=gnu++23 -static -s, AMD EPYC 9V45, CPU 8. No ISA-specific compile flags or intrinsics. The normal parser packs short decimal fields in a portable integer; FRIEND_PLAIN forces a conventional byte-wise decimal parser. Pipe mode streams. Each executable starts fresh for each trial, with one warmup, shuffled full-family order, a real output file or a same-core parent feeding and draining both pipes. Regular output is not fsynced. Output length checked in every timed trial, exact bytes checked independently before/alongside timing.

Worst per-file medians across 88 **400,000-command files**; n also equals 400,000 in 37 of them. CPU is child user+system. Wall includes process start and transport.
| Binary / input corpus | I/O | Repetitions | Max CPU ms | Max wall ms | Public / local wall |
| --- | --- | ---: | ---: | ---: | ---: |
| main, canonical | regular/regular | 11 | 10.444 | 10.5753 | 22.69× |
| main, canonical | pipe/pipe | 11 | 10.975 | 11.4083 | 21.04× |
| plain parser, canonical | regular/regular | 7 | 11.334 | 11.3836 | 21.08× |
| plain parser, canonical | pipe/pipe | 7 | 11.266 | 11.7245 | 20.47× |
| main, label-reversed, swapped F endpoints, tabs+CRLF | regular/regular | 7 | 11.224 | 11.3188 | 21.20× |
| main, same transformed files | pipe/pipe | 7 | 10.833 | 11.2369 | 21.36× |
| forced interval fallback, canonical where applicable | pipe/pipe | 5 | 28.409 | 28.8955 | 8.31× |

Canonical wall maxima were skew for main, and hub for the plain pipe build. The deliberately forced fallback peak was late0, so no standalone 20× claim for that exact route. The dispatch can choose this route on other valid input. The public time was not produced on this machine or these synthetic files; actual judging can differ. The independent square-root-degree histogram reference (also a separate input reader, not competitor code) demonstrates paired child CPU examples: lateleaders 92.879→8.602 ms; sparse 77.423→8.388; onewall 68.548→5.051; spill3 57.512→8.883; semiclique 30.846→7.456.

## Algorithm and correctness
- Every toy count grows monotonically from 0 to at most 50. For each positive threshold k, the set of children reaching k only gains members. A query asks for the largest k where at least one member is neither the asker nor a current friend. Degree n−1 gives −1 exactly, even if nobody has a toy. In all other cases an absent positive witness gives 0.
- When there are at most four distinct askers, maintain exact counts of eligible children at each score for each asker, with a 51-bit nonempty mask. A gift transfers one child between adjacent bins only for askers who may use that child; friendship removes them. No friendships and no gifts also admit direct routes.
- In the bitmap route, assign columns to possible earners in decreasing order of **final** score. All possible witnesses of a threshold occupy a prefix. A bit is set in the live threshold mask only on the actual award. The per-asker exclusion row contains self and the friends added so far. A nonzero intersection of live bits with the complement of that row certifies a witness, and an empty intersection rules one out. Searching threshold levels is monotone. If the threshold population exceeds degree+1, an eligible witness exists by counting. If an earner can never be excluded by any asker in the current group, its attained score contributes a shared floor instead of a bitmap column. Some dispatches maintain a few low thresholds by direct counts: reaching a threshold and adding a friendship are monotone, so an excluded-at-threshold count increases exactly once when both conditions first hold. Concentrating the remaining bitmap on high scorers avoids giant sparse tables. Memorized answers are reused only if no intervening friendship for the row and no gift with new score above the previous answer. An overworked row can be replaced by an exact score histogram updated by subscribers. All choices alter storage/work only.
- For broad inputs, maintain an exact top eight. Each new entrant must be among the first eight children to reach some score; otherwise eight earlier entrants of that score already exist. At most 8×50 people can therefore ever enter this maintained list. Only these champion identities need live friendship masks in the filter. If any top-eight member is eligible, the highest eligible one attains the true maximum; if all positive earners fit in the eight and none is eligible, return zero after the universal-neighbor check. Otherwise defer the query, with the eighth score as a valid upper bound. The remaining askers may use the bitmap method on their smaller cohort.
- The general exact fallback groups deferred queries by asker in chronological order. Child v witnesses threshold k from the time of its kth award until the formation of its edge to that asker; a permanent nonneighbor's interval has no finite right endpoint, self never qualifies. Sweep intervals in order of their start to classify queries from highest possible threshold downwards. A permanent nonneighbor bounds further scanning at each threshold; before the first permanent nonneighbor only eventual friends and possibly self occur. Lazy skipping and the observed-neighbor upper bound do not omit a real witness. The maximal path through this fallback is sensitive to data, despite correctness.
- Binaries reserve about 191 MB of static BSS capacity, within the official 2,048 MB limit. No competitor solution, private test, or hidden-data inference used.

## Reproducible evidence
1 official sample; 2,144 exhaustive small update histories (all children queried after every prefix), 3,300 random/saturated histories: **214,249** exact query answers checked by direct Python enumeration against main, plain, fallback and UBSan.
88 full-size inputs, **35,200,000** commands: **17,959,388** F, **4,799,550** A, **12,441,062** Q. Independent validator checks unique friendship pairs, bounds, no self-friendship, toy cap and complete input consumption. Independent C++ reference uses ordinary chronological replay, an adjacency list for light children and per-current-score excluded counts for heavy children (degree threshold 256). All canonical references compared byte-for-byte to four builds on regular input and five executables (including reference) on pipe input. All 88 invert-label/swap-edge/CRLF transformations independently preserve the expected answers and passed on main, plain and UBSan; 100 dedicated page/refill/long-leading-zero/whitespace checks passed on those three builds via file and pipe. Stress includes large cliques/stars, crowded leader pools, clustered and scattered queries, permanent and expiring witnesses, capped toy ramps, deliberate cutoff and sparse table pressure. This tests algorithm and representation; it does not prove a global time bound of 12 ms.

## Replay
From the extracted directory: mkdir -p tmp; sha256sum -c files.sha256; sha256sum -c input-output.sha256; ./build.sh; python3 literal.py main plain fallback checked; python3 parser.py; python3 check.py main plain fallback checked; python3 pipecheck.py; python3 transform.py. For regeneration run python3 gen.py; python3 ghard.py; python3 more.py; for i in 0 1 2 3; do ./spill "$i" > "fixtures/spill$i.in"; done; rerun check.py, then python3 make-alt.py and sha256sum -c input-output.sha256. Timings: CORE=8 RUNS=11 python3 realbench.py main file (then pipe); for plain and for FIXTURES=alternate use RUNS=7; for forced fallback use RUNS=5. Replace the core number on a machine with different allowed CPUs. Frozen binaries might not reproduce binary-identically with other toolchains.

## Independent root replay

One trailing blank was removed before freezing the judging SHA `0340bc3cce0827cddb8e6ed96827270fd13eff1170699067f560fa0c3dc4506a`. The original bytes remain archived. Exact static GNU++23 judge build matched all 88 independent maximum-file outputs; 176 fixture input/output pairs rehashed. Conservative wall gate 11.8 ms against the vetted incumbent of 0.24 s. The explicitly forced interval fallback is slower than normal dispatch on the tested files.
