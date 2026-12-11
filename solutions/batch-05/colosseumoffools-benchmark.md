# colosseumoffools: local and Kattis statistics

[Problem](https://open.kattis.com/problems/colosseumoffools) · [Public statistics](https://open.kattis.com/problems/colosseumoffools/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](colosseumoffools.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T15:43:22+00:00; verdict/rank observation finished 2026-12-11T15:43:45+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `c43851fe8820601f0997be9a5c48033e8ffbb6cf07817dd433044a501668fb89`.
- Test cases reported: 29/29.
- Judge runtime: 0.04 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.44 s, #2 0.58 s.
- After: #1 0.04 s, #2 0.44 s.
- Speedup vs post-submission #2: 11×.

## Local validation notes, recorded before judging

# Colosseum of Fools: offline screen, 2026-12-11 UTC

The saved [official overall runtime statistics](https://open.kattis.com/problems/colosseumoffools/statistics) show a positive incumbent of **0.44 s (C++)**. The [statement](https://open.kattis.com/problems/colosseumoffools) describes ordinary batch I/O, not an interactive or scored task. The local 20× cutoff is 22 ms. Across the frozen families, the worst local median was **18.180 ms CPU (24.20×) / 18.582 ms elapsed (23.68×)**. Neither the local ratio nor the incumbent establishes a judge result or rank. Nothing was submitted or published.

| 11 randomized sweeps of all 38 input families | Max family median child CPU | Max family median elapsed |
|---|---:|---:|
| Regular file | 18.180 ms | 18.582 ms |
| stdin pipe | 16.845 ms | 17.598 ms |

All four worst medians occurred on the rotated/split periodic family. Process startup, input reading and stdout capture are included; CPU is child user+system time, wall is parent monotonic time through captured output. Every timed output matched its reference digest. AMD EPYC 9V45, CPU 4, GCC 14.2.0, GNU++23 -O2 -pipe -static -s. The 836 runs, family-level medians, snapshots in the parent directory and fixture byte digests are retained.

**Correctness:** Both official samples. Python stable sort of literal expanded strings on 900 exhaustive ordered binary dictionaries (every word up to length four; every nonempty token row of length at most five) and 1750 independent generated instances, totaling 205569 compared row positions. A diagnostic binary forces the general compressed branch or its pivot fallback and also matched 713 cases, including 190 that completed the general run-code path. On all 38 stress families, a separate C++ stable sort using direct string-piece comparisons reproduced the expected output, and a full undefined-behavior/bounds sanitizer pass reproduced it as well.

Families cover dictionary/row/total-token/byte maxima; full output and duplicate ties; equal expanded text despite different tokenizations; unrelated short vocabulary; numeric IDs/CRLF; deep and wide common prefixes; one long token versus 100000 short tokens; scrambled 3900-character shared prefixes; long and multiple incompatible periods; rotation and incomplete codeword boundaries; rare aperiodic exceptions, long duplicate tokens and rows over 14 billion implicit bytes. Not every individual fixture simultaneously attains every numerical maximum. Earlier direct comparators exceeded 100 ms on split-prefix families and one second on periodic ones.

**Frozen source:** c43851fe8820601f0997be9a5c48033e8ffbb6cf07817dd433044a501668fb89. See PROOF.md and oracle.log. To regenerate in a fresh directory, run `bash reproduce.sh /path/to/empty/output 4`. No network or credentials are required.

# Why the ordering is exact

Use lexical order on lowercase bytes with an end marker smaller than every letter. Break equal expanded strings by original row number. Counting and radix partitions are stable; any comparison-sort leaf explicitly preserves the index tie-break.

1. Canonicalize identical dictionary words by a bytewise MSD sort plus an exact adjacent comparison. If all dictionary words are powers of the primitive root of the first word (KMP finds the period; byte comparisons verify every word), every possible expansion is a power of that word, so sorting by total byte length suffices.
2. A prefix-free token alphabet admits an order-preserving word-to-rank code: on the first unequal token, neither token ends before the first differing byte. Thus a stable MSD sort of rank sequences is exact. The dictionary words that are not proper prefixes of any other dictionary word are prefix-free as well. If only a few rows use other words, sort those separately and merge exactly.
3. When the finite space of possible token tuples is tiny, sort one representative per observed tuple. Coalesce successive representatives whose full expanded strings are bytewise equal before assigning intervals. Fill those intervals in input order. For short total expanded size, an ordinary stable MSD of the actual bytes is exact. Zero padding is only used after the real end.
4. A useful compressed alphabet is a cycle word starting with letter c, plus singleton letters different from c. The fast path checks exact membership/alignment. A text is then blocks of cycle repetitions followed by an exception symbol d (or terminal). Among two blocks, a d<c/terminal divergence comes before a d>c divergence, regardless of lengths. Within d<c shorter repetitions sort first; within d>c longer repetitions sort first. Ties in repetition count within one side defer to d and then the remaining blocks. This justifies the packed keys and covers zero repetitions and termination.
5. The general periodic path proposes candidate cycle words from observed prefix periods, then constructs a finite prefix-code tree. Every missing child is a leaf, so it parses arbitrary text one byte at a time; primitive-period guesses affect only speed. DFS visits an internal prefix before its descendants. When the input ends in the middle of a codeword, emitting that internal prefix's rank as a final symbol preserves order: it is less than every extension of the prefix. All other symbols are complete leaves, sorted exactly as their literal spellings. Dictionary boundaries do not reset parser state. A memoized suffix or (word, entry-state) transition gives the same output as the bytewise walk: compute the first leaf, then concatenate the remaining suffix parsed from the root. Cache entries check the entire transition key, never just a hash bucket.

   Combine runs of equal emitted symbols, including across word boundaries. For a run of symbol x with count k followed by distinct y (terminal y=0), emit the ordered tuple (x, LOW if y<x else HIGH, k if LOW else -k). The first unequal expanded symbol either differs on x, or is found at the end of the shorter run, whose side determines the order. Counts equal on the same side defer to later runs. Hence these run keys preserve exactly the expanded lexicographic order. If a row would produce many runs, sort it separately and merge; if the transformation fails its memory/work gates, use the general method instead.
6. In the general method, partition a cluster with a shared known prefix by its next eight actual bytes (zero-padded), or select a pivot suffix P and find, for every row, its literal LCP length h against P and whether the row falls below, equals, or exceeds P. Below rows are ordered by increasing h, above by decreasing h; equals lie between. Within one tied side and h, every row shares exactly that prefix of P, so advance by h and use an eight-byte partition. Word-boundary traversal clips every comparison to the two remaining word pieces. The LCP cache checks the full ordered pair of byte positions, each uniquely determining the word ends and comparison limit. Small groups use the exact bytewise comparator. No collision assumption is made. Continue the large child iteratively; other pivot children have at most half the parent size.

Lengths and ordering keys use unsigned 64-bit arithmetic. Every row length is at most 300000², and all length keys are below 2 times that plus 2; code ranks are bounded by 26 times the number of trie nodes (<10000). The compact suffix representation builds at most S cached nonempty dictionary-suffix entries plus at most K entry-state transitions. The optional materialized buffer is gated at 8.5 MB, and the optional run-key buffer at 800000 keys. The general pivot route does **not** imply a worst-case 22-ms guarantee: the number of scanned pivot bytes and group refinements is data dependent.

Root replay: all 38 independent full reference outputs matched in both file and stdin-pipe modes under the exact judge-style static GNU++23 build.
