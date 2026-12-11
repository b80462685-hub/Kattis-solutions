# bossrush: local and Kattis statistics

[Problem](https://open.kattis.com/problems/bossrush) · [Public statistics](https://open.kattis.com/problems/bossrush/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](bossrush.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T13:02:58+00:00; verdict/rank observation finished 2026-12-11T13:03:21+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `a2857e0ff1e228f3b986df68cffd44a30c3c21955f15d1a34e9abcfef9a6246c`.
- Test cases reported: 31/31.
- Judge runtime: 0.01 s.
- Runtime rank: 1.
- Shortest-code rank: 8.
- Before: #1 0.21 s, #2 0.22 s.
- After: #1 0.01 s, #2 0.21 s.
- Speedup vs post-submission #2: 21×.

## Local validation notes, recorded before judging

# Boss Rush — offline freeze, not judged

**Checked 2026-12-11 11:45 UTC.** Official signed-out all-languages fastest-solutions table 0.21, 0.22, 0.51 s (see `statistics-final.html`). Original GNU++23 source `bossrush_frozen.cpp`, SHA-256 `a2857e0ff1e228f3b986df68cffd44a30c3c21955f15d1a34e9abcfef9a6246c`. Both official samples return 12, 13. No Kattis submission, credentials or repository writes.

**Local gate.** AMD EPYC 9V45 / GCC 14.2.0. Compiled with `g++ -g -O2 -std=gnu++23 -static -s -x c++ -DONLINE_JUDGE bossrush_frozen.cpp -o build/four`; `-DPLAIN_IO` separately forces the portable digit-at-a-time path in `build/fourplain`. Both modes use standard file operations, not mmap. `R=9 PIN=8 python3 replay.py build/four build/fourplain` (fixed seeded round-robin across all cases, both binaries, file/real pipe) checked complete stdout for every timed child. Over 152 maximum-N families (5,472 independent processes), worst median CPU/wall in ms is in `finalround.txt`; columns after file size are native/file, native/pipe, plain/file, plain/pipe. Worst wall in each mode: **6.421 / 7.566 / 7.476 / 8.303 ms**. Conservative local ratio 210/8.303 = **25.29×**, not an actual leaderboard result. The smallest displayed judge time is unknown; a local ratio need not survive the judge. Earlier development versions are preserved separately; clustered same-case timings on the shared machine sometimes showed sustained contention and worse wall values (up to 15.692 ms for the previous source). The exact freeze used the preselected round-robin schedule, without deleting timings.

**Correctness.** `PROOF.md` derives the Euler and cut-rank construction. `literal.cpp` uses unrelated literal subset timing DP for 104,345 exhaustive inputs (all multisets for d<=8, n<=7, w through d+1) and 8,000 random cases to n=12. `deep.py` independently uses Python arbitrary-precision subset DP for 900 wide-integer inputs; 932 CLI file/pipe trials per binary, including no final delimiter, various legal whitespace and zero-padded numeric forms, 4 MiB/page boundaries and long-whitespace paths. Results `literal4.log`, `deep4.log`. Large oracle `checkfull.cpp` separately arranges every start/end and deadline breakpoint, calculates direct difference-array coverage of every elementary clock interval, constructs the explicit undirected availability graph, and performs ordinary BFS for both candidate time and one tick earlier. It does not use sparse maximum cuts, cyclic rank-block merging, DSU, adaptive sorting, or the balanced-orbit shortcut. It certifies feasibility and minimum independently of the production optimizer, though its feasibility criterion shares the proved clock interpretation. All 152 answers checked (logs `fullvalid.txt`, `morevalid.txt`). Of these, 36 families also compare unrelated explicit formulas: binary phase/run counting, already disjoint windows, all coincident phases or complete orbits.

**Stress coverage.** `generate.cpp` produced fixtures 0..79, `more.cpp` 80..151, every one N=300,000. These include uniformly random and clustered phases, minimum/maximum periods and cooldowns, dense multiplicities and wide spells, sorted/reverse/random order, exact rotation invariance, many independent circular components, near-balanced defects, wrap and equal endpoints, and 64-bit time answers. Each expected output and input is in `fixtures/`; all reference outputs indexed by `reference.sha256`. Timed binaries and sanitizer diagnostics are local only.

UBSan subsequently passed all 112,345 small literal checks, all 932 deep CLI trials, and all 152 maximum-N expected outputs; see `ubsliteral.log`, `ubsdeep.log`, `ubsfull.log`.

## Independent root replay

Exact freeze compiled with GNU++23 -O2 static judge flags. All 152 maximum-N deadline-certified fixtures matched in both file and actual pipe modes (304 checks). Root reviewed the circular waiting-edge multiplicity and directed Euler-trail criterion. Conservative local wall gate: 8.4 ms against the vetted incumbent of 0.21 s.
