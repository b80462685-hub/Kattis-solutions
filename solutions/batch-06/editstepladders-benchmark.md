# editstepladders: local and Kattis statistics

[Problem](https://open.kattis.com/problems/editstepladders) · [Public statistics](https://open.kattis.com/problems/editstepladders/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](editstepladders.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T18:13:36+00:00; verdict/rank observation finished 2026-12-11T18:13:56+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `bd1ecbea2ec91738ac4b0c5842baf978155a8e911ff8b9783ede1d8090579c4c`.
- Test cases reported: 20/20.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.21 s, #2 0.22 s.
- After: #1 0.02 s, #2 0.21 s.
- Speedup vs post-submission #2: 10.5×.

## Local validation notes, recorded before judging

# Edit Step Ladders — local reserve

[Statement](https://open.kattis.com/problems/editstepladders), [all-language runtime statistics](https://open.kattis.com/problems/editstepladders/statistics). Ordinary, one integer answer. Public #1 **0.21 s**, #2 **0.22 s**. All ratios use the faster 0.21 s. No authentication, submissions or GitHub push.

Frozen source `editstepladders.cpp`, SHA-256 `bd1ecbea2ec91738ac4b0c5842baf978155a8e911ff8b9783ede1d8090579c4c`; exact static GNU++23 judge flags in `build.sh`; GCC 14.2.0 on AMD EPYC 9V45. No architecture-specific options. Local reserve: the final stress suite clears 8×, not the preferred robust 20×.

## Algorithm

A cut signature has a base length h, a cut i, a prefix of length i, and a suffix of length h−i. A word of length h contributes a signature at each split; a word of length h+1 contributes one at each possible deleted position. Any two distinct words sharing a signature differ by one legal edit, and every one-edit pair shares a signature. Process words in the supplied increasing lexicographic order. Prior words sharing one signature form a clique: the most recent one's ladder is strictly longer than every earlier one, so only that most recent predecessor is needed.

Within the words of lengths h and h+1, an eligible prefix or suffix has to be shared with a neighbor in forward or reverse lexicographic order. Longest-common-prefix bounds restrict the cuts that need considering. Reverse order supplies exact suffix group identifiers; in forward order the words having a given prefix are contiguous, so comparing the most recent suffix match's actual prefix is sufficient. There are at most 33 cuts per word across both possible base lengths. Strings are packed into fixed widths indexed by alphabet size; radix or bucket sorting avoids dictionary-size comparison sorting in the common cases. Comparisons are exact.

Two-letter dictionaries use a direct bit encoding for elementary changes. Compact single-length dictionaries use per-position mixed radix; only substitutions can occur, and only lower-ranked letters give earlier words. Disjoint small alphabets can only interact via one-letter words. A dense low-alphabet subset can be solved separately from the other words while keeping cross-subset edges: an outside word can be one edit from an inside word only if it has exactly one outside letter, which must be deleted or replaced. Dictionary hashes retain and compare the complete literal name. All cross-edges go from earlier to later in the same global DP.

## Checks

- Official sample plus **3,600 literal small dictionaries**: compare every pair, test a one-character substitution or every possible literal deletion, and independently solve the explicit increasing-word DAG.
- **124 maximum dictionaries / 6.2 million words**, each of exactly 50,000 unique sorted words. Independent oracle encodes original words into 80 bits and explicitly generates every candidate predecessor by changing, inserting or removing a character, looking it up with full key equality. It uses no cut signatures, alphabet partition or direct-product solver.
- Dense products with variable letters at the ends, middle and alternating positions; isolated/random strings; complete and partial binary cubes; irregular lengths; almost-fixed alphabets with rare exceptions; many edits across a small-alphabet boundary; two to four disjoint alphabets; one, two or three rare letters; long common prefixes/tails; near-colliding deletions; full-length words.
- Forced general full-alphabet signature-only solver matched all 124 maximum dictionaries and 850 further small literal dictionaries. ASan+UBSan passed 210 literal dictionaries and all 124 maximum ones. Another **80** independent closed-form product or parser checks cover the strict letter/length limits and words straddling a 1 MiB input-buffer boundary.

## Timings

Fresh process, regular-file stdin, verified output per run, child user+system CPU. Worst family medians over all 124 maximum inputs:

| Affinity / repetitions per family | CPU ms | Wall ms | CPU ratio | Wall ratio |
|---|---:|---:|---:|---:|
| CPU 0 / 11 | 13.618 | 13.9414 | 15.42× | 15.06× |
| CPU 1 / 13 | 14.124 | 14.5341 | 14.87× | 14.45× |

The two final passes overlapped. These are local results, not a judge runtime/rank or a bound for untested inputs. Earlier narrower or less contended runs approached 20×, but the conservative frozen result is **14.45× wall / 14.87× CPU**, not 20×.

Replay: `./build.sh; python gen.py; python more.py; python crossgen.py; python rare.py; g++ -O3 -std=gnu++23 oracle.cpp -o oracle; for f in cases/*.in; do ./oracle < "$f" > "${f%.in}.out"; done; SEED=39077935 TESTS=3600 python verify.py; python bound.py; python fallback.py; CORE=0 REPS=11 python bench.py`. Raw timing files `frozen0.json`, `frozen1.json`; source, fixture hashes and benchmark fields in `screen.json`.

Root verified 248 archived digests and all 124 oracle outputs using judge flags, each in regular file and five stdin-pipe repeats. Worst root pipe median 13.549 ms; slower 14.5341 ms archived wall retained.
