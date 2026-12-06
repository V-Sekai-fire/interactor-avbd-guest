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

The 16-cube resting tick takes 140,504 FlowRV instructions, a 27-cube block 1,814,510 and a 64-cube block 5,335,999. JoltPhysics takes 206,254 for the same scene
([interactor-jolt-guest](https://github.com/V-Sekai-fire/interactor-jolt-guest)).

The build scripts still point at the author's desk paths.
