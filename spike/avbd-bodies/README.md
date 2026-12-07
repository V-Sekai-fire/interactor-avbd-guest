# Spike `avbd-bodies`: one AVBD solver + one universal gate for rigid, soft, and skeleton

AVBD was extracted from the fabric solver (V-Sekai-fire/interactor-drape-guest, `Cloth.Avbd`), whose VBD pipeline is
per-element: a `<Constraint>Force` (gradient + Gauss–Newton Hessian block) gathered into a per-element system,
solved, then an augmented-Lagrange `<Constraint>DualUpdate`. The cube solver's `System.stamp`/`primal`/`dual` is the
same pipeline with a 6×6 (rotation) block. So **the three body kinds are one solver with different constraints**, and
`stepAll` (`lean/Cube/Bodies.lean`) stamps them all in one per-body sweep:

| body kind | constraints |
|---|---|
| rigid body | contacts (kernel narrowphase, unilateral) |
| skeleton | welds / ball-joints / pins — 6 bilateral rows to a parent body, error via `cellDelta` |
| soft body | stretch springs (ported from drape-guest `SpringForce.lean`, DiffCloth: grad `k·c·n`, GN Hess `k·n nᵀ`, AL `λ += γ·c` ≡ `System.stamp jl=±n k f=k·c+λ`) |

## The universal gate

One rule for every body kind, because every scene is a configuration of contacts + welds + springs:

> **Drive `stepAll` to rest, then pass iff every constraint residual ≤ 1 mm.**

`residual` is uniform: weld joint gap `|weldErr|`, spring strain `|len − rest|`, floor penetration — all metres, one
tolerance. Each case carries a **planted control** (a constraint disabled or sign-flipped) that *must* go red, so the
gate is proven able to report both outcomes (`write-checks-that-can-fail`). Run: `slang/gen.sh && spike/avbd-bodies/build.sh`.

## Result (fork `main`, Lean oracle, 20 iterations)

| case | pass | worst residual | at rest |
|---|---|---|---|
| rigid_cube | **PASS** | 0.5 mm | yes |
| skeleton_chain (5 bones) | **FAIL** | 2000 mm | yes |
| soft_cloth (4×4) | **FAIL** | — | no (oscillates) |
| control: skeleton weld sign-flipped | FAIL (red ✓) | 2000 mm | — |
| control: soft springs removed | FAIL (red ✓) | 3132 mm | — |

The gate passes the rigid body and **catches two real defects**; both planted controls go red, so the gate measures
something.

## Diagnosis

- **Rigid works** end to end on the unified solver.
- **A single weld to a fixed frame holds under gravity** (verified separately: a bone stays on its anchor at (0,2,0),
  `wk` ramps to ~1.5e6). The failure is specific to a **chain of dynamic-parent welds** and to **cloth settling**: the
  weld is one-sided (child pulled to parent, no reaction on the parent), so a gravity-loaded chain and a sprung sheet
  do not reach the right rest state with a one-sided Gauss–Seidel sweep.
- The fix is the fabric solver's own machinery, which is why we review it rather than reinvent: **two-sided
  (momentum-conserving) body-on-body constraints** and the **membrane + bending** constraints (drape-guest
  `TriangleMembraneForce` / `TriangleBending`), whose AL the fabric team already tuned (see its PR-F note that
  attachment-only AL does not settle a dress). Porting those into `stepAll` is the follow-up; the universal gate
  above is the acceptance test that will turn green when they land.

## Limits

Lean oracle only (Slang kernel port pending); springs are one-sided and stretch-only (no bending); the gate's
residual uses a floor-penetration proxy for contacts.

## Universal logic-gate layer (`lean/Cube/Gate.lean`)

The AVBD **constraint row is the physics NAND**. Every behaviour compiles to one augmented-Lagrange row on one body:

    Row := (body, ∇C_lin, ∇C_ang, C, k, λ, unilateral?)

and the whole solver is one gate run over rows: `H += k ∇C∇Cᵀ`, `g += ∇C (k·C + λ)` (clamp `f ≤ 0` if unilateral),
solve `H δ = −g`, ascend `λ += k·C`. The `Constraint → Row` compiler shows the three body kinds are just different
bags of the one row:

| constraint | rows |
|---|---|
| contact (rigid) | 1 (unilateral) |
| spring (soft stretch) | 2 (bilateral, ±n̂) |
| weld / joint / pin (skeleton) | 6 one-sided, 12 two-sided |

A penetrating contact row stamped into an empty system yields the expected upward push (`rhs_y = −2`), so the gate
runs real physics, not just bookkeeping.

And the row **is a logic relation**: `row(kind, body, ∇C, C, k, λ)` is a tuple in the store, and satisfying it
(`C → 0`) is unification up to a tolerance. The same relational rows the microKanren evaluator reads (one-engine
Step 3c/8/9) are the rows the physics solver stamps — one universal gate spanning physics and logic. That is the
bridge from this solver to the rules engine: a constraint solve and a logic query are the same fold over rows.
