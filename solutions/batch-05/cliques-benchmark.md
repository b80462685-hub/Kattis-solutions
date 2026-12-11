# cliques: local and Kattis statistics

[Problem](https://open.kattis.com/problems/cliques) · [Public statistics](https://open.kattis.com/problems/cliques/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](cliques.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T13:52:49+00:00; verdict/rank observation finished 2026-12-11T13:53:11+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `968ab3a8018f02ab97a8fc5a42cf3e9452c378123147dd748e9d0f3ff2989ae8`.
- Test cases reported: 16/16.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.20 s, #2 0.28 s.
- After: #1 0.01 s, #2 0.20 s.
- Speedup vs post-submission #2: 20×.

## Local validation notes, recorded before judging

# Cliques — frozen offline candidate

**Source:** `cliques_frozen.cpp`, SHA-256 `968ab3a8018f02ab97a8fc5a42cf3e9452c378123147dd748e9d0f3ff2989ae8`. Fresh public `statistics-live.html` confirms a nonempty *overall* runtime table: incumbent 0.20 s, second 0.28 s. Ordinary batch. No Kattis submission, credentials, or GitHub push.

**Gate:** 100 complete 50,000-query workloads, all expected output witnesses validated independently. Worst median whole-process wall: file **6.756 ms** native / **8.518 ms** forced portable; actual subprocess pipe **8.642 / 9.659 ms**. Conservative empirical incumbent comparison **20.71×**. This is not a judge runtime/rank, a mathematical speed bound in milliseconds, or a guaranteed positive displayed judge time. Many lighter files take only a few milliseconds locally.

**Build:** GCC 14.2, AMD EPYC 9V45; `g++ -g -O2 -std=gnu++23 -static -s -x c++ -DONLINE_JUDGE cliques_frozen.cpp -o build/native`. Force portable with `-DPLAIN_NAMES -DSTREAM_ONLY` (portable result uses no mapping or native word decoding). Optional diagnostic `-DONLY_TRIE` disables the adaptive dictionary caches entirely, separately testing exact trie semantics; it is not the production portable build, and the 20.71× gate is specifically for actual native/portable modes.

**Proof and validation:** `PROOF.md`. Official sample plus 600 randomly generated small graphs were checked against literal individual-student graph BFS (length, endpoints, every handoff, uniqueness). Further 189 inputs exercise all 64 simple four-clique intersection graphs, 90 random medium cases, and 35 normal-file/pipe page-boundary or >8 MiB whitespace cases, including no trailing line break. On large fixtures, `verify.py` independently constructs a graph whose vertices are distinct student membership profiles and whose edges represent intersecting masks, then breadth-first searches it per source profile; this is not the production clique-intersection BFS. All 5,000,000 answers validated by exact minimum length, endpoints and each named handoff; disconnected answers checked as well. Replays compared entire stdout, not just exit status.

**Families:** `generate.py` (0..47), `more.py` (48..75), `stages.py` (76..87), `limits.py` (88..99). Includes 500,000 memberships, maximum 3.45 MB path output, near-universal cliques with incomplete membership, repeated/every mask, chain/disconnected graphs, absent endpoints, original short/long mixed-case spellings, concentrated prefixes, deliberate collisions in both probe banks and late collisions. `build/stages.cpp` generated a collision stress set using actual cache placements; that generator is not used to compute reference answers. Its staged order triggered five rebuilds at 6,429, 14,139, 23,092, 33,321 and 44,915 unique names in the probe exercise; a non-universal first list preserves most of the hostile sequence in the full solver. Numeric limits were independently checked for each fixture. Some reach the absolute maximum input size, others maximize different aspects of the problem.

**Timing logs:** `frozenfile.txt`, `frozenpipe.txt` cover 0..87 (CPU 0), `limitfile.txt`, `limitpipe.txt` cover 88..99 (CPU 1). Nine runs per input/mode; child CPU and end-to-end wall in milliseconds, warm file cache, new executable per run. Real pipe uses Python standard-input writes; separate comparison checks full output. `check*.txt`, `deep.log` and `valid*.txt` archive correctness. `ubcheck.txt`, `ubdeep.txt`, `ubbench.txt`, `trieaudit.txt` and `trieauditpipe.txt` are supplemental sanitizer/cache-disabled diagnostics.

Completed supplemental diagnostics: UBSan passed the official sample, 600 random literal, 189 deep/boundary checks and all 28 checked large fixtures. Forced cache-disabled trie separately matched entire reference stdout on all 100 file and 100 pipe inputs, with 3-run maxima 21.742 ms file / 26.912 ms pipe (case 52). This diagnostic is not the selected portable implementation.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root replay matched all 100 saved full outputs (five million queries) that were validated separately by exact minimum path length and per-witness handoff checks. Conservative local wall gate 9.7 ms against the vetted incumbent of 0.20 s; worker timing also covered actual input pipes and the forced portable build.
