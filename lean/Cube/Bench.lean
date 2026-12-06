import Cube.Engine

/-- The rest level of cube i in a frontier layout: 5 a tower, 6 a block, anything else one level. -/
def restLevel (layout count i : Nat) : Nat :=
  if layout == 5 then i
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
  let mut worstY := 0.0
  let mut worstH := 0.0
  let mut speed := 0.0
  let mut ok := true
  for i in [0:w.count] do
    let o := i * Cube.BS
    let p := Cube.rd3 w.s o
    let p0 := Cube.rd3 start0 o
    let v := Cube.rd3 w.s (o + 7)
    let level := restLevel layout w.count i
    let dy := (p.y - (0.1 + 0.2 * level.toFloat)).abs
    let dh := ((p.x - p0.x) * (p.x - p0.x) + (p.z - p0.z) * (p.z - p0.z)).sqrt
    let sp := (v.dot v).sqrt
    if !(dy <= 0.005 * (level + 1).toFloat) || !(dh <= 0.02) || !(sp <= 0.05) then ok := false
    worstY := max worstY dy
    worstH := max worstH dh
    speed := max speed sp
  IO.println s!"\{\"engine\":\"lean-avbd\",\"cubes\":{w.count},\"layout\":{layout},\"seed\":{seed},\"defect\":{defect},\"ticks\":{ticks},\"ms_mean\":{(stop - start).toFloat / 1.0e6 / ticks.toFloat},\"contacts\":{w.contactsLastStep},\"worst_dy\":{worstY},\"worst_dh\":{worstH},\"speed_max\":{speed},\"pass\":{ok},\"digest\":\"{(Cube.digest w).toNat}\"}"
