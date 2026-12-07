# Spike: 256 cubes on the ground, split into islands by Morton prefix cell

Layout 9 puts cube j on the ground at its 2D Morton decode, `(compact1by1 j, compact1by1 (j >> 1))` on a 0.5 m pitch,
centred for 256, resting at y = 0.1 m (0.2 m cubes). A Morton prefix cell is a contiguous index range, so an island
is `first … first + n − 1` (reset's new `first`, the RESET op's slot at offset 24). The largest prefix cell under the
124-cube island cap is 64 cubes, so 256 cubes are 4 islands.

Native bench (`AVBD_FIRST=k bench 64 9 640`, desk lock, core 4), 640 ticks with no ops:

| island (cubes) | x (m) | z (m) | ground cells | overlap with earlier islands | ms per tick | rest rule |
|---|---|---|---|---|---|---|
| 0..63 | −3.75 … −0.25 | 0.25 … 3.75 | 64 | 0 | 0.124 | pass |
| 64..127 | 0.25 … 3.75 | 0.25 … 3.75 | 64 | 0 | 0.137 | pass |
| 128..191 | −3.75 … −0.25 | −3.75 … −0.25 | 64 | 0 | 0.097 | pass |
| 192..255 | 0.25 … 3.75 | −3.75 … −0.25 | 64 | 0 | 0.088 | pass |

- Every island: worst vertical settle 0.5 mm, horizontal 0, top speed 0: resting stays resting.
- Over all islands: 256 distinct ground cells. Each island is one 4 m quadrant.
- For comparison, all 256 as one island: 0.377 ms per tick, rest rule passes, but over the 124 cap.
