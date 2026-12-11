# shakespearewho: local and Kattis statistics

[Problem](https://open.kattis.com/problems/shakespearewho) · [Public statistics](https://open.kattis.com/problems/shakespearewho/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](shakespearewho.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T09:13:41+00:00; verdict/rank observation finished 2026-12-11T09:14:16+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `577b12a959aa68f249b3df4e15374d089fb68073b06f0a0de165e6c4ea0d9372`.
- Test cases reported: 43/43.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.30 s, #2 0.32 s.
- After: #1 0.02 s, #2 0.30 s.
- Speedup vs post-submission #2: 15×.

## Local validation notes, recorded before judging

# Shakespeare, Who? — exact offline solution, 20× local gate cleared

[Official statement](https://open.kattis.com/problems/shakespearewho) and [fresh statistics](https://open.kattis.com/problems/shakespearewho/statistics) were fetched with CLI by the study coordinator. This is ordinary noninteractive binary-verdict batch, and public rank 1 is **0.30 s**, so the local 20× bound is **15 ms**. Nothing was submitted, authenticated, browsed, or taken from competitor code.

## Exact algorithm

Model each beautiful word as a vertex. There is a directed edge from a word to a distinct word iff a nonempty suffix of the former equals a prefix of the latter, with weight equal to their longest such overlap. All edge weights are positive: a directed cycle allows arbitrary repetition, and otherwise a topological longest-path computation finds the exact maximum. There is an early rigorous cycle shortcut at overlap length one: a simple cycle on first-to-last letters of length at least two corresponds to a cycle on distinct words, and two different self-loop words at one letter give a valid two-word cycle. No conclusion that the complete graph is acyclic is drawn from this shortcut.

Sort the words lexicographically. At a fixed length k, all words with an identical k-prefix occupy a consecutive interval; adjacent LCPs identify the join events for a monotone disjoint-set sweep from largest k to smallest. Tabulate eligible prefix groups by rolling prime-field hashes, and query the eligible suffixes against these groups. A hash hit is **always verified by direct comparison of the actual k bytes** against the group representative before emitting its interval of targets, and different exact groups with equal hashes are kept separate. An edge recorded at the first successful k already has its maximal weight; a per-source unassigned bitset ensures no edge is emitted twice and ignores the same word. Three-character and longer signature filters and the per-level request filters only reject impossible matches; equal substrings necessarily hit identical filters. Very small leading signature buckets can be joined directly. Counting still-unassigned targets per leading bucket avoids repeatedly reconsidering a bucket after its last candidate is settled. Hash seeds only change performance, never answers.

The rolling arithmetic is modulo (2^{31}-1), rather than a power of two. This avoids algebraic power-of-two collision families as a performance consideration; exact comparison is still essential. The stress generator includes a Prouhet family using shifted copies of the signs in “product of (1−x^(2^i)), i=0..9” on a common baseline, for which the corresponding ordinary 64-bit polynomial hashes collide identically at every odd base: for i≥1 the factor is divisible by 2^(i+2), and the i=0 factor provides the remaining power of 2. A diagnostic build additionally forces base 1 and passes the literal checks despite severe collisions.

## Offline evidence

Source SHA-256 `577b12a959aa68f249b3df4e15374d089fb68073b06f0a0de165e6c4ea0d9372`. Run `bash verify.sh` (GNU++23 `-O2 -static`, GCC 14.2.0; set `CPU=...` if CPU 5 is not available). Both official samples and **2,620 literal oracle cases** passed default, forced-portable, forced-collision, and independent executable paths. The separate pairwise KMP plus DFS longest-path/cycle oracle agrees byte-for-byte on the 25 full-500-word stress cases (and samples), including the one-million-character workloads, repetitive layered DAGs with optimum 8100, a 500-word prefix chain with optimum 873250, cycles with no one-character cycle, late matches, saturated short/long signature families, and the constructed collision family.

AMD EPYC 9V45, CPU affinity 5, seven direct input-file process runs per case inclusive of parse/startup/output. **Worst native wall median 12.122 ms / 11.993 ms CPU**. **Worst forced-portable wall median 12.878 ms / 12.718 ms CPU**. Both came from the saturated periodic DAG, and represent **24.75×** and **23.30×** local margins respectively against the displayed .30 s incumbent. The result uses no AVX requirements and passes the same gate with the architectural bitmask fast path disabled. No official speed ranking or ratio is asserted. `results.txt` columns are case, native wall median ms, native CPU median ms, portable wall median ms, portable CPU median ms, exact output.

## Independent pre-submission replay (2026-12-11 UTC)

Exact judge-style GNU++23 static builds passed both samples, 2,620 literal oracle checks also in forced-collision mode, and all 25 maximum-word-scale byte comparisons against the separate KMP/graph reference. The pinned repeat's worst forced-portable wall median was 17.121 ms on the periodic late short-overlap family. The gate rounds up to 17.2 ms against the 0.30 s public incumbent, using the more conservative replay rather than the earlier 12.878 ms portable measurement. Local measurements do not establish judge speed.
