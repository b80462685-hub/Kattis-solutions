# hextechordnance: local and Kattis statistics

[Problem](https://open.kattis.com/problems/hextechordnance) · [Public statistics](https://open.kattis.com/problems/hextechordnance/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](hextechordnance.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T15:03:21+00:00; verdict/rank observation finished 2026-12-11T15:04:08+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `331182e082727122568132406218efefd4453e876e0638f148dfad1944a64dee`.
- Test cases reported: 60/60.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.24 s, #2 0.29 s.
- After: #1 0.03 s, #2 0.24 s.
- Speedup vs post-submission #2: 8×.

## Local validation notes, recorded before judging

# Hextech Ordnance: exact linear-time local candidate

[Official statement](https://open.kattis.com/problems/hextechordnance); [public statistics](https://open.kattis.com/problems/hextechordnance/statistics). This is an ordinary one-instance bounded-subarray-range decision problem, N≤1,000,000. The saved public incumbent is **0.24 s**. [Frozen original solution](hextechordnance.cpp), SHA-256 `331182e082727122568132406218efefd4453e876e0638f148dfad1944a64dee`. Matching proof and certificate guarantees (local proof notes).

**Result:** regular-file worst median wall was **9.7627 ms, 24.58× local margin**. Solver CPU also cleared 20× for both tested real-pipe configurations. Actual pipe end-to-end wall was **13.0204 ms, 18.43×**, missing the all-transport 12 ms cutoff by **1.0204 ms**. Hold under the stricter all-transport wall policy. These are local comparisons, not a judge verdict or speedup. No authentication, submission or GitHub push.

The algorithm assigns each interval to the first free threshold it can meet. Extending an interval only increases its range, so the first failed assignment ends that chain. There can be at most N assignments and N failed probes. A hierarchy of four small bitmaps finds free thresholds, with no sorting in the candidate. A few actual segment/pair/triple certificates can only remove thresholds already proved satisfied.

## Validation

- Both official samples pass on regular input and an actual pipe.
- Independent literal enumeration of every interval and every threshold: **87,380 exhaustive arrays** over four symbols, lengths 1…8, and **32,000** other seeded arrays. Every one of the **119,380** truth values checked against both the full candidate and the bare matcher with all shortcuts bypassed.
- **1,300 fresh additional files × two routes = 2,600 checks** versus a separate heap oracle; 325 with padded signed tokens. Odd/even sizes, parser thresholds, maximum 10-digit readings, tabs, CRLF and missing final newline included.
- **157 full-size fixtures**, **999,360–1,000,000 elements**, from 2,000,008 to 11,833,326 bytes. Every complete result independently agrees with a separate priority-queue algorithm that globally merges endpoint chains in ascending range order and compares the kth record with k: **87 stable, 70 unstable**. Includes arbitrary permutations of just-sufficient interval counts, isolated deficits after a valid early prefix, selectively introducing a third value at the start, end or interior of many blocks, extrema and long smooth sequences. Per-case values, input lengths and hashes in `replay/full-answers.tsv`.
- A third oracle uses monotone min/max deques and counts qualifying intervals directly. Independently measured **F(25)=24, F(4,096)=4,095, F(262,144)=262,143, F(786,433)=786,432** on four 999,999-element negative families. The unperturbed family has F(999,999)=999,999. See `replay/fringe_thresholds.log`.
- **634 successful ASan+UBSan processes**, including all 157 large fixtures through both regular and nonseekable inputs and another 160 boundary cases by both routes, with individual numerical tokens exceeding 64 KiB by permitted leading-zero padding. LeakSanitizer ptrace checks were disabled, not address or undefined-behavior checks.

## Final end-to-end benchmark

GCC 14.2.0, GNU++23 -O2 -Wall -Wextra -Werror -static, AMD EPYC 9V45. No optional ISA or CPU-specific compile flags. Regular files are memory-mapped if possible; a scalar chunked decoder handles pipes and preserves input order. Both use the same exact matching. The optional Linux pipe-capacity request is not required for correctness; an additional build disables it. Every recorded process produced and verified the complete answer.

| Configuration | Workloads × shuffled trials | Worst family median CPU | Worst family median wall | Wall margin vs 0.24 s |
|---|---:|---:|---:|---:|
| Regular file | 157 × 11 | **9.640 ms** | **9.7627 ms** | **24.58×** |
| Actual pipe | 27 × 9 | 11.901 ms | 13.0204 ms | 18.43× |
| Actual pipe, OS-default capacity forced | 27 × 9 | 10.875 ms | 12.9293 ms | 18.56× |

Solver pinned to CPU 4; real pipe producer ran on CPU 6. Pipe CPU is solver-only from wait4; wall includes the transport/producer delay. The worst CPU and wall need not be the same family. All raw observations and individual family medians live in `replay/final_{raw,timing,pipe_raw,pipe_medians}.tsv` and `replay/plainpipe_pipe_{raw,medians}.tsv`. The table records the frozen source, not a best repetition or an extrapolation from the public timing. Pipe measurements were more variable across preliminary runs; the 20× wall claim is deliberately limited to regular files.

## Reproduce

From `replay/` with prepared input/answer files:

```sh
export TMPDIR="$PWD/tmp"
mkdir -p tmp fixtures
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static ../hex.cpp -o final
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static -DDEFAULT_PIPE ../hex.cpp -o plainpipe
g++ -std=gnu++23 -O2 -static oracle.cpp -o oracle
for stage in generate adversary heterogeneous; do
  g++ -std=gnu++23 -O2 "$stage.cpp" -o "$stage.bin"
  ./"$stage.bin" fixtures
done
for f in fixtures/*.in; do ./oracle < "$f" > "${f%.in}.ans"; done
g++ -std=gnu++23 -O2 -Wall -Wextra -Werror -static brute.cpp -o final_literal
./final_literal
python small.py final
g++ -std=gnu++23 -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer ../hex.cpp -o final_san
python sanitary.py final_san
taskset -c 4 python bench.py final 11
REPS=9 FEEDCPU=6 taskset -c 4 python pipecheck.py final plainpipe
```

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. Root verified all 157 independent maximum-size input hashes and exact answers. The transport-sensitive offline hold was reconsidered for the single official attempt: conservative local wall 13.1 ms against the vetted incumbent of 0.24 s, with a proved linear matching algorithm and both failure and success families exercised. This margin is not an all-transport 20× result.
