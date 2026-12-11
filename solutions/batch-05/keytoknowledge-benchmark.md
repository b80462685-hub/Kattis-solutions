# keytoknowledge: local and Kattis statistics

[Problem](https://open.kattis.com/problems/keytoknowledge) · [Public statistics](https://open.kattis.com/problems/keytoknowledge/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](keytoknowledge.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T14:23:08+00:00; verdict/rank observation finished 2026-12-11T14:23:20+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f16a3561a52bb4e6857cb072d8cb46475dd34681424088a420d97a0a13d8dd5e`.
- Test cases reported: 2/2.
- Judge runtime: 0.00 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.17 s, #2 0.20 s.
- After: #1 0.00 s, #2 0.17 s.

## Local validation notes, recorded before judging

# Key to Knowledge — 2026-12-11 UTC, offline native replay

Candidate: key.cpp (10,586 bytes), SHA-256 f16a3561a52bb4e6857cb072d8cb46475dd34681424088a420d97a0a13d8dd5e. Ordinary batch. Official anonymous CLI pages archived here: [statement](https://open.kattis.com/problems/keytoknowledge), [statistics](https://open.kattis.com/problems/keytoknowledge/statistics). First all-language times at capture: 0.17, 0.20, 0.21 seconds. No credentials, submissions or repository pushes; no judge rank/ratio claim.

**Local performance.** GCC 14.2, GNU++23 -O2 -static -s, CPU 7. A second build disables tree vectorization; no architecture-specific features in either candidate. All 327 batches × 11 shuffled rounds × 2 builds × 2 input transports = 14,388 fresh processes, output compared against the separate reference on every run. Timed from launch through exit; CPU is child user+system. The entries are maxima, over batches, of within-batch medians in ms (not medians pooled across files):

| Build | stdin | Max CPU | Max wall | Wall against .17 |
|---|---|---:|---:|---:|
| prod | regular | 7.889 | 7.9694 | 21.33× |
| prod | real pipe | 7.911 | 8.1173 | 20.94× |
| scalar | regular | 7.760 | 7.8575 | 21.64× |
| scalar | real pipe | 7.639 | 7.8160 | 21.75× |

Controlling batch was hunt-z-ultranear-10 via pipe. The 8.5-ms 20× wall budget is passed by only 0.3827 ms; reserves of local hardware noise and judge mismatch still matter. Raw per-run and median TSVs and the shuffled benchmark script are in replay/. No intentional slowdown.

**Correctness:** 1 official sample with 3 subcases. Direct literal enumeration of all keys checked 64,288 exhaustive ordered exam transcripts (including inconsistent ones) at very small widths and 7,000 more random cases with up to 20 questions; both candidate builds agree. Every seventh literal batch also ran under ASan+UBSan (102 batches). A separate unconditional half-enumeration oracle directly counts correct bits on each quarter against every row, enumerates all masks in both halves, and joins the exact packed score vectors without pivot selection, compression, modular elimination or propagation. All 327 full legal 100-case files matched: 32,000 instances have m=30; 406 m=29; 294 m=27. The reference enumerated 2,124,333,056 half-assignments. There were 1,620 unique answers, 573 zero-solution cases and 30,507 multi-solution cases. A third, separate oracle obtained an affine superset over GF(2) by subtracting actual-grade equations and dividing by two, then enumerated the affine cube and literally checked every original Hamming distance (or proved an inconsistent parity). It checked 448 additional cases, a subset of the full cases. All 327 full batches also passed ASan+UBSan; leak detection disabled for the ptrace sandbox, bounds/UB checks remain enabled.

**Corpus:** random, extreme, equal-central and nearly equal-central scores, deliberately wrong parity, crafted contradictions, low-rank and repeated columns, simplex and cyclic incidence, block flips and complements, row permutations, sparse-ball and sparse-edge centers, low-dimensional shared generators, affine cuts, disjoint supports, known keys near the boundary and mixed cases. In two separate challenge passes, slow individual cases were chosen from synthetic candidates and used to create 35 legal maximal-size batches of question/answer/row isomorphs; these are INCLUDED in the maximum. Some older prototypes failed: a normalized sparse-11 challenge was ~16.5 ms before packed propagation. Final numbers use only the frozen source, with misses of prototype variants kept in replay/compare*.log. The time-selected adversarial files on disk are authoritative; re-running the hunt can select different members as timings vary.

**Replay from this directory:**

    export TMPDIR="$PWD/replay/tmp"
    g++ -std=gnu++23 -O2 -static -s key.cpp -o replay/prod
    g++ -std=gnu++23 -O2 -static -s -fno-tree-vectorize key.cpp -o replay/scalar
    g++ -std=gnu++23 -O2 -mpopcnt replay/reference.cpp -o replay/reference
    g++ -std=gnu++23 -O2 -mpopcnt replay/affine.cpp -o replay/affine
    g++ -std=gnu++23 -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie -no-pie key.cpp -o replay/san
    diff replay/sample.ans <(replay/prod <replay/sample.in)
    python replay/full.py
    ASAN_OPTIONS=detect_leaks=0 python replay/literal.py
    python replay/extra.py
    taskset -c 7 python replay/bench.py

The static solver never requires POPCNT or other special CPU instructions (only the independent reference builds use -mpopcnt for local verification speed). Input generators: replay/generate.py, hard.py, extreme.py, hunt.py and hunt2.py. All sampled data are synthetic, independent of any judge tests. See proof.md for full correctness and guards.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root replay matched all 327 independent reference outputs (32,700 exam instances). Conservative local wall gate 8.2 ms against vetted overall 0.17 s, based on the largest worker file/pipe/portable median; the preferred 20× gate is narrow.
