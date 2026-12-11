# whiteboard: local and Kattis statistics

[Problem](https://open.kattis.com/problems/whiteboard) · [Public statistics](https://open.kattis.com/problems/whiteboard/statistics)

Times and ranks are public snapshots. Ratios use displayed, rounded
[Submitted source](whiteboard.cpp)

times, not matched-hardware reruns. Ranks are per problem, not account ranks.

## Kattis attempt 1

- UTC start: 2026-12-11T04:12:41+00:00; verdict/rank observation finished 2026-12-11T04:13:23+00:00.
- Verdict: Accepted. Speed target: 6×.
- Source SHA-256: `797d25b35b21d311a1e61caf3f1151ce5a34a92624ebeeb4dc9ceb5e93184439`.
- Test cases reported: 66/66.
- Judge runtime: 0.03 s.
- Runtime rank: 1.
- Shortest-code rank: not verified in the public top ten.
- Before: #1 0.34 s, #2 0.41 s.
- After: #1 0.03 s, #2 0.34 s.
- Speedup vs post-submission #2: 11.3×.

## Local validation notes, recorded before judging

# Whiteboard: offline 2D tile and block rework

[Official statement](https://open.kattis.com/problems/whiteboard) checked by public GET: at most 1,000,000 cells, 1,000,000 commands, legal distances, and a 4-second CPU limit. The [public statistics](https://open.kattis.com/problems/whiteboard/statistics) listed 0.34 s first and 0.41 s second when checked. No authentication or submission was attempted. The approved original, its gate, and the separate onedim rework in the parent directory are unchanged.

## Algorithm and correctness

A visited cell is marked exactly when its last visit is at or before the dry-out time. Its last time supplies a lower bound for a marked target cell and an upper bound one lower for a blank target cell. Unvisited target marks are impossible. The implementation uses signed 64-bit time; timestep 1 is the initial bottom-left cell.

1. For the 2D path, each 8-by-8 tile has a common remaining-cell mask and an ink mask. A stroke can claim a whole slice of a tile at once. The extreme newly claimed ink time and blank time in the slice suffice for the two bounds; time is monotone along a stroke. Every horizontal and vertical slice has a presence bit in a word hierarchy. When a tile changes, its newly empty row and column slices clear their corresponding hierarchy entries. One-axis runs also track the connected interval already handled and only paint extensions. Per-line cache intervals are conservative: they are populated only by previously painted intervals, and can be merged if they overlap or touch.
2. Store the start, time, and bounding rectangle of each block of 128 commands. A prefix-sum snapshot counts remaining relevant cells. If a rectangle is empty in a snapshot, every cell in its block was already assigned a later visit. Restore the earlier block start and time without processing its commands. Staleness can only hide a new opportunity: remaining cells are deleted, never added. The snapshot can exclude cells on neither a horizontal-stroke row nor a vertical-stroke column, because no traversed point lies outside that support. Rebuilds are limited and delayed until progress stalls.
3. For sparse stripe support, take an inexpensive extra forward pass. Add inclusive stroke intervals to compressed row/column difference arrays, then prefix-sum them. This gives the **exact** eventual visited bitmap, so the reverse pass never has to keep impossible cells in its tile masks. It can stop as soon as every real visited tile is assigned, even if most board cells are never visited. The fallback runs on the full board. Short total walks use direct unit steps; a one-dimensional walk instead extends one seen interval.
4. Either incident command may include the shared endpoint: both assign it the identical timestamp, and a cell is claimed only once. This accounts for the initial position too.

The primary stroke traversal is bounded by the number of commands plus the number of successful cell claims. A partially overlapping first or last slice may be probed without a claim, costing at most two such probes per stroke. Word hierarchy queries and tile slice operations have fixed depth. The sparse support pass and the capped snapshot rebuilds each scan at most O(n + hw) work under the grid limits.

## Validation

Four official samples and 1,200 literal mark/erase simulations passed. An additional independent unit-step oracle checked 1,800 tile-boundary cases, 72 long block-skip cases and four long sparse-lattice cases (including CRLF and absent final newline). Fifteen full-size benchmark families (1,000,000 cells and commands each) cover horizontal/vertical snakes, both 1D orientations, board-wide randomness, erase patches touching the edge or inside the board, unit walks and unit-heavy turns, repeated sparse diagonals, interleaved bands, a crosshatch, and the two transposes of a 2-by-500,000 patch. They were compared byte for byte with the existing parent-directory one-dimensional rework.

GCC 14.2.0 GNU++23 -O2 static on AMD EPYC 9V45. CPU timing is user+sys from wait4; seven interleaved trials per binary and destination, including actual stdout drained and checked. All bulk data stays under /workspace/shared.

### Measured performance

| Metric, worst median across 15 full-size families | Parent onedim rework | New 2D candidate |
|---|---:|---:|
| Full stdout pipe CPU | 29.45 ms | **14.18 ms** |
| Full stdout pipe wall | 29.90 ms | **14.43 ms** |
| /dev/null CPU | 29.44 ms | **14.31 ms** |

Relative to the 0.34 s public incumbent, the fully drained comparison is **23.98× CPU** and **23.56× wall**, against a 17.00 ms local target for 20×. The limiting CPU family was the interleaved two-band sparse path (which is faster in the parent variant); the limiting wall family was the crosshatch. The original mixed 2D family dropped from 28.22 ms to 10.64 ms median CPU under the same GNU++23 static pipe harness. An instrumented, untimed replay verified that rectangle certificates bypassed 995,328 commands in that mixed family and in the interior-patch family, and 999,296 in the thin-patch family. This is measured local headroom, not official judge timing.

```sh
g++ -std=gnu++23 -O2 -pipe -static -s whiteboard_tile.cpp -o /tmp/wb_final
g++ -std=gnu++23 -O2 -pipe -static -s ../onedim-rework.cpp -o /tmp/wbtroot
for i in 1 2 3 4; do /tmp/wb_final <sample$i.in | diff -u sample$i.ans -; done
python wb_verify.py /tmp/wb_final
python oracle_extra.py /tmp/wb_final
python wb_verify.py /tmp/wb_final generate
python extra_workloads.py /workspace/shared/whiteboard_workloads
python final_bench.py /tmp/wbtroot /tmp/wb_final /workspace/shared/whiteboard_workloads
```

Earlier source and gate are archived. Root replay GNU++23 -O2 static judge-style flags: all four samples (normalizing empty lines in sample output), 3,076 oracle tests, 15 full-size byte comparisons and repeated timings. Worst wall median 14.53 ms.
