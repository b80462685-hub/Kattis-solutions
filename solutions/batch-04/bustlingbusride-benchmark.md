# bustlingbusride: local and Kattis statistics

[Problem](https://open.kattis.com/problems/bustlingbusride) · [Public statistics](https://open.kattis.com/problems/bustlingbusride/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](bustlingbusride.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T11:52:40+00:00; verdict/rank observation finished 2026-12-11T11:53:14+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `34bf32dd52db84153f485a26c2065a756dafa84c7669359cbd850e94361b8df6`.
- Test cases reported: 66/66.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 3.
- Before: #1 0.43 s, #2 0.62 s.
- After: #1 0.01 s, #2 0.43 s.
- Speedup vs post-submission #2: 43×.

## Local validation notes, recorded before judging

# Bustling Bus Ride — local speed screen

[Official statement](https://open.kattis.com/problems/bustlingbusride) and [public statistics](https://open.kattis.com/problems/bustlingbusride/statistics). Ordinary single-output batch; public all-languages #1 0.43 s, #2 0.62 s. The prospective baseline is the faster **0.43 s**. No judged or GitHub submission by this lane.

Original source `bustlingbusride.cpp`, SHA-256 `34bf32dd52db84153f485a26c2065a756dafa84c7669359cbd850e94361b8df6`. No machine-specific instructions. Frozen build: GNU++23, GCC 14.2.0, `-g -O2 -static` and Kattis linker flags, as in `build.sh`.

## O((n+b) log b) solution

For a nonempty consecutive queue segment [i,j), sort its **distinct** destination stops. A passenger whose destination has rank h boards h times and exits h times. Consequently this group's completion time is C(i,j) = driving time to its farthest stop + 2w times the sum of those ranks over all passengers. The passenger who exits last determines the bus's completion.

Let F(i) be the optimum for the remaining queue if the first bus starts now; B(j)=r+F(j) for j<n and B(n)=0 when there is no second bus. Then F(i) is the smallest, over j>i, of max(C(i,j), B(j)). Removing a queue prefix can only improve the suffix schedule, so B is nonincreasing. C(i,j) is nondecreasing in j and when i moves left. Thus only the two splits immediately around C(i,j) ≥ B(j) need consideration. Going backwards through i, this crossing moves only to the left: a single deque window suffices. No binary search on time.

The Fenwick tree packs the number of people and distinct destinations in each prefix into separate halves of one 64-bit word. Adding a person at an existing stop adds that stop's rank. Adding a new stop adds its new rank and increments one rank for every existing passenger going farther. Removal is the inverse. A monotone deque tracks the farthest stop. There are n insertions, at most n removals, and at most n hypothetical insertions to evaluate a neighboring split. All times and rank sums use 64-bit arithmetic.

## Checks and timings

- All **3 official samples** and **1,700** deterministic small independent tests: enumerate every cut pattern, and for each group literally simulate every boarding, exit and reboarding action at every occupied stop.
- **43 large legal fixtures**, all n=100,000, 42 also b=100,000, including endpoint-heavy, clumped, shuffled, monotone, sawtooth, single-, two- and many-stop, frequent/late departures, equal costs, wide inputs with mixed whitespace, and skewed driving times. Every answer independently checked with a binary search on the global deadline, greedy maximal feasible bus prefixes, and a separate epoch-stamped segment tree. One fixture's exact answer is **2,876,990,960**, beyond signed 32-bit.
- Additional closed-form checking for every all-equal or all-distinct destination case: group of k people incurs 2wk or wk(k+1), respectively, with explicitly maintained farthest-stop travel time.
- AMD EPYC 9V45, CPU 3, 13 fresh process executions per family (559 runs). Maximum per-family median **7.184 ms CPU / 7.2521 ms wall**, both on clustered cascading destinations and late buses. Relative to the 430 ms incumbent this is **59.86× CPU / 59.29× wall**. Initial 38-family CPU 2 run (11 repetitions/family) had maxima **7.858 ms CPU / 7.9512 ms wall**; use 7.9512 ms as the conservative screening time (54.08×). These are predictions, not a Kattis speedup.

`final43.json` contains raw times. `screen.json` records source/binary and fixture hashes. `cases/` preserves exact inputs and expected outputs. Replay with `./build.sh; python verify.py small; g++ -O2 -std=gnu++23 oracle.cpp -o oracle; python verify.py oracle; CORE=3 REPS=13 python bench.py; python closed.py`.

## Independent root replay

Exact source rebuilt with Kattis GNU++23 -O2 static flags. Seven repetitions of both file and subprocess pipe input on all 43 independently answered full-size workloads matched exactly (602 comparisons). Root unpinned worst family medians: 7.805 ms file and 8.397 ms pipe. The conservative 8.4 ms local screening time compares against the pre-submission 0.43 s incumbent; it is not a judged result.
