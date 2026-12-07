import Cube.Engine

/-! Spike: one island split across K processes with a lagged boundary, emulated in one process.
    Each block is its own `World` holding every cube. Its own cubes are free. The other blocks' cubes are
    ghosts, refreshed each tick from their owners and made immovable by a huge mass, so each one ends the
    solve at its inertial target. Blocks exchange poses once per tick and never inside a tick.
    Ghost modes: 0 at last tick's pose (the velocity cancels gravity), 1 at the owner's inertial prediction,
    2 blind (ghosts parked far away, a planted control that must fail). -/

def restLevel (layout count i : Nat) : Nat :=
  if layout == 5 then i
  else if layout == 6 then
    let side := (List.range 33).foldl (fun a k => if k * k * k <= count then k else a) 1
    i / (side * side)
  else 0

def GHOST_MASS : Float := 4.0e8
def GHOST_MOMENT : Float := 2.666666666666667e6

/-- Block of each cube: 0 contiguous gid ranges, 1 slabs along the axis of greatest spread at reset. -/
def partition (s : FloatArray) (count k : Nat) (mode : Nat) : Array Nat := Id.run do
  if mode == 0 then return (Array.range count).map (fun i => i * k / count)
  let coord (i a : Nat) : Float := s.get! (i * Cube.BS + a)
  let spread (a : Nat) : Float :=
    let xs := (List.range count).map (coord · a)
    xs.foldl max (-1.0e30) - xs.foldl min 1.0e30
  let axis := if spread 0 >= spread 1 && spread 0 >= spread 2 then 0 else if spread 1 >= spread 2 then 1 else 2
  let order := (Array.range count).qsort (fun i j => coord i axis < coord j axis || (coord i axis == coord j axis && i < j))
  let mut block := Array.replicate count 0
  for r in [0:count] do
    block := block.set! order[r]! (r * k / count)
  return block

/-- Writes cube i of `src` into `dst` as a ghost (mode 0 or 1) or parks it far away (mode 2). -/
def ghost (dst src : FloatArray) (i mode : Nat) : FloatArray := Id.run do
  let o := i * Cube.BS
  let mut d := dst
  for c in [0:7] do
    d := d.set! (o + c) (src.get! (o + c))
  let vy := -Cube.GRAVITY * Cube.DT
  for c in [0:6] do
    let v := if mode == 1 then src.get! (o + 7 + c) else if c == 1 then vy else 0.0
    d := d.set! (o + 7 + c) v
  for c in [0:3] do
    d := d.set! (o + 27 + c) (d.get! (o + 7 + c))
  if mode == 2 then
    d := d.set! o (1000.0 + i.toFloat * 2.0)
    d := d.set! (o + 1) 50.0
  d := d.set! (o + 30) GHOST_MASS
  d := d.set! (o + 31) GHOST_MOMENT
  return d

/-- The foreign cubes within `depth` hops of block j, a hop being centres closer than two bounding spheres. -/
def haloOf (s : FloatArray) (block : Array Nat) (count j depth : Nat) : Array Bool := Id.run do
  let reach := 2.0 * Cube.BOUND + 0.002
  let mut inSet := (Array.range count).map (fun i => block[i]! == j)
  let mut halo := Array.replicate count false
  for _ in [0:depth] do
    let mut add := Array.replicate count false
    for i in [0:count] do
      if !inSet[i]! then
        for m in [0:count] do
          if inSet[m]! then
            let d := Cube.rd3 s (i * Cube.BS) - Cube.rd3 s (m * Cube.BS)
            if (d.dot d).sqrt < reach then add := add.set! i true
    for i in [0:count] do
      if add[i]! then
        inSet := inSet.set! i true
        halo := halo.set! i true
  return halo

/-- XPR-style reduce of one cube's copies (GDC 2023 "XPR Model"): the owner's copy plus every halo copy.
    Mode 5 averages: owner + (1/n) Σ clamp(copy - owner). Mode 6 sums the corrections: owner + Σ clamp(Δ_k), Δ_k the
    copy's change past free fall from the last sync. `cap` bounds each copy's pull (metres; per DT for velocities),
    0 = no bound. Positions and velocities merge; the orientation stays the owner's. -/
def reduceCopies (owner : FloatArray) (copies : Array FloatArray) (base : FloatArray) (o mode frames : Nat)
    (cap : Float) : FloatArray := Id.run do
  let clamp (x limit : Float) : Float := if limit <= 0.0 then x else max (-limit) (min limit x)
  let n := (copies.size + 1).toFloat
  let f := frames.toFloat
  let mut d := owner
  for c in [0:3] do
    let v0 := base.get! (o + 7 + c)
    let gravity := if c == 1 then Cube.GRAVITY else 0.0
    let predicted := base.get! (o + c) + f * v0 * Cube.DT + gravity * Cube.DT * Cube.DT * f * (f + 1.0) * 0.5
    let mut sum := 0.0
    for copy in copies do
      let pull := if mode == 5 then copy.get! (o + c) - owner.get! (o + c) else copy.get! (o + c) - predicted
      sum := sum + clamp pull cap
    d := d.set! (o + c) (owner.get! (o + c) + (if mode == 5 then sum / n else sum))
  for c in [0:6] do
    let gravity := if c == 1 then Cube.GRAVITY else 0.0
    let predicted := base.get! (o + 7 + c) + f * gravity * Cube.DT
    let mut sum := 0.0
    for copy in copies do
      let pull := if mode == 5 then copy.get! (o + 7 + c) - owner.get! (o + 7 + c) else copy.get! (o + 7 + c) - predicted
      sum := sum + clamp pull (cap / Cube.DT)
    d := d.set! (o + 7 + c) (owner.get! (o + 7 + c) + (if mode == 5 then sum / n else sum))
  return d

/-- split <cubes> <layout> <ticks> <seed> <K> <partition 0|1> <ghost 0..6> [frames] [cap]
    Ghost modes 5 and 6 keep a depth-1 halo free and reduce the copies every `frames` ticks (XPR's forced
    decoherence), each copy's pull bounded by `cap`. -/
def main (args : List String) : IO Unit := do
  let cubes := args[0]!.toNat!
  let layout := args[1]!.toNat!
  let ticks := args[2]!.toNat!
  let seed := (args[3]?.getD "0").toNat!
  let k := max 1 (args[4]?.getD "1").toNat!
  let pmode := (args[5]?.getD "0").toNat!
  let gmode := (args[6]?.getD "0").toNat!
  let frames := max 1 (args[7]?.getD "1").toNat!
  let cap := (args[8]?.getD "0").toNat!.toFloat * 1.0e-6 -- micrometres
  let w0 := Cube.reset cubes layout seed 0 true
  let count := w0.count
  let block := partition w0.s count k pmode
  let mut worlds := Array.replicate k w0
  -- Authoritative state: each cube from its owner's world.
  let mut truth := w0.s
  let start0 := w0.s
  let mut worstSpeed := 0.0
  let mut worstStep := 0.0
  let mut haloSets : Array (Array Bool) := Array.replicate k (Array.replicate count false)
  let mut syncBase := truth
  for t in [0:ticks] do
    let before := truth
    if gmode >= 5 && k > 1 then
      let sync := t % frames == 0
      if sync then
        syncBase := truth
        haloSets := (Array.range k).map (fun j => haloOf truth block count j 1)
      for j in [0:k] do
        let mut s := (worlds.getD j w0).s
        for i in [0:count] do
          let mine := block[i]! == j || haloSets[j]![i]!
          if mine then
            if sync then
              for c in [0:Cube.BS] do
                s := s.set! (i * Cube.BS + c) (truth.get! (i * Cube.BS + c))
          else s := ghost s truth i 0
        worlds := worlds.set! j (Cube.step { worlds.getD j w0 with s })
      let mut next := truth
      for i in [0:count] do
        let owner := (worlds.getD block[i]! w0).s
        for c in [0:Cube.BS] do
          next := next.set! (i * Cube.BS + c) (owner.get! (i * Cube.BS + c))
      if (t + 1) % frames == 0 then
        for i in [0:count] do
          let copies := (Array.range k).filterMap (fun j => if j != block[i]! && haloSets[j]![i]! then some (worlds.getD j w0).s else none)
          if copies.size > 0 then
            next := reduceCopies next copies syncBase (i * Cube.BS) gmode frames cap
      truth := next
      if t + 60 >= ticks then
        for i in [0:count] do
          let o := i * Cube.BS
          let v := Cube.rd3 truth (o + 7)
          let dp := Cube.rd3 truth o - Cube.rd3 before o
          worstSpeed := max worstSpeed (v.dot v).sqrt
          worstStep := max worstStep (dp.dot dp).sqrt
      continue
    let before := truth
    let mut next := truth
    for j in [0:k] do
      let mut w := worlds.getD j w0
      if k > 1 then
        let mut s := w.s
        -- Modes 3 and 4: a halo of foreign cubes within reach of the block (depth 1 or 2) is simulated free
        -- with its real state, its results thrown away; cubes past it are ghosts at last tick's pose.
        let halo := haloOf truth block count j (if gmode == 3 then 1 else if gmode == 4 then 2 else 0)
        for i in [0:count] do
          if block[i]! != j then
            if halo[i]! then
              for c in [0:Cube.BS] do
                s := s.set! (i * Cube.BS + c) (truth.get! (i * Cube.BS + c))
            else s := ghost s truth i (if gmode >= 3 then 0 else gmode)
        w := { w with s }
      w := Cube.step w
      worlds := worlds.set! j w
      for i in [0:count] do
        if block[i]! == j then
          for c in [0:Cube.BS] do
            next := next.set! (i * Cube.BS + c) (w.s.get! (i * Cube.BS + c))
    truth := next
    if t + 60 >= ticks then
      for i in [0:count] do
        let o := i * Cube.BS
        let v := Cube.rd3 truth (o + 7)
        let dp := Cube.rd3 truth o - Cube.rd3 before o
        worstSpeed := max worstSpeed (v.dot v).sqrt
        worstStep := max worstStep (dp.dot dp).sqrt
  let mut worstY := 0.0
  let mut worstH := 0.0
  let mut speed := 0.0
  let mut ok := true
  for i in [0:count] do
    let o := i * Cube.BS
    let p := Cube.rd3 truth o
    let p0 := Cube.rd3 start0 o
    let v := Cube.rd3 truth (o + 7)
    let level := restLevel layout count i
    let dy := (p.y - (0.1 + 0.2 * level.toFloat)).abs
    let dh := ((p.x - p0.x) * (p.x - p0.x) + (p.z - p0.z) * (p.z - p0.z)).sqrt
    let sp := (v.dot v).sqrt
    if !(dy <= 0.005 * (level + 1).toFloat) || !(dh <= 0.02) || !(sp <= 0.05) then ok := false
    worstY := max worstY dy
    worstH := max worstH dh
    speed := max speed sp
  IO.println s!"\{\"cubes\":{count},\"layout\":{layout},\"seed\":{seed},\"k\":{k},\"partition\":{pmode},\"ghost\":{gmode},\"frames\":{frames},\"cap_um\":{cap * 1.0e6},\"worst_dy\":{worstY},\"worst_dh\":{worstH},\"speed_max\":{speed},\"jitter_speed60\":{worstSpeed},\"jitter_step60\":{worstStep},\"pass\":{ok}}"
