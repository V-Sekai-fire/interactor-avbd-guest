# Spike: 256 cubes on the ground by the smart-object USE rule (hidama-netphysd Spike 5038)

Question: can the Morton ground be plain smart-object data, with no layout branch in the engine or netphysd?

`lean/Cube/Uses.lean` takes the USE rule from `smart-object/chair` (c9e6245):
- The ground is an object with no parts. It advertises 256 `rest` slots; slot j is the 2D Morton decode of j at a
  pitch of 5 half-cube steps (0.525 m).
- A cube is a user, and its `rest` pose is one part at the slot.
- `usesAll ground (-38, 0, -38) 0 rest` places the 256 cubes.
- Islands are rows `(ground, rest, first, count)`: blocks of 64 slots, each a Morton prefix cell. 64 is the largest
  prefix cell under the 124-cube cap.

Check with `lean Cube/Uses.lean` (v4.34.1). Each `#guard` runs when the file compiles:
- 4 islands of 64;
- all 256 cells are distinct and on level 0;
- every island is an 8 × 8 square;
- no two islands' boxes meet.

| island (slots) | x (m) | z (m) |
|---|---|---|
| 0..63 | −3.990 … −0.315 | −3.990 … −0.315 |
| 64..127 | 0.210 … 3.885 | −3.990 … −0.315 |
| 128..191 | −3.990 … −0.315 | 0.210 … 3.885 |
| 192..255 | 0.210 … 3.885 | 0.210 … 3.885 |

Planted controls, both caught: row-order slots (island 0 becomes a 16 × 4 strip), and a zero pitch (every cube in
one cell).

## The engine, started from these cells

`gen.lean` writes each island's cells as bench start poses (`AVBD_START`). The bench then runs layout 0 for 600
ticks under `flock desk.lock taskset -c 4`. The rest rule requires every cube within 5 mm of its rest height,
within 2 cm horizontally, and slower than 0.05 m/s.

| island | cubes | ms per tick | worst dy (m) | worst dh (m) | speed | pass |
|---|---|---|---|---|---|---|
| 0..63 | 64 | 0.071 | 0.0005 | 0 | 0 | yes |
| 64..127 | 64 | 0.071 | 0.0005 | 0 | 0 | yes |
| 128..191 | 64 | 0.069 | 0.0005 | 0 | 0 | yes |
| 192..255 | 64 | 0.079 | 0.0005 | 0 | 0 | yes |
| all 256, one island | 256 | 0.319 | 0.0005 | 0 | 0 | yes |

Controls:

| control | result |
|---|---|
| zero pitch (every cube in one cell) | fails, dh 96 m |
| defect 3 (gravity up) | fails, dy 432 m |
| defect 1 (no solver iterations) | **passes**, dy 0.005 m |

Defect 1 is not caught: a 5 mm drop onto the floor sinks exactly to the 5 mm tolerance. The harness layouts catch
it with 2 cm gaps. The engine gate in step 2 needs a larger drop, or a tighter bound for single-level rest.

Next (step 2): the engine starts a world from a scene's placed cells through the reset op, with no layout branch.
