# Spike: one island split across K processes with a lagged boundary

Question: can one island be solved by K processes with no network barrier inside a tick, the partition fixed by
gid, the blocks exchanging poses once per tick?

`lean/Cube/SplitBench.lean` emulates it in one process. Each block is its own `World` holding every cube. Its own
cubes are free. Every other cube is either a ghost, refreshed each tick from its owner and made immovable (mass
4e8), or, in the halo modes, simulated free with its real state and its result thrown away.

Ghost modes:
- 0: at its pose from the last tick;
- 1: at its owner's inertial prediction;
- 2: blind, parked far away (the planted control);
- 3 and 4: a halo of depth 1 or 2 simulated free, with mode-0 ghosts past it.

`splitgrid.sh` runs 5 levels (27 6, 64 6, and 4, 6, 8 5) × K = 1, 2, 4, 8 × partitions × modes × 8 seeds, with the
frontier success rule plus jitter (the largest speed over the last 60 ticks).

## Result: no lagged split passes
- K = 1 reproduces the plain bench exactly.
- Mode 0 sinks the blocks 3.8–6.8 cm and jitters them at 0.1–0.8 m/s. Towers collapse at K = 4. 0/8 everywhere.
- Mode 1 explodes at 3–12 m/s. A resting ghost is predicted g·dt² into its neighbour every tick, and its huge
  mass turns that into huge forces.
- Mode 2 (the control) fails, as it must.
- Halo depth 1 passes 4/8 at one cell (27 6, K = 2) and fails the rest.
- Halo depth 2 passes only where the halo covers the whole island, so every block simulates everything. The
  numbers then equal K = 1 bit for bit: no parallel gain. Where it doesn't cover (64 6 at K ≥ 4, every tower),
  it fails.

Why: a stack's weight travels through the whole island inside one Gauss-Seidel solve. Wherever a boundary
lags by a tick, it carries the wrong load, and the stack sinks or jitters.

Splitting one island therefore needs barriers inside the tick, coloured Gauss-Seidel or block-Jacobi, and
those only fit on one machine. Islands stay the unit of recruitment.
