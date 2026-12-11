# hotpotatohard: local and Kattis statistics

[Problem](https://open.kattis.com/problems/hotpotatohard) · [Public statistics](https://open.kattis.com/problems/hotpotatohard/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](hotpotatohard.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T17:23:33+00:00; verdict/rank observation finished 2026-12-11T17:24:02+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `f2afeae099d3672e575ec7634b72b20a495c7ceef276d025cbaca977f1509dca`.
- Test cases reported: 41/41.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.19 s, #2 0.19 s.
- After: #1 0.01 s, #2 0.19 s.
- Speedup vs post-submission #2: 19×.

## Local validation notes, recorded before judging

# Hot Potato (hard) — transport-sensitive local reserve

[Official statement](https://open.kattis.com/problems/hotpotatohard) and [all-language runtime statistics](https://open.kattis.com/problems/hotpotatohard/statistics). Ordinary single-name output. Public #1 and #2 **both 0.19 s**. No authentication, submissions or pushes. Frozen `hotpotatohard.cpp`, SHA-256 `f2afeae099d3672e575ec7634b72b20a495c7ceef276d025cbaca977f1509dca`. Exact GNU++23 judge flags in `build.sh`; GCC 14.2.0 on AMD EPYC 9V45.

## Algorithm

Eliminate nobody explicitly. If a toy allows l passes from the first of m remaining players, relative index l mod m is removed, and the next round starts at the following person. If r is the eventual winner's index among the newly renumbered m−1 survivors, the winner in the old numbering is **(r+l+1) mod m**. Undo eliminations in reverse order starting with r=0 and the toy of original elimination n−2. Repeating different toys is handled by indexing the original cycle in reverse. This is O(n+k+input bytes) rather than maintaining an order-statistic tree of the surviving players.

Seekable input is memory-mapped. For comparable n and k, parse the k numeric tokens backward from the end without tokenizing a million names. If k is much larger than n, skip names by rank and read only the usable first n−1 toys. After finding r, locate its name by counting token boundaries from whichever end of the names section is closer. Names may be numeric, contain mixed case, and have different lengths. On a pipe, read into a contiguous buffer before applying the same algorithm. Linux requests larger pipe capacity and huge-page advice opportunistically; correctness is independent of those hints. No disk-backed temporary input file is required.

The modulo reduction is batched independently of r. A runtime-checked AVX2 path uses correctly rounded binary32 division for the integer quotient; both operands are exact integers not exceeding 10⁶, and for a nonintegral quotient the distance to the nearest integer is at least 1/m, whereas the rounding error is strictly smaller than 1/m. Integer quotients are exactly representable. Scalar integer division and a portable eight-byte token-boundary path are available without AVX.

## Verification

- Official sample; **3,000** direct small list-deletion simulations, alternating file and pipe input, mixed numeric/alphanumeric names, CRLF/tabs/spaces, optional final delimiter, and bounds around 32/64-byte and 256-step chunk sizes.
- **35 scale fixtures**, including n=k=1,000,000 with 32-character names and six-digit steps, varying n/k ratios, very short repeated toy cycles, high-entropy names, ranks around the middle, final and first survivor, CRLF, and absent final newlines. A separate forward Fenwick order-statistic simulator deletes each actual eliminated player. All outputs match; **25** additionally have planted final-name checks.
- Forced non-AVX build on all 35 large fixtures and 500 further direct simulations. ASan+UBSan on 200 direct simulations and all 35 large fixtures. **16,000,000** forward/backward numeric-parser checks, **5,999,808** exact remainder checks near integer boundaries, and **92,160** forward/backward rank checks over alignment and token-length combinations.

## Worst per-family medians

Fresh process and output verified on every run. CPU time is child user+system; pipe wall time includes the bulk producer's elapsed transfer. All margins use 190 ms.

| Transport / dispatch / affinity / family repeats | CPU ms | Wall ms | CPU ratio | Wall ratio |
|---|---:|---:|---:|---:|
| Regular file, default, CPU 0, 11 | **6.838** | **6.9880** | **27.79×** | **27.19×** |
| Regular file, default, CPU 1, 13 | 7.282 | 7.4836 | 26.09× | 25.39× |
| Regular file, forced generic, CPU 1, 9 | 10.548 | 10.8422 | 18.01× | 17.52× |
| Bulk `cat` pipe, CPU 2, 7 | **16.441** | **18.9156** | **11.56×** | **10.04×** |

**Reserve**, not a robust 20× across input transports. Actual judge input transport and runtime have not been verified. The regular-file margin is not a judge-speed claim.

Replay: `./build.sh; python gen.py; python more.py; g++ -O3 -std=gnu++23 oracle.cpp -o oracle; for f in cases/*.in; do ./oracle < "$f" > "${f%.in}.out"; done; SEED=1737337 TESTS=3000 python verify.py; g++ -O2 -std=gnu++23 units.cpp -o units; ./units; CORE=0 REPS=11 python bench.py; CORE=2 REPS=7 python catbench.py`. Exact hashes and raw times in `screen.json` and the four timing JSONs.

Root validated all 95 archived digests and 35 independent exact outcomes via both regular file and stdin pipe with the judge-style build. The full-pipe adverse median is retained in the gate.
