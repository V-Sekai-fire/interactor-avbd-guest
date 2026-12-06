# interactor-avbd-guest

Rigid-cube physics with Augmented Vertex Block Descent (AVBD, Giles et al. 2025, after
[avbd-demo3d](https://github.com/savant117/avbd-demo3d)), written in Lean 4. The hot loops, the contact
records and the primal-dual solve, are Lean-authored Slang kernels (`slang/AvbdSlang`) that `slangc` turns into
C++, compiled for RV64 and run as a guest on the FlowRV interpreter.

- `lean/Cube/Engine.lean`: the world, the broadphase sweep and islands, and the step.
- `slang/AvbdSlang/Contacts.lean`: cube-cube and floor narrowphase, and contact records (anchors, warm start, basis, Jacobians).
- `slang/AvbdSlang/Solve.lean`: the AVBD primal and dual sweeps.
- `guest/`: the C++ hosts that bind the kernels to Lean, plus native build and profiling scripts.
- `frontier.sh`: the success harness. It runs 6 levels × 8 seeds against a fixed rule, and checks that each
  planted defect is caught.
- `translation.sh`: the range gate. Positions are integer-metre cells plus local parts (`guest/cube_layout.h`), so
  a scene moved by whole metres anywhere in the wire's Int64-micrometre range (about ±61 AU) steps bit for bit the
  same as at the origin. A planted 1e-11 m nudge must be caught.

FlowRV instructions per tick, all cubes awake, the same scenes and probe for both engines (desk, 2026-12-06):

| Cubes (layout) | AVBD | JoltPhysics ([interactor-jolt-guest](https://github.com/V-Sekai-fire/interactor-jolt-guest)) | AVBD ÷ Jolt |
|---|---|---|---|
| 16 (0, on the floor) | 139,209 | 215,203 | 0.65 |
| 8 (5, a tower) | 144,885 | 194,284 | 0.75 |
| 27 (6, a block) | 1,788,845 | 2,138,359 | 0.84 |
| 64 (6) | 5,112,356 | 6,312,781 | 0.81 |
| 125 (6) | 11,332,709 | 14,541,536 | 0.78 |
| 216 (6) | 21,654,661 | 27,534,956 | 0.79 |

The build scripts still point at the author's desk paths.
