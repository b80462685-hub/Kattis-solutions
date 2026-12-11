# mappingtheundercity: local and Kattis statistics

[Problem](https://open.kattis.com/problems/mappingtheundercity) · [Public statistics](https://open.kattis.com/problems/mappingtheundercity/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](mappingtheundercity.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T16:33:37+00:00; verdict/rank observation finished 2026-12-11T16:34:08+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `139d8d5e13e2d269e176c0a3568bb7d3a7a609a16181a54727f9811d55b93606`.
- Test cases reported: 55/55.
- Judge runtime: 0.02 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.25 s, #2 0.26 s.
- After: #1 0.02 s, #2 0.25 s.
- Speedup vs post-submission #2: 12.5×.

## Local validation notes, recorded before judging

# Mapping the Undercity: qualified on regular x86 input, held under the stricter gate

[Official statement](https://open.kattis.com/problems/mappingtheundercity) and [public statistics](https://open.kattis.com/problems/mappingtheundercity/statistics). Ordinary single-case problem, N≤1,000,000. Public overall and C++ incumbent **0.25 s**, based on the saved public statistics snapshot. [Original solution](mappingtheundercity.cpp), SHA-256 `139d8d5e13e2d269e176c0a3568bb7d3a7a609a16181a54727f9811d55b93606`. Counting proof, input details, and complexity (local proof notes).

**Status:** native and baseline x86-64 regular-file runs exceed the 20× local screen. Pure scalar and real nonseekable-pipe wall timings miss. **Do not call this an unconditional robust 20× pass or a Kattis ≥6× win.** No authentication, judging or repository push.

## Independent validation

- All two official examples. Generated **every 18,248 labelled trees across n=2,…,7** using Prüfer sequences; ordinary BFS from the two fixed endpoints gave the literal table of input signature → number of trees. Tested **3,779** positive and mutated inputs against that table; no assumption about spine factorization in the oracle.
- **1,200 medium cases**, including odd/even sizes, parser thresholds, mutation and independently built trees, against a separate sorted-group implementation which processes every factor individually. All three builds passed both suites (`replay/verified_literal.log`).
- **93 full-size cases** (10⁶ or 999,983 nodes) independently answered by the sorted implementation. The largest input is 15,555,576 bytes. Shuffled and ordered long paths, root-heavy brooms, thin/deep branches, almost maximal spines, uniformly spread and concentrated towers, multiway repeated heights, many distinct irregular local groups, modular-exponent stress, late invalid or impossible assignments, and internal whitespace variants are included. Per-case first line, size, hash, and independent answer in `replay/full-answers.tsv`.
- **518 successful ASan+UBSan process tests**; each final native, baseline and scalar build also independently passed all 518. Include all maximal files plus 425 focused checks (both seekable and pipe input, padded digits, optional plus, tabs/CRLF, no final newline, sparse/dense, even/odd and small cases). LeakSanitizer ptrace checks disabled, address and undefined-behavior checks remained on. See `replay/verified_sanitary.log`.

## Timing

AMD EPYC 9V45, GCC 14.2.0, GNU++23 -O2 -Wall -Wextra -Werror -static, process pinned to CPU 4. Every run read a real complete input, wrote its real answer, and checked it. Full-file suite: 93 families × 11 shuffled fresh processes per build. Local margins below compare the **worst family median** to the public pre-judge incumbent, not to the judge time limit.

| Input and build | Worst median CPU | Worst median wall | Incumbent / worst wall |
|---|---:|---:|---:|
| Regular file, dispatched SSSE3 | **9.703 ms** | **9.8447 ms** | **25.39×** |
| Regular file, baseline x86-64 SSE2, no optional ISA | **10.271 ms** | **10.4409 ms** | **23.94×** |
| Regular file, forced pure scalar | 12.821 ms | 13.0304 ms | 19.19× |
| Nonseekable pipe, native | 11.637 ms | 17.8599 ms | 14.00× |
| Nonseekable pipe, baseline SSE2 | 12.059 ms | 18.2699 ms | 13.68× |
| Nonseekable pipe, pure scalar | 13.794 ms | 19.8765 ms | 12.58× |

Pipe suite: 12 representative full workloads × 7 shuffles; another CPU ran the ordinary pipe producer. Pipe CPU is solver-only from wait4; wall additionally includes pipe delivery. This is not a claim about whether Kattis uses one path or the other. The 20× target is **12.5 ms**. Pure-scalar regular wall is 0.5304 ms above that cutoff. All readings preserved in `replay/final_{native,portable,scalar}_{raw,timing,pipe_raw,pipe_medians}.tsv`.

Why 93 shapes: an earlier 24-case set understated the cost of irregular wide spines. Another attempted shallow-byte counter was faster on ordinary broad spines but measured 14.47 ms native / 16.39 ms scalar worst wall after adding concentrated-tower families. It is not in the frozen code; `replay/with_shallow.cpp` is the archived alternative. The final variant uses the single compact height table and a sign-bit column-start marker to avoid variable-length nested loops in its product computation.

## Reproduce

From `replay/` with the saved fixtures:

```sh
export TMPDIR="$PWD/tmp" OPENBLAS_NUM_THREADS=1
mkdir -p tmp fixtures
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static ../mapping.cpp -o final_native
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static -DPORTABLE ../mapping.cpp -o final_portable
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static -DSCALAR ../mapping.cpp -o final_scalar
g++ -std=gnu++23 -O2 -static oracle.cpp -o oracle
for stage in generate more fringe; do
  g++ -std=gnu++23 -O2 "$stage.cpp" -o "$stage.bin"
  ./"$stage.bin" fixtures
done
for f in fixtures/*.in; do ./oracle < "$f" > "${f%.in}.ans"; done
python literal.py final_native final_portable final_scalar
g++ -std=gnu++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer ../mapping.cpp -o final_sanitized
python sanitary.py final_sanitized final_native final_portable final_scalar
for exe in final_native final_portable final_scalar; do taskset -c 4 python bench.py "$exe" 11; done
taskset -c 4 python pipecheck.py final_native final_portable final_scalar
```

Root replay verified all 93 archived input digests and maximum-size independent answers in file and stdin-pipe modes. The observed 19.8765 ms scalar-pipe wall median remains in the gate.
