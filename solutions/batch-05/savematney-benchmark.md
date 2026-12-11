# savematney: local and Kattis statistics

[Problem](https://open.kattis.com/problems/savematney) · [Public statistics](https://open.kattis.com/problems/savematney/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](savematney.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T13:22:38+00:00; verdict/rank observation finished 2026-12-11T13:23:03+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `5f4bf6086613e1d6443257c4d5b37fc04e1abad4afd23435388485a0cc65d1da`.
- Test cases reported: 35/35.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 7.
- Before: #1 0.23 s, #2 0.61 s.
- After: #1 0.01 s, #2 0.23 s.
- Speedup vs post-submission #2: 23×.

## Local validation notes, recorded before judging

# Save Matney: offline screen, 2026-12-11 UTC

**Clears 20× on the frozen 85-family suite.** The [official overall statistics](https://open.kattis.com/problems/savematney/statistics) show #1 **0.23 s (C++)**, #2 **0.61 s (Rust)**. The [problem](https://open.kattis.com/problems/savematney) is ordinary batch I/O. The local 20× cutoff is **11.5 ms**. Conservative local ratio against the positive incumbent: **32.93× CPU / 32.31× wall**. This is not a judge result or rank. Nothing was submitted or published.

| 13 randomized sweeps of 85 maximum-case-count files | Worst median child CPU | Worst median elapsed |
|---|---:|---:|
| Regular input file | 6.817 ms | 6.898263 ms |
| stdin pipe | 6.984 ms | 7.117442 ms |

All four worst medians occurred on the evolved mixed-length family evolution_span3. All 2,210 measured process outputs matched their independent expected bytes. CPU is child user+system time and elapsed is parent monotonic time through captured output, including startup, parsing, and output. AMD EPYC 9V45, CPU 4, GCC 14.2.0, GNU++23 -O2 -pipe -static -s.

**Algorithm:** normalize aliases and unused macro slots, group bounded production patterns by reachable expansion length, and bind unknown expansions to exact target intervals. For up to 64 equally long texts, exact bit masks evaluate substring equality, production capacities, and alternatives together. No input-answer table, probabilistic text equality, or learned prediction. A scalar shape search measured over 20 ms on short maximum-count batches. Bit-parallel search helped these, but difficult mixed-length near-misses still reached 11.6 ms until the final-rule subproblem was memoized.

**Independent checks:** the official 3-decision sample; 465,002 concrete binary-terminal programs and 41,498 membership checks; all 340 capacity vectors at every unary length 1..257 (87,380 decisions). For all 85 full 150-case inputs, a separate exhaustive symbolic verifier enumerated 2,833,932 reachable program shapes and agreed on all 12,750 decisions (4,053 Yes, 8,697 No). All 85 full batches also passed UBSan/bounds. Coverage includes repeated and mutated grammar witnesses, all capacity vectors, long and impossibly long inputs (up to 500 bytes), alias chains, singleton rules, unary/primes, exact 63/64/65 batching boundaries, whitespace without a trailing newline, and structured impossible low-alphabet texts. A search over 11,900 seeded cases and 21,600 further mutation probes selected difficult positive/negative and mixed-length batches. This is a stress screen, not an exhaustive performance bound over all sentences.

Source SHA-256: 5f4bf6086613e1d6443257c4d5b37fc04e1abad4afd23435388485a0cc65d1da. See PROOF.md, oracle logs, fixture hashes and raw JSON timing records. To regenerate offline in a fresh directory, run `bash reproduce.sh /path/to/empty/output 4`.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. All 85 full 150-case inputs matched the independent bounded grammar oracle in both file and actual pipe modes (170 full-batch comparisons). Conservative local wall gate 7.2 ms against the vetted incumbent of 0.23 s.
