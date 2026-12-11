# thief: local and Kattis statistics

[Problem](https://open.kattis.com/problems/thief) · [Public statistics](https://open.kattis.com/problems/thief/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](thief.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T06:43:32+00:00; verdict/rank observation finished 2026-12-11T06:44:16+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `308efd2eaf60f69e15fe82b0a8eab5e2b46eb32fd2508ee353c230afc0c35060`.
- Test cases reported: 32/32.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.54 s, #2 0.55 s.
- After: #1 0.05 s, #2 0.54 s.
- Speedup vs post-submission #2: 10.8×.

## Local validation notes, recorded before judging

# Thief exact all-capacity knapsack

Official normal batch [statement](https://open.kattis.com/problems/thief) and [public statistics](https://open.kattis.com/problems/thief/statistics), read-only inspection. The displayed public minimum was **0.54 s** (Jeremy Lim). The problem has one test case, n≤1,000,000 items of size≤300 and positive value≤10^9, and asks for all k≤100,000 capacities. No submission or online judging was performed.

## Exact algorithm

Group by size, sort each group, and retain at most floor(k/size) items of that size. The best take-t value of a group is its sorted prefix sum P(t), and P is concave.

**Certified substitutions.** An anchor size a with at least floor(k/a) items can offer an unlimited surrogate with value equal to its lowest retained item. If the surrogate recipe uses q copies of size a and total recipe weight at most w, then a feasible solution using a candidate of weight w must leave at least q unused among these floor(k/a) anchor items: it can have at most floor((k−w)/a) such items already. Use an unbounded DP on sizes up to 300 to price recipes made of previously kept anchor groups. A non-anchor item no more valuable than a valid replacement recipe can be dropped. Recipes contain only kept anchors, so repeated replacements remain valid even if the original solution contained multiple removed items.

**Fractional tail certificates.** Merge all retained size groups by exact density order, compute the floor F(c) of the fractional optimum, and keep a starter subset with weight just past k. Process the starter groups in increasing size and compute their exact DP D. Stop each starter stage at its current total available weight, beyond which that stage's DP is constant. For a remaining item (w,v), if D(c)≥v+D(c−w) for all c≥w, adding that item first changes no entry. All distinct-item transfers commute, so any such no-op items may be removed simultaneously before processing the others. A cheap sufficient threshold comes from subtracting the maximum current fractional gap from floor(w·μ), where μ is the lowest fractional marginal density through capacity k.

For each remaining group, its maximum individual value v gives the stronger per-capacity upper bound v+F(c−w) on any solution that contains one of its items. The residual fractional pack may reuse that item, which only relaxes the bound. If this upper bound does not exceed the starter D(c), the group need not be applied at c even after some other tails are solved. Each group is thus applied only up through the last capacity where this strict upper-bound test permits an improvement.

**Exact convolutions.** For size w and residue r, output row i is max over source j of F_r(j)+P(i−j), where F_r(j) is the old DP at capacity r+w·j. Concavity of P gives nondecreasing rightmost maximum columns. Either SMAWK or a clipped monotone divide-and-conquer is used. A linear penalty extends P outside the feasible interval; its slope magnitude exceeds w·10^9, which dominates every possible increase of the old DP between nearby columns of this residue. Thus an invalid column cannot win. For segments shorter than the larger searches, simple exact kernels are used. A running unbounded convolution with value P(1) identifies reset rows. At a row i where the upper convolution equals F_r(i), every older source j<i is dominated at i and remains dominated after i, because all subsequent P marginals are bounded by P(1). This separates the actual convolution into independent episodes.

Flat or very short groups use exact sliding maxima, descending one-item updates, or runtime-dispatched contiguous vector kernels. The complete scalar path solves the same problem, with no AVX-512 requirement. Input streams in reusable blocks and output and DP use signed 64-bit values.

## Reproduction

From the problem directory:

    export W=/workspace/shared/thief-replay
    mkdir -p "$W/data" "$W/tmp"
    export TMPDIR="$W/tmp"
    for script in gen extra stress; do python "validation/$script.py" "$W/data"; done
    g++ -std=gnu++23 -O2 -static -s thief.cpp -o "$W/final"
    g++ -std=gnu++23 -O2 -static -s -DTH_SCALAR thief.cpp -o "$W/final-scalar"
    g++ -std=gnu++23 -O2 -fsanitize=undefined -fno-sanitize-recover=all thief.cpp -o "$W/final-ubsan"
    g++ -std=gnu++23 -O2 -static -s validation/reference.cpp -o "$W/reference"
    python validation/unit.py "$W/final" "$W/final-scalar" "$W/final-ubsan"
    for f in "$W"/data/th-*.in; do
        "$W/reference" <"$f" >"$W/expected"
        for e in final final-scalar final-ubsan; do
            "$W/$e" <"$f" | diff -u "$W/expected" - || exit
        done
    done
    python validation/paired.py 13 "$W/final" "$W/data"

The independent small Python oracle is ordinary item-by-item reverse-capacity 0/1 DP, without grouping or exclusions. The large C++ oracle convolves every complete size group in increasing size order using monotone divide-and-conquer, with no anchor pruning, fractional filter, restricted support or episodes. The tests compare the entire reported capacity arrays. The suite includes near-exact or tied densities, rare quality bands, understocked or overstocked weight classes, simplex phases around capacity cliffs, sparse weight supports and maximum-width decimal input.

## Results

GCC 14.2.0, AMD EPYC 9V45, GNU++23 -O2 static. Benchmarked on one pinned CPU, after warm-up, with regular-file input, output writes to /dev/null, and shuffled end-to-end launches. The preparer uses exact counting when one or two narrow value intervals are verified, or selection/radix/comparison sorting otherwise.

| Run | Fixtures | Repetitions each | Median of medians | Worst wall median |
| --- | ---: | ---: | ---: | ---: |
| Native primary | 32 | 13 | 16.111 ms | 21.900 ms |
| Native replay | 32 | 9 | 16.456 ms | 21.993 ms |
| Forced scalar | 32 | 5 | 24.244 ms | 35.698 ms |

All fixtures have n=1,000,000; 31 have k=100,000 and the tiny-capacity control has k=13. The native worst was resident-bands in both runs, corresponding to **24.66× and 24.55×** against the displayed 0.54 s. That comparison is local only; it does not predict a judge time.

All **3,100,013** capacity answers across these fixtures matched the independent reference in the native, forced scalar, and UBSan builds. The same builds also passed 1,500 small direct DP, 126 literal subset, and 90 SIMD-sized direct DP cases, as well as all three official samples, CRLF/no-final-newline variants, and oversized-header/record whitespace. The extra small battery is available as validation/medium.py.

Source SHA256: 308efd2eaf60f69e15fe82b0a8eab5e2b46eb32fd2508ee353c230afc0c35060.

## Independent pre-submission replay (2026-12-11 UTC)

The exact source and judge-style GNU++23 -O2 static/link flags passed the three official samples, 1,500 direct 0/1 capacity oracles, and complete-array comparisons on 32 million-item fixtures (3,100,013 answers). The worst seven-launch wall median was 22.536 ms (resident bands); the gate rounds this up to 22.6 ms, a 23.89× raw comparison to the 0.54 s prior Kattis result. This local screen and any later Kattis time are separate measurements.
