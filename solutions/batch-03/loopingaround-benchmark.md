# loopingaround: local and Kattis statistics

[Problem](https://open.kattis.com/problems/loopingaround) · [Public statistics](https://open.kattis.com/problems/loopingaround/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](loopingaround.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T03:33:07+00:00; verdict/rank observation finished 2026-12-11T03:33:42+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `d49b47af37113f2c3207079f0034158dbfce966c7edb4474cfb8f0e4e23da3e3`.
- Test cases reported: 37/37.
- Judge runtime: 0.05 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.47 s, #2 0.53 s.
- After: #1 0.05 s, #2 0.47 s.
- Speedup vs post-submission #2: 9.4×.

## Local validation notes, recorded before judging

# Looping Around: separate offline candidate

[Official statement](https://open.kattis.com/problems/loopingaround) checked by public GET: up to 200,000 points in a case, 1,000,000 total, distinct coordinates in the prescribed ±10^9 box, 7-second CPU limit. [Public ranks](https://open.kattis.com/problems/loopingaround/statistics) listed 0.47 s first and 0.53 s second when checked. No judge submission or authentication was attempted; the earlier source and gate are now archived.

## Why it works

The horizontal and vertical matches are each forced: along a fixed coordinate, the first unmatched point must be joined to the next still-unmatched point, since a segment cannot have an input point in its interior. Each coordinate group must therefore have even size. The union of the two matchings has degree two at every point. An accepting instance must be a single cycle and must have no proper crossing. Nonincident endpoint intersections are excluded by consecutive pairing and distinct input points; collinear matched segments have disjoint interiors.

Sweep along x with the horizontal edges meeting a cut as the frontier. Before checking vertical intervals of a column, remove horizontal endpoints that end there and delay inserting those that begin there. Then a proper crossing exists exactly when some continuing horizontal y lies strictly between the two y endpoints of a vertical interval. The processed part also consists of paths pairing frontier endpoints, unless a cycle already closed. Two starts create a new pair; a mixed event replaces the ending endpoint; two ends splice their paths or close a component. An early closed component is necessarily invalid. At the final column, acceptance requires no other open components.

The **small-frontier fast path** implements this using the raw y coordinates, avoiding a global y sort whenever there are at most four active horizontals at every cut. It keeps stable slots for the current pairs and allows temporary extra slots within a column. If a column is wider, the solver orders all y coordinates once, reconstructs the bitmap and partner array from the saved cut, and continues the same sweep. Three levels of bitmaps cover general-size inputs; a single word or two levels suffice on small rank sets. The transition does not revisit the already checked columns. Both x-only radix sorting with within-column y sorting and stable y-only radix sorting keep the coordinate-order invariants. An adaptive top radix limits bucket scans for many medium cases, and concentrates clustered coordinate cases into a compact local radix.

Axis sampling only chooses an orientation, which cannot change the answer. The XOR check is a necessary parity check, not an acceptance criterion; it cannot reject a valid solution.

## Checks and reproduction

Both official samples passed. An independent enumerator searched for an actual alternating Hamiltonian loop with exact segment-intersection checks on 7,800 small graphs, with 3,020 positive cases. It includes valid spirals and combs, perturbed geometries, multiple components, and arbitrary signed coordinate transforms. All 15 generated million-point batches match the approved original byte for byte. They include valid wide staircases, high-frontier spirals, two comb orientations, random forced single cycles with proper crossings, disconnected even-parity sets, separate column and row floods, many valid rectangles, a million one-point cases, and medium/small and tightly clustered batch stresses.

GCC 14.2.0, GNU++23 -O2 static, AMD EPYC 9V45. The benchmark interleaves seven old/new process trials per family and destination (/dev/null and a fully drained pipe); CPU is user plus system from wait4. Every output line is read in the pipe trials. Raw min/median/max summaries are in bench-log.txt.

### Timing outcome

| Fully drained stdout, worst family median | Approved original | New |
|---|---:|---:|
| CPU | 56.29 ms | **23.21 ms** |
| Wall | 56.56 ms | **23.39 ms** |

The 0.47 s incumbent implies a 23.50 ms local threshold at 20×. The new candidate passes on worst family median (**20.25× CPU**, **20.09× wall**), narrowly, not on every trial. The limiting batch here was 500 medium-sized wide spirals. Selected CPU medians: clustered medium 21.83 ms, 10,000 small spirals 22.26 ms, five large spirals 21.48 ms, five large staircases 18.37 ms, random crossed cycles 16.32 ms, 250,000 rectangles 9.30 ms. The longest single CPU trial for the candidate was a 37.39 ms disconnected-input outlier. These are local results and not a prediction of judge timing.

```sh
g++ -std=gnu++23 -O2 -pipe -static -s loop_fast.cpp -o /tmp/la_final
g++ -std=gnu++23 -O2 -pipe -static -s ../loopingaround.cpp -o /tmp/la1
for i in 1 2; do /tmp/la_final <sample$i.in | diff -u sample$i.ans -; done
python tests.py /tmp/la_final
python tests.py /tmp/la_final /workspace/shared/loopingaround_workloads
python final_test.py /tmp/la1 /tmp/la_final /workspace/shared/loopingaround_workloads
```

Root replay using exact runner GNU++23 -O2 static flags: both samples and 7,800 geometry oracles passed, 15 million-point batches match and retimed (seven runs), worst wall median 23.87 ms.
