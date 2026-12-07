# Spike: one global solve instead of Gauss-Seidel sweeps, and Turbo on an integer codec (fails as a tick solver)

Owner 2026-12-07: "never inside the tick. rescind. please test it" and "just spike it. I wanna see how it fails".

## A. Global Newton step in the AVBD loop (`AVBD_GLOBAL`, `guest/avbd_host.cpp`, native bench, seed 1)
The per-body primal sweep is replaced by one 6n system over every body (all contact Jacobians coupled, dense Cholesky,
double). Mode 1: every row stiff as the kernel stamps it. Mode 2: rows stiff only while the normal force pushes. Mode 3:
the active set iterated to a fixpoint (Turbo's propagate-until-no-change strategy, at most 8 global solves per step).

| | 8-tower | chair (55) | 64 block | 125 block |
|---|---|---|---|---|
| mode 1, 1 iteration | falls 1.4 m | drift 0.046, fails | 0.021, fails | 0.028, fails, 47 ms |
| mode 2, 1 iteration | falls | falls | fails | collapses 0.80 m |
| mode 3, 1 iteration | falls | fails | fails; 145 of 300 steps never settle (13,460 flips) | |
| mode 3, 3 iterations | passes | passes, 17.8 ms | passes, 65.6 ms; 301 of 900 steps unsettled | |

How it fails: order was not the problem. AVBD's penalty stiffness and force estimates ramp through the dual updates; one
exact global step gets one ramp, so stacks sag or fall exactly as with one sweep. At 3 iterations it holds, at 20-100x the
cost (dense; a sparse factorization would cut that but not below the 3 sweeps' 0.6 ms).

## B. Turbo itself, integer codec (`tower.py`, `pyramid.py` -> `.cp` dump -> `tools/turbo_solve.exs` of interactor-persona-frontier, Lean-emitted search, one CPU thread)
One tick of a resting vertical stack as integer constraints: positions and gaps in um, impulses as um of position change
(equal masses), complementarity by a boolean per contact (lambda <= M b, gap <= M (1 - b)).

| scene | variables / bytecodes | nodes | result | solve time |
|---|---|---|---|---|
| tower 124 | 1,244 / 1,116 | 1 (propagation alone) | exact (lambda_1 = N g dt^2) | ~10 ms incl. process |
| pyramid 136 bricks (each on two) | 2,708 / 2,688 | 137, 0 fails | positions exact; force split arbitrary (min-value: whole load on one support) | 173 ms |

How it fails:
- int32 overflow: unbounded positions (+-2^31) wrap in the interval adds and the root is bot. Positions must be bounded
  well inside int32, which breaks the absolute Int64 um coordinate rule unless the tick works in island-relative offsets.
- Cost: every search node runs a full propagation fixpoint; 136 bricks take 173 ms, ~90x the 2 ms tick.
- Indeterminate stacks need search per brick, and the chosen force split is the value order's, not physical.
- Not encodable linearly: rotation (products of unknowns) and the friction cone. Turbo's `*` of two interval variables
  propagates but loosely, so a 3-D cube step would be a nonlinear CP with search, far past these numbers.
