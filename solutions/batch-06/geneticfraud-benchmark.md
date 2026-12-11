# geneticfraud: local and Kattis statistics

[Problem](https://open.kattis.com/problems/geneticfraud) · [Public statistics](https://open.kattis.com/problems/geneticfraud/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](geneticfraud.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T19:23:24+00:00; verdict/rank observation finished 2026-12-11T19:23:39+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `28884acdbdb600704a57d940c00031f47d9830bd81254ae03638959546f58f82`.
- Test cases reported: 8/8.
- Judge runtime: 0.00 s.
- Runtime rank: 1.
- Shortest-code rank: 6.
- Before: #1 0.13 s, #2 0.44 s.
- After: #1 0.00 s, #2 0.13 s.

## Local validation notes, recorded before judging

# Genetic Fraud: candidate freeze, 2026-12-11 UTC
**Preferred: phases.cpp**, SHA-256 28884acdbdb600704a57d940c00031f47d9830bd81254ae03638959546f58f82. Build `g++ -std=gnu++23 -O2 phases.cpp -o phases`. No private inputs, credentials, judge submissions or repository writes. This is an offline local screen, not a judged win.

Public ordinary all-language fastest entries at selection: **0.13 / 0.44 / 0.84 s**. Local comparator is 0.13. On a hypothetical judge display, .02 vs .13 gives 6.5x, .03 gives 4.33x, and .00 cannot verify a numeric ratio. The task name is fictional; test data is arbitrary alphabetic text and the calculation is an abstract substring comparison.

## Strongest local result
Worst *filewise median* across both pinned CPUs and all three transport routes, total 14,733 post-warmup process/answer checks:
- Default AVX-512BW runtime dispatch: 4.1050 ms CPU / 4.8563 ms wall = 31.67x / **26.77x**.
- Baseline x86-64 SSE2, forced via -DPORTABLE: 4.4450 / 5.2283 ms = 29.25x / **24.87x**.
- Standard-integer packed fallback, -DPORTABLE -DSWAR: 4.7640 / 5.8776 ms = 27.29x / **22.12x**.
- These are wall medians, not worst single runs or performance guarantees. The fallback was actually executed, not estimated. No ISA-specific compiler flags in the solution builds. Local compiler and CPU are in environment.txt.

Fingerprints: default c68f2ee61745e9b782b54661407473ef85c5c534539a495089568d73d0812547; baseline d5c1947f7e2516ee6936ac054f9d51b528eae0427ecbdd8dae20b2e87492d80d; integer-only 7756d8448bf1d0d1b3334431b8cc88a56d90896fcec013f6a583b07c4e359199.

## Independent certification and stress
- All three cases of the official sample. 36,424 literal cases: all pairs over the two-letter gap alphabet through length 7, all ternary pairs through 4, and 7,200 further randomized/planted near-threshold examples tested by direct enumeration of start pairs and all required letters.
- 193 generated full/boundary batches, containing 192,001 input pairs in 324,179,491 bytes. **119** files are simultaneously maximal 1,000 tests x 1,000 characters in each string; 33 additional files use 1,000 tests x 999 odd lengths. 12 files change dimensions within the same batch. Cases stress soft and hard barriers, overlapping islands, sparse and dense wildcard regimes, selective/incompatible cores, residue boundaries, long compatible runs interrupted immediately before the target, asymmetric and mirrored alignments, ISA block boundaries, the exact .5 threshold, thresholds 31/32/33 and 159/160/161, and sampled-certificate avoidance.
- oracle.cpp independently computes the full two-row longest-compatible-substring DP with no central anchor or residue argument. oracle2.cpp scans complete alignments and independently measures all matching runs, using raw absolute difference rather than the submission's byte-bias formula. Every reported maximum-file answer was matched against both oracles, including all generated late stress cases. AddressSanitizer+UndefinedBehaviorSanitizer (integer fallback, with LeakSanitizer disabled under ptrace) passed all 193.
- 2,053,462 boolean-profile/offset configurations, 524,286 rare-position subsets, 5,750,784 lane comparisons. 100,000 additional string-swap/reflection/both-reversal/whitespace transformations per executable. See phase-identities.log, phase-metamorph.log and intermediate.log for measurements.
- No bulk fixture is retained; fixtures.tsv contains the generator ID, parameters, bytes, positives and two SHA-256 digests per file. See PROOF.md for why the adaptive filtering, residue transducer, rare anchors, universal symbols, and two-sided compatible cores are exact. SHORTLIST.md documents how only this slug was reserved.

## Measurements and adverse evidence
The CPU8 run includes every one of the 193 families (7 post-warmup interleaved repetitions/route/executable); CPU6 independently repeats 26 adverse/boundary families (11 each) selected by highest CPU and wall medians plus explicit stress IDs. Each executable/transport/family has a warmup before the measured rounds. Route 0 regular input/output files; route 1 cat pipe input and a regular output file; route 2 cat input and captured pipe output. The pinned parent and cat writer share the solver's CPU. Wall clock includes process launch and output capture where applicable, not fixture generation; CPU is solver child user+system usage. Every output is verified against the independent digest. See PHASE_RESULTS.txt, phase8*.json, phase6.json and phase-core6.ids.

The v1 scalar-alignment scheme missed badly (25.62 ms broad preliminary wall); the v2 packed blocker approach also missed (17.68 ms). The v3 fixed probes alone produced up to 21.72 ms on twin-bar data. A sparse161 preliminary v4 both-pipe median reached 19.24 ms; retained despite variability. The penultimate immutable main.cpp (f6af27e77b4c2523b49c1823d6cc7c38b7c3011336bc82b239a3e5fdff641e0f) reached only **17.38x worst wall** on its two-core replay. All raw runs/versions remain. Do not substitute that older source for phases.cpp.

## Replay
`./replay.sh` creates a temporary build, repeats the official/literal/small identity checks and compares 13 selected full-case digests. `./replay.sh verify` also replays all 193 scalable pairs of digests, both independent maximum oracles, the forced-general variant, sanitizers, and metamorphic/medium suites. `./replay.sh timing` replays the complete timing design. CORE/CORE1/CORE2 can be set if affinity differs. Verify archived files with `sha256sum -c SHA256SUMS`; online access is unnecessary.

Final branch audit: forced.cpp bypasses the sampled and rare-anchor shortcuts and executes the full residue transducer for nontrivial unresolved cases. Its complete 193-file digest list is identical. 80,000 further independently generated branch-heavy medium pairs (length 80..500) matched the full DP, complete diagonal oracle, forced algorithm, and three production builds. A separate instrumented build reproduced every digest and recorded 1,808,892 exact central offset checks, 238,993 phase passes, 13,840 universal projections, 51,300 core projections (9,782 reverse passes), and 3,883 deep fallback entries. Those included 245 mandatory rare-anchor proofs, 1,616 full-transducer and 2,022 final sampled-dense completion calls. The instrumented build was not timed. See trace-summary.txt, trace.tsv and forced-fixtures.tsv.

Historical test-harness caveats: LeakSanitizer cannot inspect a ptraced child on this host; full ASan/UBSan checks were rerun with leak inspection disabled. A temporary forced-test translation unit had a local-variable redeclaration; the corrected test-only program was rebuilt and all its recorded digests matched. Neither affected the submitted-source candidate. The immutable source includes no precomputed answer tables and does not depend on those tools or tests.
# Exact half-window alignment

Let n be the common length, k=ceil(n/2), h=floor(n/2), and let a column match if its two letters differ in absolute value by at most one. A longer witness contains a k-column witness, so test length k exactly. Write d for the offset, B-index minus A-index. Only |d|<=n-k is possible. For start s of the window in A, geometric legality is
  max(0,-d) <= s <= min(n-k,n-k-d).

**Phase compression.** Since n<=2k, a length-k window contains exactly one representative of every residue p mod k. It uses A[p+k] when p<s, otherwise A[p]. Thus compatibility at fixed d is a one-switch sequence: initial second copies, then first copies. For any increasing subset of residues, hold two bitsets across offsets. U has not switched yet; V has switched. With F_p matching the first copy and G_p the second, V <- (V|U)&F_p, U <- U&G_p. Missing second copies are false. At the end, V|U contains every offset with a real witness. This unbounded recurrence may permit extra switches/substrings, never false negatives. The fixed and histogram-driven probe lists are ordered, and only filter. Histograms, sampling, and orientation choices are not probability assumptions.

**Exact completion.** Every length-k witness in A contains or touches the cut at h. For offset d the cut in B is j=h+d. The longest compatible run touching that cut (possibly lying entirely on one side) is the sum of the contiguous left- and right-matching lengths, clipped to A/B bounds. Thus a remaining offset is valid iff this sum is at least k. Word masks give the first mismatch in each direction. Padding is ignored geometrically. Reversing the two strings just replaces d by -d; when orientation changes, the solver resets or reflects candidate offsets appropriately.

**Exact sparse transition.** Discard universally compatible observations. Let p follow the last observed residue q, initially q=-1. A switch in the skipped gap is legal for a fixed d precisely when some s in [q+1,p] intersects the geometric start interval above. Since 0<=q+1<=p<=n-k at such a step, this is equivalent to -p<=d<=n-k-(q+1). Permit U->V only in that offset interval. A final switch in [q+1,n-k] is handled identically. When every restrictive residue is present, this is exact (an ignored universally compatible row cannot fail in a geometrically valid window). Otherwise use exact completion for surviving offsets. The byte-aligned lookup variant is only used on little-endian hosts; the verifier is used otherwise.

**Mandatory-symbol reduction.** Mark symbols with few compatible positions in the other string. For n<=2k all k-windows meet this marked set iff there are at most two marked positions hitting all of them. Choose the largest marked p<k. If p>=n-k it alone suffices. Otherwise choose the largest marked q<=p+k: these positions hit all k-windows iff q>=n-k. If none exists then [p+1,p+k] is unmarked; if no p exists then [0,k-1] is unmarked. Every alignment of a real witness must map p or q to a compatible actual position in the other string; enumerate those shifts and check directly. If neither input has a mandatory rare mark, each has a k-window containing common symbols alone. When their complete common alphabets are mutually compatible, those windows give a real positive witness.

**Machine arithmetic.** Lower-case ASCII codes allow biasing A by 126: the signed-byte difference of biased A minus ordinary B exceeds 124 iff the original absolute difference is <=1. The integer-only eight-lane version has no cross-byte borrow since every biased A byte is >= every raw B byte (including guards); adding 3 does not overflow a byte. Byte-high bits of (~d)&(d+3) mark precisely differences 125,126,127. Endianness is normalized when needed.

The algorithm is deterministic and exact. Worst-case O(n+n^2/64) fixed-width mask blocks per test (constant alphabet); no probabilistic hashes, no quadratic scalar matrix. Historical v1/v2 and every subthreshold route remain recorded. Any local ratio is provisional and may be obscured by Kattis's .01 s display precision.

**Additional frozen phases.cpp reductions.** If a dominant letter of the pattern is verified compatible with every text letter, a residue where all existing representatives are that letter can be left out of a necessary phase filter: it imposes no character restriction. First probe actual nontrivial residues, then optionally all of them. Because ignored positions or unrestricted transition gaps could admit a spurious offset, confirm each surviving candidate at the center cut. If there are no nontrivial residues every column of the zero-offset alignment is compatible. A second projection chooses any two successive alphabet letters forming a common core. A complete core-only k-window in each string is an immediate witness. Otherwise probe residues with an out-of-core character, in each orientation, intersecting the survivor sets under d -> -d. No property of the skipped positions is needed for this rejection-only projection. Sampled frequencies choose whether to apply a shortcut, never the result itself.

Root verified the frozen manifest, regenerated all 193 inputs and matched both file and pipe outputs to their independent digest under judge-style flags. Conservative local gate retains the actual integer-only fallback worst wall.
