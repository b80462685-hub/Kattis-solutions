# substringswitcheroo: local and Kattis statistics

[Problem](https://open.kattis.com/problems/substringswitcheroo) · [Public statistics](https://open.kattis.com/problems/substringswitcheroo/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](substringswitcheroo.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T12:02:59+00:00; verdict/rank observation finished 2026-12-11T12:03:15+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `c0f3e13bf1813626177c3effd677ed5d7f060256d09ad71cd6a497fd0bd47e6e`.
- Test cases reported: 17/17.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.23 s, #2 0.26 s.
- After: #1 0.02 s, #2 0.23 s.
- Speedup vs post-submission #2: 11.5×.

## Local validation notes, recorded before judging

# Substring Switcheroo: offline screen, 2026-12-11 UTC

**Clears 20× locally; not a judge result.** The saved official overall runtime table lists a Rust solution first at **0.23 s**. The resulting local target was **11.50 ms**. Our conservative worst per-family median across both frozen-source campaigns was **7.052 ms child CPU and 7.220 ms wall**, both on piped random pairs differing in their whole-string multisets by one letter. These correspond to **32.61× CPU and 31.86× wall** versus the displayed public incumbent. No external judge submission, rank, speedup over an eventual runner-up, or repo publication is claimed.

| Frozen replay | Regular CPU / wall | Piped CPU / wall |
| --- | ---: | ---: |
| 29 maximum-size families, 15 rounds per family and path | 6.995 / 7.067 ms | 7.052 / 7.220 ms |
| 30 families including an additional sustained 64-bit collision family, 15 rounds | 6.659 / 6.709 ms | 6.728 / 6.816 ms |

Each input contains the maximum ten test cases, both strings length 1000 in all ten. All 300 full fixture pairs matched an independent diagonal ordered-map reference on complete output, in every timed replay. Cases cover alphabet sizes 2–26, imbalances, near-identical whole-string counts, separated alphabets, periods and broken periods, grouped symbols, planted matches, whitespace, and engineered table-bucket and full additive-hash collisions. On the additional sustained full-hash collision family, regular and piped medians were 4.602 and 4.578 ms CPU. The output pipe was used for both modes; all processes were pinned to CPU 4 (AMD EPYC 9V45), with child rusage CPU and monotonic wall timings.

The official sample (4 pairs), 29,224 exhaustive short binary/ternary pairs, and 1,100 further random literal-oracle pairs also passed. The exhaustive set alone includes **9,154** cases with differently spelled longest answers and **922** with nonmonotone feasible length sets. The release never treats a hash hit as proof; a separate counter build confirmed actual rejections of deliberately equal complete 64-bit hashes. Exact correctness and the deterministic O(n² log n) time cap are proved in `PROOF.md`.

Frozen source: `substringswitcheroo.cpp`, SHA-256 `c0f3e13bf1813626177c3effd677ed5d7f060256d09ad71cd6a497fd0bd47e6e`. Binary: `0f103cb995890d1b6c54b9fb9f5a4123d5395a13a6f0613912e8043d409a66dd`, GNU g++ 14.2.0, `-std=gnu++23 -O2 -static -s`, no target-specific flags. `full30-{file,pipe}.json` contain all raw final timings. `fixture-sha256.txt` hashes every input and reference answer; `hashes.txt` captures the source, reference, snapshots, proof, and reports.

## Independent replay

Exact frozen SHA c0f3e13bf1813626177c3effd677ed5d7f060256d09ad71cd6a497fd0bd47e6e reproduced with judge-style GNU++23 static/link flags. Official sample (4 pairs), 29,224 exhaustive cases and 1,100 random literal cases passed. All 30 legal full-size inputs (300 pairs) matched a fresh independent reference run; fixture suite includes deliberate exact 64-bit collisions, nonmonotone eligible lengths, and tie-breaking. Root pinned nine-run worst wall median 6.826 ms via file and 6.807 ms via pipe. Retain prior conservative 7.220 ms wall vs 0.23 s positive incumbent; prepare this first after the external hold and a fresh GitHub verification. No POST or push.
