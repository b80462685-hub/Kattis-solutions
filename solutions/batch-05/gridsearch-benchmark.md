# gridsearch: local and Kattis statistics

[Problem](https://open.kattis.com/problems/gridsearch) · [Public statistics](https://open.kattis.com/problems/gridsearch/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](gridsearch.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T14:33:25+00:00; verdict/rank observation finished 2026-12-11T14:33:46+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `84bf1e023faf7735577dba0391ba97526ed3078d92754480c58d0b475cb10d37`.
- Test cases reported: 11/11.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.21 s, #2 0.23 s.
- After: #1 0.01 s, #2 0.21 s.
- Speedup vs post-submission #2: 21×.

## Local validation notes, recorded before judging

# Grid Search: offline speed screen, 2026-12-11 UTC

Public, unauthenticated [problem](https://open.kattis.com/problems/gridsearch) and [overall statistics](https://open.kattis.com/problems/gridsearch/statistics) were saved as official HTML. This is an ordinary batch task, 2 s / 1,024 MB. The all-languages fastest-solutions table showed **0.21 s** and **0.23 s** in its first two rows. All ratios below use 210 ms, not 230 ms. No submission, rank, verdict or judge measurement. No private tests or competitor source accessed.

**Release:** `gridsearch.cpp`, SHA-256 `d0176f9392956b92f7a8169256802570841480d75112137dbebed57664de8088`. GNU++23, original exact code compiled with GCC 14.2.0, `-g -O2 -std=gnu++23 -static -s` on AMD EPYC 9V45. No AVX, BMI or dynamic CPU feature assumption; baseline SSE2 on x86-64, plus a separately forced endian-aware scalar word implementation. The fingerprint in the 1D skip table is only a conservative filter and never proves a match.

## Timings

Every fixture has a 2,000 × 2,000 haystack. Each invocation must therefore emit **4,002,000 bytes**. The largest fixture additionally contains a 2,000 × 2,000 pattern (8,004,020 input bytes). Below are maxima of per-family process medians, not fastest trials or an average across cases. CPU and wall maxima can be from different families.

| Build and actual I/O | Runs per case | Worst CPU median | Worst wall median | 210 ms / wall |
|---|---:|---:|---:|---:|
| Release, file → file | 11 | 6.870 ms (district00) | 6.948 ms (district00) | 30.22× |
| Release, pipe → pipe | 11 | 6.172 ms (district00) | 6.612 ms (district00) | 31.76× |
| Forced scalar, file → file | 11 | 8.723 ms (district00) | 8.911 ms (district00) | 23.57× |
| Forced scalar, pipe → pipe | 11 | 8.238 ms (district00) | 8.688 ms (district00) | 24.17× |
| Release, file → null | 7 | 5.962 ms (district00) | 6.056 ms (district00) | 34.68× |
| Release, pipe → null | 7 | 5.830 ms (district00) | 6.213 ms (district00) | 33.80× |
| Forced dictionary only, file → file (diagnostic) | 3 | 586.592 ms (random00) | 586.739 ms (random00) | 0.36× |

Timing method: one warm-up, then the indicated number of runs **per fixture**, shuffled with a saved seed on CPU 8. In the first four rows `realio.cpp` uses fork/exec. For **file → file** the child reads an ordinary input file and writes to a freshly truncated, buffered output file (no fsync); for **pipe → pipe** a same-core nonblocking feeder/drainer writes the full preloaded input and reads every output byte. The timer includes child startup through termination and receipt of the complete pipe stream. The benchmark checks the output byte count on every run. Exact output contents are checked separately. For comparison with earlier research, two POSIX-spawn controls discard stdout to `/dev/null`; stdin is respectively a regular file or a same-core pipe. The forced-Baker diagnostic disables the adaptive matcher entirely and **is not the portable-path timing**. All raw CPU/wall observations and compiler flags are provided.

## Exact algorithm

1. A bit represents one possible top-left origin. Intersect character constraints at selected pattern offsets, then inspect the remaining origins exactly. Sampled frequencies, observed mismatch offsets and candidate samples only decide which necessary conditions to try and in which order. A work budget may stop a direct check early. That path keeps untested origins and later resumes exact screening or invokes the dictionary fallback; it never accepts an untested origin.
2. **Equal-window links.** For a displacement (d), any two equal haystack windows have the same valid/invalid status, for any key. If the entire haystack agrees under the shift on the overlap, link compatible candidate origins directly. If there are few unequal cells, their translated rectangles identify exactly the origins for which window equality fails. A row sweep with bit-sliced counters computes their union. An additional safe rejection is possible when the key itself agrees with its translation: a changed cell and its predecessor cannot both lie in a match. Keep a representative of every oriented chain; once representatives are checked, restore the linked answers in reverse reduction order and forward along each chain. These are byte equality certificates, not hash matches.
3. **Translation certificates for the pattern.** For a nonnegative vertical shift and possibly signed horizontal shift, test the key against itself on its full rectangular overlap. If equal, a candidate only needs the corresponding haystack-equality rectangle plus the entering top and side strips. Every remaining cell follows by induction along the translation. A uniform rectangle similarly reduces to a fixed-character condition. Equality throughout a rectangle is a horizontal fixed-window AND followed by a vertical fixed-window AND (blocked prefix/suffix masks). Small/unstructured residues can be checked directly or by exact 1D KMP. If factorization is unhelpful, abandon it without accepting any unchecked placements.
4. **Long one-dimensional keys.** A rightmost 16-byte fingerprint table gives lower bounds on safe shifts: collisions can shorten a shift, never lengthen it. If the trailing fingerprint agrees, verify all unproven bytes with `memcmp`. Consecutive exact hits share the prefix guaranteed by the key's true minimum period. A per-line work cap switches to KMP from the next unchecked origin. Vertical keys use a cache-blocked 8-by-8 transpose; the fallback transpose uses only integer masks and shifts.
5. **Exact catch-all.** A sparse Aho–Corasick trie finds key rows in every haystack row. All dictionary words have equal length, so the current terminal alone identifies a match, including repeated key rows with one ID. Vertical KMP on those IDs recognizes the complete pattern. Construction/search costs (O(σ(hw+HW))) for the bounded alphabet: charge failure-link traversals to drops in matched depth along each input key row or haystack row. No decision to use this fallback can alter the answer.
6. Cover the union of all matching rectangles by dilating the origin masks vertically, then horizontally. Within any 64-start word, successful origins of a key at least 64 columns wide cover one contiguous interval. Narrower widths use bitwise doubling and carries between words. Original haystack bytes are preserved precisely on that union; all other cells print as dots.

## Independent checks

- Four official sample input/output pairs, **3,072 enumerated binary instances** and **1,050 randomized literal cases**. The Python oracle literally tries every origin, compares the subrectangle and paints successful rectangles; the suite includes asymmetric and tied dimensions, repeated/near matches, overlapping coverage, CRLF/no last newline and widths around 63, 64, 65, 127 and 128.
- **500 further varied-size cases** with planted keys, skew-periodic data, flips, repeated rows, singleton dimensions, alternate separators and near-word boundaries. The release, forced scalar, exact fallback and UBSan build all agreed with the independent exact reference.
- **113 full haystacks**: high-entropy and binary grids; isolated and dense matches; maximum-size keys; one-row/column keys; solid fields; sparse single-character needles/defects; skew-periodic tapes of both signs, many slopes, and coprime periods; finite independent regions with distinct translations; full shifted keys and broken copies; independent coordinate labels; sparse or numerous flipped cells in the haystack/key; coarse blocks, planted copies and combined non-aligned periodic defect lattices.
- Every full case was recomputed byte for byte with `ref.cpp`. It has no search heuristics, AC trie, transpose or source-status reuse: by induction it interns **exact ordered pairs of half-string IDs** for the necessary aligned pattern blocks and all text windows. Two equal-length overlapping power-of-two pieces identify a full row substring. It then finds vertical row-ID matches and uses an ordinary integer two-dimensional difference array to paint the answer. Hash-table key equality is exact. Release, forced scalar, forced AC/KMP and UBSan all matched its full output on every case.
- A separate 113-case metamorphic pass transposes or reflects both inputs, applies a case-changing injective letter renaming, changes line endings, and verifies that the entire output transforms identically. One maximum-size input has an extra 1.2 MB of leading whitespace to exercise the oversized pipe parser; this is a parser stress test, not part of the stated timing workloads.
- `fixtures.sha256` authenticates the 113 inputs and 113 stored gzip-compressed expected outputs. `expected.sha-table` gives the SHA-256 and length of each uncompressed answer. Independent byte comparisons do not rely solely on hashes.

**Limitations.** The listed times describe these explicit workloads and the tested CPU, not every valid input. The dictionary fallback can be materially slower than fast-path cases, and Linux pipe, filesystem, processor and runner differences can dominate a short leaderboard time. If Kattis displays 0.00 s, this cannot certify a numerical judge speed ratio. No Kattis result is claimed.

**Replay:** extract the archive to a clean directory, then run `./reproduce.sh` (set `CORE` to an available CPU if 8 is unavailable). The compact fixture generators are included in case an input needs rebuilding; the complete frozen inputs and answers are already present.

## Independent root replay

Only trailing spaces on two lines were removed before freezing the judging SHA `84bf1e023faf7735577dba0391ba97526ed3078d92754480c58d0b475cb10d37`. The original bytes remain archived. Exact static GNU++23 judge build matched all 113 independent full-output digests. Native and scalar file and pipe timings are documented above; conservative gate 9.0 ms against the vetted incumbent of 0.21 s.
