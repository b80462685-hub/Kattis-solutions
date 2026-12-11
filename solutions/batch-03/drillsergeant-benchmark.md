# drillsergeant: local and Kattis statistics

[Problem](https://open.kattis.com/problems/drillsergeant) · [Public statistics](https://open.kattis.com/problems/drillsergeant/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](drillsergeant.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T04:23:14+00:00; verdict/rank observation finished 2026-12-11T04:23:44+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `ee1c7760de110262b5f4f4e7ed58645ec212f39f203c23669f9eae8b6ec2c08a`.
- Test cases reported: 21/21.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.28 s, #2 0.42 s.
- After: #1 0.04 s, #2 0.28 s.
- Speedup vs post-submission #2: 7×.

## Local validation notes, recorded before judging

# Drill Sergeant: exact offline alternate

Candidate: `drill.cpp` in this subdirectory. The earlier source and gate are now archived. [Kattis statement](https://open.kattis.com/problems/drillsergeant) and [public statistics](https://open.kattis.com/problems/drillsergeant/statistics). Reference for local screening: the previously verified 0.28 s public entry. No submission or judge run.

## Algorithm and correctness

1. **Only potentially relevant pairs.** A dislike pair is harmless if one endpoint is never queried. For a small label span, an exact direct array detects this. For a wide span, partition the label into a high bucket and a 13-bit low part. Candidate membership is checked exactly within the bucket; the surviving endpoint records are sorted by high bucket and low part, and then assigned increasing ranks. This introduces no hash-table dependence. AVX2 sorts tiny buckets and parses verified fixed-width input batches; there are scalar fallbacks.
2. **Collapse inert cats, not their blocking effect.** Only endpoints of the remaining pairs can be upset by a neighbor. Between consecutive such endpoints, any nonempty set of inert cats can be represented by one neutral slot, without changing any disliked adjacency. The real number of cats still contributes (3) per cat; maintain each neutral slot's live count separately. If no pair qualifies, output the base count; with one pair, directly track the two endpoints and the number of cats between them.
3. **Extra safe pruning for toggles.** A cat after its final insertion never moves again. If such a cat between a pair is already permanently present before the first instant the two endpoints could coexist (the later of their first insertions), the edge cannot ever be adjacent. Block minima give a sufficient certificate that discards only such impossible edges. If many pairs disappear, collapse the newly inert slots a second time. This does not discard the cats' ability to block other pairs.
4. **Insert-only interval evaluation.** A slot appears at its first insertion. A dislike pair ((a,b)) starts being adjacent at the later of the two first times, provided every interior slot appears later. It stops at the earliest interior slot's appearance, or never. Compute the exact earliest interior time using range minima over complete blocks and a scan of the at most two partial blocks. On its active interval the pair contributes (349); at a vertex, active incoming and outgoing dislike indicators have product contributing (2881). Process starts and ends as signed changes, adjusting this product exactly even if several events happen together. A dense insert-only case dominated by near pairs instead starts from the final filled line and deletes cats in reverse order via a doubly linked list.
5. **General toggles.** A three-level occupancy bitmap finds an inserted slot's predecessor; its successor and both neighbors of a removed slot come from packed links. Only the adjacent edges (a\to x\), (x\to b\), (a\to b\) and the double-incidence terms of (a,x,b) change. In particular with unchanged adjacent outer indicators (p,s), replacing (e=(a,b)) by (f=(a,x),g=(x,b)) adds (349(f+g-e)+2881[p(f-e)+s(g-e)+fg]), separate from the base (+3). Hate predicates are exact: a small-offset mask, compact sorted/unsorted far lists, or a dense bitset for very high-degree rows.
6. **Score formula.** Each disliked adjacent pair increases the two ordinary scores by (323-3=320) and (32-3=29), totaling (349). If a cat dislikes both neighbors, the extra over the two additive increments is (3233-3-349=2881). The formula therefore handles all four cases. The maximum possible sum with 300,000 cats is below (10^9).

## Validation and timing

```sh
g++ -std=gnu++23 -O2 -Wall -Wextra -Wshadow -static -s drill.cpp -o drill
g++ -std=gnu++23 -O2 -static -s ../drillsergeant.cpp -o original
g++ -std=gnu++23 -O2 -static -s reference.cpp -o reference
diff -u sample.out <(./drill < sample.in)
python oracle.py ./drill
python bench.py ./drill ./original
```

The Python oracle recomputes each individual's full discontentment on the explicitly sorted line. The separate maximum-size C++ oracle maintains an STL set and subtracts/recomputes local *individual* scores from their four cases, without rank compression, gap collapse, a bitmap, or weighted-edge arithmetic. Thirteen (n=10^9,m=10^5,q=3\cdot10^5) families include dense/spread labels, mixed commands, near/far dislike edges, high-degree vertices, no qualifying edges, and many inert separators. Inputs are in the shared fixture directory. The hostile-label test is additional and uses the independent maximum-size oracle only.

For the hostile family the exact label harness chooses 300,000 distinct labels hashing to the first 1,024 home buckets of the previous source's linear-probing rank table. Inserting them into that implementation has aggregate probe-distance at least (300000\cdot299999/2-300000\cdot1023>44.6\) billion: the occupied indices have sum at least (0+\cdots+299999), and every home index is at most 1023; there is no wrap because at most 300,000 insertions are made into over one million slots. This is a property of the previous local source, not a claim about a hidden judge submission. The alternate uses deterministic classification and sorting on this same legal input.

Local clocks: fresh process CPU and wall, replayed regular file, stdout discarded after formatting; AMD EPYC 9V45 and GCC 14.2.0. Comparing local time with the public 0.28 s is a screening ratio, not a measured judge speedup.

Final checks: official sample matched; 4,000 independently recomputed small cases passed, as did 800 with AVX2 disabled and 700 under ASan+UBSan. All 13 regular max families matched both old source and independent C++ oracle. The hostile family matched the independent oracle and the scalar-only alternate. Full-size regular-file and piped parsing agreed, and sanitizer builds also ran three full-size fixtures.

Final nine-run CPU medians included 20.15 → 7.30 ms (dense insert path), 21.37 → 7.19 ms (dense random insert), 20.53 → 9.28 ms (dense toggles), 20.22 → 13.88 ms (wide random inserts), 18.21 → 14.87 ms (wide random toggles), and 15.04 → 5.31 ms (no relevant pairs). Worst regular CPU median was 14.87 ms and worst regular CPU sample 15.42 ms. The hostile fixture was 17.20 ms median / 18.75 ms maximum CPU in 17 repeats. This is roughly 18.8× median local screening on the regular maximum set and 16.3× on the hostile structure, not a strict 20× result. See `final.log` and `final-hostile.log`.

Production source SHA-256: `ee1c7760de110262b5f4f4e7ed58645ec212f39f203c23669f9eae8b6ec2c08a`.

Root replay used exact local GNU++23 -O2 static flags. Matched sample, 4,000 direct oracle cases, and all 14 maximum-size outputs against independent reference, with worst nine-run wall median 16.706 ms.
