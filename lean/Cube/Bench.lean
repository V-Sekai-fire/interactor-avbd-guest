import Cube.Engine

/-- bench <cubes> <layout> <ticks>: steps with no ops; prints the step time, digest and resting heights. -/
def main (args : List String) : IO Unit := do
  let cubes := args[0]!.toNat!
  let layout := args[1]!.toNat!
  let ticks := args[2]!.toNat!
  let mut w := Cube.reset cubes layout
  let start ← IO.monoNanosNow
  for _ in [0:ticks] do
    w := Cube.step w
  let stop ← IO.monoNanosNow
  let mut lowest := 1.0e9
  let mut highest := -1.0e9
  let mut speed := 0.0
  for i in [0:w.count] do
    let y := w.s.get! (i * Cube.BS + 1)
    lowest := min lowest y
    highest := max highest y
    let v := Cube.rd3 w.s (i * Cube.BS + 7)
    speed := max speed (v.dot v).sqrt
  IO.println s!"\{\"engine\":\"lean-cube\",\"cubes\":{w.count},\"layout\":{layout},\"ticks\":{ticks},\"ms_mean\":{(stop - start).toFloat / 1.0e6 / ticks.toFloat},\"contacts\":{w.contactsLastStep},\"y_min\":{lowest},\"y_max\":{highest},\"speed_max\":{speed},\"digest\":\"{(Cube.digest w).toNat}\"}"
