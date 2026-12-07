import Cube.Engine

/-- The rest level of cube i in a frontier layout: 5 a tower, 6 a block, 7 a person on a chair, anything else one level. -/
def restLevel (layout count i : Nat) : Nat :=
  if layout == 7 then (Cube.CHAIR_PERSON[i]!).2.1
  else if layout == 5 then i
  else if layout == 6 then
    let side := (List.range 33).foldl (fun a k => if k * k * k <= count then k else a) 1
    i / (side * side)
  else 0

/-- bench <cubes> <layout> <ticks> [seed] [defect]: steps with no ops, then prints the step time, digest and
    the pre-registered success rule: every cube within 5 mm per level of its rest height, within 2 cm of its
    start horizontally, slower than 0.05 m/s, all finite. -/
def main (args : List String) : IO Unit := do
  let cubes := args[0]!.toNat!
  let layout := args[1]!.toNat!
  let ticks := args[2]!.toNat!
  let seed := (args[3]?.getD "0").toNat!
  let defect := (args[4]?.getD "0").toNat!
  let kernel := (args[5]?.getD "1") == "1"
  let w0 := Cube.reset cubes layout seed defect kernel
  let mut w := match args[6]? with
    | some n => if defect == 1 then w0 else { w0 with iterations := n.toNat! }
    | none => w0
  if let some b := args[7]? then w := { w with beta := b.toNat!.toFloat }
  if let some m := args[8]? then w := { w with penaltyMin := m.toNat!.toFloat }
  let start0 := w.s
  let start ← IO.monoNanosNow
  for _ in [0:ticks] do
    w := Cube.step w
  let stop ← IO.monoNanosNow
  -- AVBD_DUMP=<file>: start and end pose of every cube, "i px py pz qw qx qy qz" per line, for the MuJoCo oracle.
  if let some path ← IO.getEnv "AVBD_DUMP" then
    let line := fun (st : FloatArray) (i : Nat) =>
      let p := Cube.position st i
      let q := Cube.rdQ st (i * Cube.BS + 3)
      s!"{i} {p.x} {p.y} {p.z} {q.w} {q.x} {q.y} {q.z}"
    let rows := (List.range w.count).map (line start0) ++ ["end"] ++ (List.range w.count).map (line w.s)
    IO.FS.writeFile path (String.intercalate "\n" rows ++ "\n")
  let mut worstY := 0.0
  let mut worstH := 0.0
  let mut speed := 0.0
  let mut ok := true
  for i in [0:w.count] do
    let o := i * Cube.BS
    let p := Cube.position w.s i
    let p0 := Cube.position start0 i
    let v := Cube.rd3 w.s (o + 7)
    let level := restLevel layout w.count i
    let dy := (p.y - (0.1 + 0.2 * level.toFloat)).abs
    let dh := ((p.x - p0.x) * (p.x - p0.x) + (p.z - p0.z) * (p.z - p0.z)).sqrt
    let sp := (v.dot v).sqrt
    if !(dy <= 0.005 * (level + 1).toFloat) || !(dh <= 0.02) || !(sp <= 0.05) then ok := false
    if (← IO.getEnv "AVBD_WHY") == some "1" && (!(dy <= 0.005 * (level + 1).toFloat) || !(dh <= 0.02)) then
      IO.eprintln s!"cube {i} level {level} dy {dy} dh {dh} at {p.x} {p.y} {p.z}"
    worstY := max worstY dy
    worstH := max worstH dh
    speed := max speed sp
  -- The translation gate (AVBD_ORIGIN_UM = "x,y,z", Int64 micrometres like the wire): the same scene stepped at
  -- that absolute origin must match this run, relative to its origin, within a micrometre.
  let mut deviation := -1.0
  if let some spec ← IO.getEnv "AVBD_ORIGIN_UM" then
    let parts := (spec.splitOn ",").map (fun t => t.trim.toInt!)
    let originUm := (parts[0]!, parts[1]!, parts[2]!)
    -- AVBD_LOCAL=1 puts the origin in every body's local part (cells stay 0), so the first steps carry it.
    let inLocal ← IO.getEnv "AVBD_LOCAL"
    let mut wt := if inLocal == some "1" then Cube.reset cubes layout seed defect kernel else Cube.reset cubes layout seed defect kernel originUm
    if inLocal == some "1" then
      let shift : Array Float := #[originUm.1.toFloat * 1.0e-6, originUm.2.1.toFloat * 1.0e-6, originUm.2.2.toFloat * 1.0e-6]
      let mut st := wt.s
      for i in [0:wt.count + 1] do
        for slot in [0, 13, 20] do
          for k in [0:3] do
            st := st.set! (i * Cube.BS + slot + k) (st.get! (i * Cube.BS + slot + k) + shift[k]!)
      wt := { wt with s := st }
    -- AVBD_NUDGE=e moves cube 0 by 10^-e m, to measure how far the scene amplifies a last-bit difference.
    if let some e ← IO.getEnv "AVBD_NUDGE" then
      wt := { wt with s := wt.s.set! 0 (wt.s.get! 0 + Float.pow 10.0 (-(e.toNat!.toFloat))) }
    wt := match args[6]? with
      | some n => if defect == 1 then wt else { wt with iterations := n.toNat! }
      | none => wt
    for _ in [0:ticks] do
      wt := Cube.step wt
    deviation := 0.0
    for i in [0:w.count] do
      let rel := Cube.relativePosition wt.s i originUm
      let e := rel - Cube.relativePosition w.s i (0, 0, 0)
      deviation := max deviation (max e.x.abs (max e.y.abs e.z.abs))
  if deviation >= 0.0 then IO.println s!"\{\"deviation_um\":{deviation * 1.0e6}}"
  IO.println s!"\{\"engine\":\"lean-avbd\",\"cubes\":{w.count},\"layout\":{layout},\"seed\":{seed},\"defect\":{defect},\"ticks\":{ticks},\"ms_mean\":{(stop - start).toFloat / 1.0e6 / ticks.toFloat},\"contacts\":{w.contactsLastStep},\"worst_dy\":{worstY},\"worst_dh\":{worstH},\"speed_max\":{speed},\"pass\":{ok},\"digest\":\"{(Cube.digest w).toNat}\"}"
