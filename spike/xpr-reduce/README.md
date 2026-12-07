# Spike: XPR-style reduce for one island split into blocks

Question: do the two parts of LightSpeed's "XPR Model" (GDC 2023) that our lagged-split spike did not test let one
island run as blocks with no barrier inside a tick?
1. **Reduce with correction:** merge a boundary cube's copies by their changes (Δx, Δv) instead of throwing the
   halo copies away.
2. **Bounded coupling:** merge only every F frames ("forced decoherence"), and cap each copy's pull ("max distance
   to stay entangled").

`lean/Cube/SplitBench.lean` (the lagged-split bench, extended) gives every block its own cubes plus a depth-1
halo, both free, and ghosts past the halo. The new ghost modes:
- 5: average: owner + (1/n) Σ clamp(copy − owner);
- 6: summed corrections: owner + Σ clamp(Δ_k), Δ_k = the copy's change past free fall since the last merge.
Arguments 8 and 9 are F (frames between merges) and the cap in micrometres (0 = none). Mode 3 (halo thrown away)
and mode 2 (the blind planted control) run beside them. `xprgrid.sh`: 4 levels × K = 2, 4 × 10 settings × 8 seeds,
partition by slabs, the frontier success rule; output in `grid.txt` (engine at c9e6245, physics as main).

## Result: no XPR setting passes
| Mode | K = 2 | K = 4 |
|---|---|---|
| 3, halo thrown away (old) | 0–3/8 | 0/8 |
| 5, average | 6/8 at 27-block and 8-tower, 1/8 at 125, 0/8 at 64 | 0/8 everywhere |
| 5 with F = 2 or a 1 mm cap | worse than F = 1, no cap | 0/8 |
| 6, summed corrections | 0/8, explodes (0.4–100 m) | 0/8, explodes |
| 6 with a 100 µm cap | 0–4/8 | 0–2/8 |
| 2, blind control | 0/8 | 0/8 |

- Averaging is better than throwing the halo away, but the same physics as block-Jacobi: a stack's weight crosses
  a boundary one tick late, so it sinks and jitters, and it fails from K = 4.
- Summing corrections counts every shared contact once per copy, so the stack pushes itself apart; a cap only
  limits the damage.
- Longer decoherence (F = 2) and caps make it worse.

Decision (owner, 2026-12-07): block-coloured Gauss–Seidel (spike/coloured-cores), not XPR reduce.
