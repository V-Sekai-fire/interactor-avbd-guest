/-
A rigid-cube engine for the cube demo: equal cubes on a floor, Godot frame (Y up, metres).

The solver is a soft-step sequential-impulse solver (Box2D v3's scheme): sub-steps, each with a warm start, one
biased solve, a position integration and one relaxing solve. Contacts come from a separating-axis test with face
clipping between cubes, and from the eight corners against the floor. Cubes have isotropic inertia, so the inverse
inertia is one number and needs no rotation.

All state lives in one FloatArray, updated in place: the body region, then the contact region.
-/
namespace Cube

-- Float literals, built once: a literal inside a function is rebuilt by Float.ofScientific on every call.
def F_0_0 : Float := 0.0
def F_2000_0 : Float := 2000.0
def F_5000_0 : Float := 5000.0
def F_0_101 : Float := 0.101
def F_0_12 : Float := 0.12
def F_0_201 : Float := 0.201
def F_0_03 : Float := 0.03
def F_0_0005 : Float := 0.0005
def F_0_01 : Float := 0.01
def F_0_1 : Float := 0.1
def F_0_11 : Float := 0.11
def F_0_175 : Float := 0.175
def F_0_21 : Float := 0.21
def F_0_22 : Float := 0.22
def F_0_24 : Float := 0.24
def F_0_25 : Float := 0.25
def F_0_35 : Float := 0.35
def F_0_4 : Float := 0.4
def F_0_5 : Float := 0.5
def F_100_0 : Float := 100.0
def F_1_0 : Float := 1.0
def F_1_0e30 : Float := 1.0e30
def F_1_0em300 : Float := 1.0e-300
def F_1_0em6 : Float := 1.0e-6
def F_1_0em9 : Float := 1.0e-9
def F_200_0 : Float := 200.0
def F_2_0 : Float := 2.0
def F_2_5em5 : Float := 2.5e-5
def F_3_0 : Float := 3.0
def F_4_0 : Float := 4.0

structure V3 where
  x : Float
  y : Float
  z : Float
deriving Inhabited

namespace V3
@[inline] def add (a b : V3) : V3 := ⟨a.x + b.x, a.y + b.y, a.z + b.z⟩
@[inline] def sub (a b : V3) : V3 := ⟨a.x - b.x, a.y - b.y, a.z - b.z⟩
@[inline] def scale (a : V3) (k : Float) : V3 := ⟨a.x * k, a.y * k, a.z * k⟩
@[inline] def dot (a b : V3) : Float := a.x * b.x + a.y * b.y + a.z * b.z
@[inline] def cross (a b : V3) : V3 := ⟨a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x⟩
@[inline] def neg (a : V3) : V3 := ⟨-a.x, -a.y, -a.z⟩
@[inline] def zero : V3 := ⟨F_0_0, F_0_0, F_0_0⟩
end V3

instance : Add V3 := ⟨V3.add⟩
instance : Sub V3 := ⟨V3.sub⟩
instance : HMul V3 Float V3 := ⟨V3.scale⟩
instance : Neg V3 := ⟨V3.neg⟩

/-- A unit quaternion {w, x, y, z}. -/
structure Q where
  w : Float
  x : Float
  y : Float
  z : Float

@[inline] def rotate (q : Q) (v : V3) : V3 :=
  let u : V3 := ⟨q.x, q.y, q.z⟩
  let t := (u.cross v) * F_2_0
  v + t * q.w + u.cross t

@[inline] def rotateInverse (q : Q) (v : V3) : V3 := rotate ⟨q.w, -q.x, -q.y, -q.z⟩ v

@[inline] def axis (q : Q) (k : Nat) : V3 :=
  match k with
  | 0 => rotate q ⟨F_1_0, F_0_0, F_0_0⟩
  | 1 => rotate q ⟨F_0_0, F_1_0, F_0_0⟩
  | _ => rotate q ⟨F_0_0, F_0_0, F_1_0⟩


-- Cube constants.
def HALF : Float := 0.1
def BOUND : Float := 0.17320508075688773 -- HALF * sqrt 3
def MASS : Float := 4.0 -- 0.2^3 m^3 at density 500
def MOMENT : Float := 0.02666666666666667 -- MASS * (0.2^2 + 0.2^2) / 12, the same about every axis
def FRICTION : Float := 1.0
def GRAVITY : Float := -9.81
def DT : Float := 0.015625

-- AVBD (Giles et al. 2025, after savant117/avbd-demo3d): its defaults, with the collision margin scaled from
-- the demo's 1 m boxes to these 0.2 m cubes.
def ITERATIONS : Nat := 3 -- frontier harness 2026-12-06 at BETA 1e5: 3 holds every level 8/8, 2 loses four
def ALPHA : Float := 0.99 -- stabilisation: share of the step-start error kept
def BETA : Float := 100000.0 -- penalty ramp; frontier harness 2026-12-06: 1e4 lost the 8-tower (0/8), 1e5 holds all levels
def GAMMA : Float := 0.999 -- warm-start decay
def PENALTY_MIN : Float := 1.0
def PENALTY_MAX : Float := 10000000000.0
def MARGIN : Float := 0.002
def STICK_THRESHOLD : Float := 0.00001

-- Body record: p 0..2, q 3..6 (w x y z), v 7..9, w 10..12, initial p 13..15, initial q 16..19,
-- inertial p 20..22, inertial q 23..26, previous v 27..29, mass 30, moment 31. The floor is the static body
-- (mass 0) after the cubes.
def BS : Nat := 32
-- Contact record: a 0, b 1, basis rows n 2..4 (from b to a), t1 5..7, t2 8..10, rA 11..13 and rB 14..16 in
-- body space, C0 17..19, penalty 20..22, lambda 23..25, stick 26, friction 27.
def CS : Nat := 46

@[inline] def rd3 (s : FloatArray) (o : Nat) : V3 := ⟨s.get! o, s.get! (o + 1), s.get! (o + 2)⟩
@[inline] def wr3 (s : FloatArray) (o : Nat) (v : V3) : FloatArray := ((s.set! o v.x).set! (o + 1) v.y).set! (o + 2) v.z
@[inline] def rdQ (s : FloatArray) (o : Nat) : Q := ⟨s.get! o, s.get! (o + 1), s.get! (o + 2), s.get! (o + 3)⟩
@[inline] def wrQ (s : FloatArray) (o : Nat) (q : Q) : FloatArray :=
  (((s.set! o q.w).set! (o + 1) q.x).set! (o + 2) q.y).set! (o + 3) q.z
@[inline] def push3 (s : FloatArray) (v : V3) : FloatArray := ((s.push v.x).push v.y).push v.z

/-- The rotation from b to a as a vector: 2 vec(a conj(b)). -/
@[inline] def quatDiff (a b : Q) : V3 :=
  ⟨F_2_0 * (-a.w * b.x + a.x * b.w - a.y * b.z + a.z * b.y),
   F_2_0 * (-a.w * b.y + a.x * b.z + a.y * b.w - a.z * b.x),
   F_2_0 * (-a.w * b.z - a.x * b.y + a.y * b.x + a.z * b.w)⟩

/-- q turned by the small rotation vector v: normalize(q + (v, 0) q / 2). -/
@[inline] def quatAdd (q : Q) (v : V3) : Q :=
  let w := q.w - F_0_5 * (v.x * q.x + v.y * q.y + v.z * q.z)
  let x := q.x + F_0_5 * (v.x * q.w + v.y * q.z - v.z * q.y)
  let y := q.y + F_0_5 * (v.y * q.w + v.z * q.x - v.x * q.z)
  let z := q.z + F_0_5 * (v.z * q.w + v.x * q.y - v.y * q.x)
  let inv := F_1_0 / (w * w + x * x + y * y + z * z).sqrt
  ⟨w * inv, x * inv, y * inv, z * inv⟩

@[specialize] partial def forRange (f : FloatArray → Nat → FloatArray) (i n : Nat) (s : FloatArray) : FloatArray :=
  if i < n then forRange f (i + 1) n (f s i) else s

@[inline] def toIndex (x : Float) : Nat := x.toUInt64.toNat

/-- Start positions; the first four layouts are the MuJoCo guest's, its Z-up (x, y, z) mapped to (x, z, -y). -/
def startPosition (i count layout : Nat) : V3 :=
  let fi := i.toFloat
  let (x, y, z) : Float × Float × Float :=
    match layout with
    | 3 =>
      let c := 16
      (((i % c).toFloat - (c / 2).toFloat) * F_0_5, ((i / c).toFloat - F_4_0) * F_0_5, F_0_1)
    | 2 => ((fi - (count.toFloat - F_1_0) * F_0_5) * F_0_4, F_0_0, F_0_1)
    | 1 =>
      if i + 1 == count then (-F_3_0, F_0_0, F_0_11)
      else
        let c := 12
        let rows := (count + c - 1) / c
        (((i % c).toFloat - (c / 2).toFloat) * F_0_24,
         (((i / c) % c).toFloat - (rows / 2).toFloat) * F_0_24,
         F_0_11 + (i / (c * c)).toFloat * F_0_22)
    | 4 =>
      let c := 32
      let level := i / (c * c)
      let offset := if level % 2 == 1 then F_0_1 else F_0_0
      (((i % c).toFloat - (c / 2).toFloat) * F_0_21 + offset,
       (((i / c) % c).toFloat - (c / 2).toFloat) * F_0_21 + offset,
       F_0_11 + level.toFloat * F_0_21)
    | _ =>
      let c := 4
      (((i % c).toFloat - F_2_0) * F_0_35 + F_0_175, ((i / c).toFloat - F_2_0) * F_0_35 + F_0_175, F_0_25)
  ⟨x, z, -y⟩

structure World where
  s : FloatArray
  count : Nat
  contacts : Nat
  order : Array Nat
  /-- Last step's manifolds, sorted: key * 2^32 + first contact * 16 + contact count. -/
  manifolds : Array Nat
  island : Array Nat
  contactsLastStep : Nat
  forced : Array Bool
  held : Array Bool
  hand : FloatArray -- per cube: position 3, rotation 4
  /-- Solver parameters; a frontier-harness reset can plant a defect in them. -/
  iterations : Nat := ITERATIONS
  margin : Float := MARGIN
  gravity : Float := GRAVITY
  /-- The penalty ramp and floor (Eqs. 16, 19); the harness varies them. -/
  beta : Float := BETA
  penaltyMin : Float := PENALTY_MIN
  /-- Iterate in the Slang kernel (true) or in Lean, the oracle (false). -/
  kernel : Bool := true
  /-- Last step's contact records, 46 floats each as float bytes: they stay float between the kernels. -/
  records : ByteArray := ByteArray.empty

@[inline] def pushQ (s : FloatArray) (q : Q) : FloatArray := (((s.push q.w).push q.x).push q.y).push q.z

def pushBody (s : FloatArray) (p : V3) (q : Q) (mass moment : Float) : FloatArray := Id.run do
  let mut s := push3 s p
  s := pushQ s q
  s := push3 (push3 s V3.zero) V3.zero
  s := push3 s p
  s := pushQ s q
  s := push3 s p
  s := pushQ s q
  s := push3 s V3.zero
  return (s.push mass).push moment

def SPLITMIX_GAMMA : UInt64 := 0x9E3779B97F4A7C15
def SPLITMIX_M1 : UInt64 := 0xBF58476D1CE4E5B9
def SPLITMIX_M2 : UInt64 := 0x94D049BB133111EB
def F_YAW_UNIT : Float := 0.000017453292519943296 -- one millidegree in radians
def F_MICROMETRE : Float := 0.000001

/-- splitmix64; the frontier harness's seed jitter, the same integers in every guest. -/
@[inline] def splitmix (x : UInt64) : UInt64 :=
  let z := x + SPLITMIX_GAMMA
  let z := (z ^^^ (z >>> 30)) * SPLITMIX_M1
  let z := (z ^^^ (z >>> 27)) * SPLITMIX_M2
  z ^^^ (z >>> 31)

/-- Seed jitter of cube i: x and z within 2 mm, yaw within 5 degrees. Seed 0 is no jitter. -/
def jitter (seed i : Nat) : V3 × Q :=
  if seed == 0 then (V3.zero, ⟨F_1_0, F_0_0, F_0_0, F_0_0⟩)
  else
    let r := splitmix (seed.toUInt64 * 1000003 + i.toUInt64)
    let dx := ((r % 4001).toNat.toFloat - F_2000_0) * F_MICROMETRE
    let dz := (((r >>> 16) % 4001).toNat.toFloat - F_2000_0) * F_MICROMETRE
    let yaw := (((r >>> 32) % 10001).toNat.toFloat - F_5000_0) * F_YAW_UNIT
    (⟨dx, F_0_0, dz⟩, ⟨(yaw * F_0_5).cos, F_0_0, (yaw * F_0_5).sin, F_0_0⟩)

/-- Layouts 5 (a tower) and 6 (a cube block) for the frontier harness: 2 cm vertical gaps, so a frozen solver fails. -/
def harnessPosition (i count layout : Nat) : V3 :=
  if layout == 5 then ⟨F_0_0, F_0_12 + i.toFloat * F_0_22, F_0_0⟩
  else
    let side := (List.range 33).foldl (fun a k => if k * k * k <= count then k else a) 1
    let x := i % side
    let z := (i / side) % side
    let y := i / (side * side)
    ⟨(x.toFloat - (side - 1).toFloat * F_0_5) * F_0_201, F_0_12 + y.toFloat * F_0_22,
     (z.toFloat - (side - 1).toFloat * F_0_5) * F_0_201⟩

/-- Defects the harness plants to check that its lanes catch them: 1 no solver iterations, 2 a 3 cm margin,
    3 gravity upward. -/
def reset (count layout : Nat) (seed : Nat := 0) (defect : Nat := 0) (kernel : Bool := true) : World := Id.run do
  let count := max 1 (min 16384 count)
  let mut s := FloatArray.emptyWithCapacity ((count + 1) * BS + count * 8 * CS)
  for i in [0:count] do
    let base := if layout == 5 || layout == 6 then harnessPosition i count layout else startPosition i count layout
    let (d, q) := jitter seed i
    s := pushBody s (base + d) q MASS MOMENT
  s := pushBody s ⟨F_0_0, -F_0_1, F_0_0⟩ ⟨F_1_0, F_0_0, F_0_0, F_0_0⟩ F_0_0 F_0_0
  let iterations := if defect == 1 then 0 else ITERATIONS
  let margin := if defect == 2 then F_0_03 else MARGIN
  let gravity := if defect == 3 then -GRAVITY else GRAVITY
  let world : World := World.mk s count 0 (Array.range count) Array.empty (Array.range count) 0
    (Array.replicate count false) (Array.replicate count false) (FloatArray.mk (Array.replicate (count * 7) F_0_0))
    iterations margin gravity BETA PENALTY_MIN kernel ByteArray.empty
  return world

/-! ## Contacts -/

/-- Giles' orthonormal basis: the normal, then two tangents. -/
@[inline] def tangents (n : V3) : V3 × V3 :=
  let t : V3 := if n.x.abs > n.z.abs then ⟨-n.y, n.x, F_0_0⟩ else ⟨F_0_0, -n.z, n.y⟩
  let t := t * (F_1_0 / (t.dot t).sqrt)
  (t, n.cross t)

/-- Queues one contact between bodies a and b at world points xA (on a) and xB (on b), normal nab from a to b, with
    the range of last step's contacts of its manifold to match; the contact kernel (slang/AvbdSlang/Contacts.lean)
    turns each request into its record: anchors, warm start, basis, C0 and Jacobians. -/
@[extern "cube_push_request"] opaque pushRequest (s : FloatArray) (a b : @& Nat) (nx ny nz ax ay az bx by_ bz : Float)
  (oldFirst oldCount : @& Nat) : FloatArray

def pushContact (_margin _penaltyMin : Float) (_old : FloatArray) (_oldBase oldFirst oldCount : Nat) (s : FloatArray)
    (a b : Nat) (nab xA xB : V3) : FloatArray :=
  pushRequest s a b nab.x nab.y nab.z xA.x xA.y xA.z xB.x xB.y xB.z oldFirst oldCount

def REQUEST : Nat := 13

@[extern "cube_float_prefix"] opaque floatPrefix (s : @& FloatArray) (n capacity : USize) : FloatArray

@[extern "cube_build_contacts"] opaque buildContacts (s : @& FloatArray) (old : @& ByteArray)
  (count oldContacts requests : USize) (params : @& FloatArray) : ByteArray

/-- The records as doubles after the body state, for the oracle, and back. -/
@[extern "cube_append_records"] opaque appendRecords (s : FloatArray) (records : @& ByteArray) : FloatArray
@[extern "cube_records_of"] opaque recordsOf (s : @& FloatArray) (start n : USize) : ByteArray

def contactParams (margin penaltyMin : Float) : FloatArray :=
  ⟨#[margin, penaltyMin, PENALTY_MAX, ALPHA, GAMMA, FRICTION, F_2_5em5]⟩

/-- A manifold's sorted entry: key in the high bits, first contact and count below. Built in UInt64, since a Nat
    shift by 32 goes through GMP. -/
@[inline] def manifoldEntry (key first added : Nat) : Nat :=
  ((key.toUInt64 <<< 32) + (first.toUInt64 <<< 4) + added.toUInt64).toNat

/-- Binary search of last step's manifolds for key; returns its packed entry, or 0 (which unpacks to (0, 0)) when
    absent, so the search allocates no pair. -/
partial def findManifold (manifolds : Array Nat) (key : Nat) (lo hi : Nat) : Nat :=
  if lo >= hi then 0
  else
    let mid := (lo + hi) / 2
    let e := manifolds[mid]!
    let k := e >>> 32
    if k == key then e
    else if k < key then findManifold manifolds key (mid + 1) hi
    else findManifold manifolds key lo mid

structure Gen where
  s : FloatArray
  manifolds : Array Nat
  contacts : Nat
  /-- Island union-find parents, carried here so the sweep returns one object rather than a pair. -/
  parent : Array Nat

/-- Corner k of the cube in its own frame, one axis: + for bit 0 of the axis's digit, − for 1. -/
@[inline] def cornerAxis (bit : Bool) : Float := if bit then -HALF else HALF

/-- Corners k.. of cube i below the margin, at most four, queued as floor requests. Recursion with scalar arguments
    rather than a `for` over mutable state, which boxes that state every pass. -/
partial def floorCorners (margin : Float) (floor i : Nat) (px py pz qw qx qy qz : Float) (oldFirst oldCount k : Nat)
    (s : FloatArray) (added : Nat) : FloatArray :=
  if k >= 8 then s else
  let vx := cornerAxis (k % 2 != 0)
  let vy := cornerAxis ((k / 2) % 2 != 0)
  let vz := cornerAxis (k / 4 != 0)
  let tx := (qy * vz - qz * vy) * F_2_0
  let ty := (qz * vx - qx * vz) * F_2_0
  let tz := (qx * vy - qy * vx) * F_2_0
  let cx := px + ((vx + tx * qw) + (qy * tz - qz * ty))
  let cy := py + ((vy + ty * qw) + (qz * tx - qx * tz))
  let cz := pz + ((vz + tz * qw) + (qx * ty - qy * tx))
  if cy < margin && added < 4 then
    floorCorners margin floor i px py pz qw qx qy qz oldFirst oldCount (k + 1)
      (pushRequest s floor i F_0_0 F_1_0 F_0_0 cx F_0_0 cz cx cy cz oldFirst oldCount) (added + 1)
  else floorCorners margin floor i px py pz qw qx qy qz oldFirst oldCount (k + 1) s added

/-- Contacts of cube i with the floor plane y = 0: its corners below the margin, at most four. Scalar locals only, so the
    corner loop allocates nothing; the rotation keeps `rotate`'s order of operations. -/
def floorContacts (w : World) (g : Gen) (i : Nat) : Gen := Id.run do
  let ⟨s0, manifolds0, contacts0, parent0⟩ := g
  let ob := i * BS
  let px := s0.get! ob
  let py := s0.get! (ob + 1)
  let pz := s0.get! (ob + 2)
  if py - BOUND >= w.margin then return ⟨s0, manifolds0, contacts0, parent0⟩
  let qw := s0.get! (ob + 3)
  let qx := s0.get! (ob + 4)
  let qy := s0.get! (ob + 5)
  let qz := s0.get! (ob + 6)
  let floor := w.count
  -- Floor manifolds key below every pair, so the floor pass (in body order) appends them already sorted.
  let key := i
  let found := findManifold w.manifolds key 0 w.manifolds.size
  let oldFirst := (found >>> 4) % 268435456
  let oldCount := found % 16
  let first := contacts0
  let n0 := s0.size
  let s := floorCorners w.margin floor i px py pz qw qx qy qz oldFirst oldCount 0 s0 0
  let added := (s.size - n0) / REQUEST
  let manifolds := if added == 0 then manifolds0 else manifolds0.push (manifoldEntry key first added)
  return ⟨s, manifolds, contacts0 + added, parent0⟩

/-- Clip a polygon of (u, v, depth) points to u * sign <= HALF on component k (0 = u, 1 = v). -/
def clip (poly : Array V3) (k : Nat) (sign : Float) : Array V3 := Id.run do
  let n := poly.size
  if n == 0 then return poly
  let mut out : Array V3 := Array.emptyWithCapacity 8
  for i in [0:n] do
    let a := poly[i]!
    let b := poly[(i + 1) % n]!
    let da := (if k == 0 then a.x else a.y) * sign - HALF
    let db := (if k == 0 then b.x else b.y) * sign - HALF
    if da <= F_0_0 then out := out.push a
    if (da < F_0_0 && db > F_0_0) || (da > F_0_0 && db < F_0_0) then
      let t := da / (da - db)
      out := out.push (a + (b - a) * t)
  return out

/-- Separating-axis test and manifold between cubes a < b. -/
def cubeContacts (w : World) (g : Gen) (a b : Nat) : Gen := Id.run do
  let ⟨s0, manifolds0, contacts0, parent0⟩ := g
  let oa := a * BS
  let ob := b * BS
  -- The bounding-sphere rejection in scalars, so a pair that cannot touch allocates nothing.
  let dx := s0.get! ob - s0.get! oa
  let dy := s0.get! (ob + 1) - s0.get! (oa + 1)
  let dz := s0.get! (ob + 2) - s0.get! (oa + 2)
  if dx * dx + dy * dy + dz * dz > (F_2_0 * BOUND + w.margin) * (F_2_0 * BOUND + w.margin) then
    return ⟨s0, manifolds0, contacts0, parent0⟩
  let ca := rd3 s0 oa
  let cb := rd3 s0 ob
  let d := cb - ca
  let qa := rdQ s0 (oa + 3)
  let qb := rdQ s0 (ob + 3)
  let ax := #[axis qa 0, axis qa 1, axis qa 2]
  let bx := #[axis qb 0, axis qb 1, axis qb 2]
  -- Face axes of a, then of b.
  let mut faceSep := -F_1_0e30
  let mut faceAxis := 0 -- 0..2 a, 3..5 b
  for i in [0:3] do
    let n := ax[i]!
    let sep := (d.dot n).abs - HALF - HALF * ((n.dot bx[0]!).abs + (n.dot bx[1]!).abs + (n.dot bx[2]!).abs)
    if sep > faceSep then
      faceSep := sep
      faceAxis := i
  for i in [0:3] do
    let n := bx[i]!
    let sep := (d.dot n).abs - HALF - HALF * ((n.dot ax[0]!).abs + (n.dot ax[1]!).abs + (n.dot ax[2]!).abs)
    if sep > faceSep + F_0_0005 then
      faceSep := sep
      faceAxis := 3 + i
  if faceSep > w.margin then return ⟨s0, manifolds0, contacts0, parent0⟩
  let mut edgeSep := -F_1_0e30
  let mut edgeI := 0
  let mut edgeJ := 0
  let mut edgeN : V3 := V3.zero
  for i in [0:3] do
    for j in [0:3] do
      let l := ax[i]!.cross bx[j]!
      let len2 := l.dot l
      if len2 > F_1_0em6 then
        let n := l * (F_1_0 / len2.sqrt)
        let sep := (d.dot n).abs - HALF * ((n.dot ax[0]!).abs + (n.dot ax[1]!).abs + (n.dot ax[2]!).abs)
          - HALF * ((n.dot bx[0]!).abs + (n.dot bx[1]!).abs + (n.dot bx[2]!).abs)
        if sep > edgeSep then
          edgeSep := sep
          edgeI := i
          edgeJ := j
          edgeN := n
  if edgeSep > w.margin then return ⟨s0, manifolds0, contacts0, parent0⟩
  let key := (a + 1) * (w.count + 1) + b
  let found := findManifold w.manifolds key 0 w.manifolds.size
  let oldFirst := (found >>> 4) % 268435456
  let oldCount := found % 16
  let oldBase := (w.count + 1) * BS
  let first := contacts0
  let mut s := s0
  let mut added := 0
  if edgeSep > faceSep + F_0_01 then
    -- Edge against edge: one point between the two closest edges.
    let n := if d.dot edgeN < F_0_0 then -edgeN else edgeN
    let mut pa := ca
    let mut pb := cb
    for k in [0:3] do
      if k != edgeI then
        let e := ax[k]!
        pa := pa + e * (if e.dot n > F_0_0 then HALF else -HALF)
      if k != edgeJ then
        let e := bx[k]!
        pb := pb + e * (if e.dot n > F_0_0 then -HALF else HALF)
    let ua := ax[edgeI]!
    let ub := bx[edgeJ]!
    let r := pa - pb
    let e := ua.dot ub
    let f := ub.dot r
    let c := ua.dot r
    let den := F_1_0 - e * e
    let sa := if den > F_1_0em9 then (e * f - c) / den else F_0_0
    let sa := max (-HALF) (min HALF sa)
    let sb := max (-HALF) (min HALF (e * sa + f))
    let xa := pa + ua * sa
    let xb := pb + ub * sb
    s := pushContact w.margin w.penaltyMin w.s oldBase oldFirst oldCount s a b n xa xb
    added := 1
  else
    -- Face against face: clip the incident face to the reference face.
    let refIsA := faceAxis < 3
    let k := faceAxis % 3
    let rx := if refIsA then ax else bx
    let ix := if refIsA then bx else ax
    let cRef := if refIsA then ca else cb
    let cInc := if refIsA then cb else ca
    let toInc := cInc - cRef
    let n := if toInc.dot rx[k]! < F_0_0 then -rx[k]! else rx[k]! -- out of the reference face
    let mut best := 0
    let mut bestDot := F_0_0
    for i in [0:3] do
      let v := (ix[i]!.dot n).abs
      if v > bestDot then
        bestDot := v
        best := i
    let fn := if ix[best]!.dot n > F_0_0 then -ix[best]! else ix[best]!
    let fc := cInc + fn * HALF
    let u := ix[(best + 1) % 3]!
    let v := ix[(best + 2) % 3]!
    let r1 := rx[(k + 1) % 3]!
    let r2 := rx[(k + 2) % 3]!
    let rc := cRef + n * HALF
    let toFace (p : V3) : V3 := let q := p - rc; ⟨q.dot r1, q.dot r2, q.dot n⟩
    let poly := #[toFace (fc + u * HALF + v * HALF), toFace (fc - u * HALF + v * HALF),
      toFace (fc - u * HALF - v * HALF), toFace (fc + u * HALF - v * HALF)]
    let poly := clip (clip (clip (clip poly 0 F_1_0) 0 (-F_1_0)) 1 F_1_0) 1 (-F_1_0)
    -- Keep the points within the margin, then at most four: the extremes along u + v and u - v.
    let mut kept : Array V3 := #[]
    for p in poly do
      if p.z < w.margin then kept := kept.push p
    if kept.size > 4 then
      let mut pick : Array Nat := #[]
      for dir in [0:4] do
        let mut bi := 0
        let mut bv := -F_1_0e30
        for i in [0:kept.size] do
          let p := kept[i]!
          let val := match dir with
            | 0 => p.x + p.y
            | 1 => -(p.x + p.y)
            | 2 => p.x - p.y
            | _ => p.y - p.x
          if val > bv then
            bv := val
            bi := i
        if !pick.contains bi then pick := pick.push bi
      kept := pick.map (fun i => kept[i]!)
    -- Normal from a to b.
    let nab := if refIsA then n else -n
    for p in kept do
      let onReference := rc + r1 * p.x + r2 * p.y
      let onIncident := onReference + n * p.z
      s := if refIsA then pushContact w.margin w.penaltyMin w.s oldBase oldFirst oldCount s a b nab onReference onIncident
        else pushContact w.margin w.penaltyMin w.s oldBase oldFirst oldCount s a b nab onIncident onReference
      added := added + 1
  let manifolds := if added == 0 then manifolds0 else manifolds0.push (manifoldEntry key first added)
  return ⟨s, manifolds, contacts0 + added, parent0⟩

/-! ## Solver -/

/-- The 6x6 system of one body: lower triangles of the linear and angular blocks, the full angular-by-linear
    block, and the right-hand sides. -/
structure System where
  l00 : Float
  l10 : Float
  l11 : Float
  l20 : Float
  l21 : Float
  l22 : Float
  a00 : Float
  a10 : Float
  a11 : Float
  a20 : Float
  a21 : Float
  a22 : Float
  c00 : Float
  c01 : Float
  c02 : Float
  c10 : Float
  c11 : Float
  c12 : Float
  c20 : Float
  c21 : Float
  c22 : Float
  bl : V3
  ba : V3

/-- Stamps one constraint row (linear Jacobian jl, angular ja, stiffness k, force f) into the system. -/
@[inline] def System.stamp (m : System) (jl ja : V3) (k f : Float) : System :=
  { l00 := m.l00 + k * jl.x * jl.x, l10 := m.l10 + k * jl.y * jl.x, l11 := m.l11 + k * jl.y * jl.y
    l20 := m.l20 + k * jl.z * jl.x, l21 := m.l21 + k * jl.z * jl.y, l22 := m.l22 + k * jl.z * jl.z
    a00 := m.a00 + k * ja.x * ja.x, a10 := m.a10 + k * ja.y * ja.x, a11 := m.a11 + k * ja.y * ja.y
    a20 := m.a20 + k * ja.z * ja.x, a21 := m.a21 + k * ja.z * ja.y, a22 := m.a22 + k * ja.z * ja.z
    c00 := m.c00 + k * ja.x * jl.x, c01 := m.c01 + k * ja.x * jl.y, c02 := m.c02 + k * ja.x * jl.z
    c10 := m.c10 + k * ja.y * jl.x, c11 := m.c11 + k * ja.y * jl.y, c12 := m.c12 + k * ja.y * jl.z
    c20 := m.c20 + k * ja.z * jl.x, c21 := m.c21 + k * ja.z * jl.y, c22 := m.c22 + k * ja.z * jl.z
    bl := m.bl + jl * f, ba := m.ba + ja * f }

/-- LDL^T solve of the 6x6 SPD system for (x_lin, x_ang) with right-hand side (bl, ba), as the demo does. -/
@[inline] def System.solve (m : System) (bl ba : V3) : V3 × V3 :=
  let A11 := m.l00
  let A21 := m.l10
  let A22 := m.l11
  let A31 := m.l20
  let A32 := m.l21
  let A33 := m.l22
  let A41 := m.c00
  let A42 := m.c01
  let A43 := m.c02
  let A44 := m.a00
  let A51 := m.c10
  let A52 := m.c11
  let A53 := m.c12
  let A54 := m.a10
  let A55 := m.a11
  let A61 := m.c20
  let A62 := m.c21
  let A63 := m.c22
  let A64 := m.a20
  let A65 := m.a21
  let A66 := m.a22
  let L21 := A21 / A11
  let L31 := A31 / A11
  let L41 := A41 / A11
  let L51 := A51 / A11
  let L61 := A61 / A11
  let D1 := A11
  let D2 := A22 - L21 * L21 * D1
  let L32 := (A32 - L21 * L31 * D1) / D2
  let L42 := (A42 - L21 * L41 * D1) / D2
  let L52 := (A52 - L21 * L51 * D1) / D2
  let L62 := (A62 - L21 * L61 * D1) / D2
  let D3 := A33 - (L31 * L31 * D1 + L32 * L32 * D2)
  let L43 := (A43 - L31 * L41 * D1 - L32 * L42 * D2) / D3
  let L53 := (A53 - L31 * L51 * D1 - L32 * L52 * D2) / D3
  let L63 := (A63 - L31 * L61 * D1 - L32 * L62 * D2) / D3
  let D4 := A44 - (L41 * L41 * D1 + L42 * L42 * D2 + L43 * L43 * D3)
  let L54 := (A54 - L41 * L51 * D1 - L42 * L52 * D2 - L43 * L53 * D3) / D4
  let L64 := (A64 - L41 * L61 * D1 - L42 * L62 * D2 - L43 * L63 * D3) / D4
  let D5 := A55 - (L51 * L51 * D1 + L52 * L52 * D2 + L53 * L53 * D3 + L54 * L54 * D4)
  let L65 := (A65 - L51 * L61 * D1 - L52 * L62 * D2 - L53 * L63 * D3 - L54 * L64 * D4) / D5
  let D6 := A66 - (L61 * L61 * D1 + L62 * L62 * D2 + L63 * L63 * D3 + L64 * L64 * D4 + L65 * L65 * D5)
  let y1 := bl.x
  let y2 := bl.y - L21 * y1
  let y3 := bl.z - L31 * y1 - L32 * y2
  let y4 := ba.x - L41 * y1 - L42 * y2 - L43 * y3
  let y5 := ba.y - L51 * y1 - L52 * y2 - L53 * y3 - L54 * y4
  let y6 := ba.z - L61 * y1 - L62 * y2 - L63 * y3 - L64 * y4 - L65 * y5
  let z1 := y1 / D1
  let z2 := y2 / D2
  let z3 := y3 / D3
  let z4 := y4 / D4
  let z5 := y5 / D5
  let z6 := y6 / D6
  let xa2 := z6
  let xa1 := z5 - L65 * xa2
  let xa0 := z4 - L54 * xa1 - L64 * xa2
  let xl2 := z3 - L43 * xa0 - L53 * xa1 - L63 * xa2
  let xl1 := z2 - L32 * xl2 - L42 * xa0 - L52 * xa1 - L62 * xa2
  let xl0 := z1 - L21 * xl1 - L31 * xl2 - L41 * xa0 - L51 * xa1 - L61 * xa2
  (⟨xl0, xl1, xl2⟩, ⟨xa0, xa1, xa2⟩)

/-- One contact's world anchors, constraint value C (Taylor-expanded about the step start, Sec. 4) and clamped
    force F. Returns (rA world, rB world, C, F, friction scale, friction bound). -/
@[inline] def evaluate (s : FloatArray) (o oa ob : Nat) : V3 × V3 × Float × Float :=
  let n := rd3 s (o + 2)
  let t1 := rd3 s (o + 5)
  let t2 := rd3 s (o + 8)
  let dla := rd3 s oa - rd3 s (oa + 13)
  let dlb := rd3 s ob - rd3 s (ob + 13)
  let daa := quatDiff (rdQ s (oa + 3)) (rdQ s (oa + 16))
  let dab := quatDiff (rdQ s (ob + 3)) (rdQ s (ob + 16))
  let c0 := rd3 s (o + 17)
  let row (j : V3) (jA jB : Nat) (c0 : Float) : Float :=
    c0 * (F_1_0 - ALPHA) + j.dot dla + (rd3 s (o + jA)).dot daa - j.dot dlb - (rd3 s (o + jB)).dot dab
  let c : V3 := ⟨row n 28 37 c0.x, row t1 31 40 c0.y, row t2 34 43 c0.z⟩
  let k := rd3 s (o + 20)
  let l := rd3 s (o + 23)
  let fn := min (k.x * c.x + l.x) F_0_0
  let f1 := k.y * c.y + l.y
  let f2 := k.z * c.z + l.z
  let bound := fn.abs * s.get! (o + 27)
  let scale := (f1 * f1 + f2 * f2).sqrt
  let (f1, f2) := if scale > bound && scale > F_0_0 then (f1 * (bound / scale), f2 * (bound / scale)) else (f1, f2)
  (c, ⟨fn, f1, f2⟩, scale, bound)

/-- Stamps the contacts of body i (the slice [first, last) of the body-to-contact list) into its system. -/
partial def gather (s : FloatArray) (base i : Nat) (list : Array Nat) (k last : Nat) (m : System) : System :=
  if k >= last then m
  else
    let c := list[k]!
    let o := base + c * CS
    let a := toIndex (s.get! o)
    let b := toIndex (s.get! (o + 1))
    let (_, f, _, _) := evaluate s o (a * BS) (b * BS)
    let n := rd3 s (o + 2)
    let t1 := rd3 s (o + 5)
    let t2 := rd3 s (o + 8)
    let pen := rd3 s (o + 20)
    let m := if a == i then
        ((m.stamp n (rd3 s (o + 28)) pen.x f.x).stamp t1 (rd3 s (o + 31)) pen.y f.y).stamp t2 (rd3 s (o + 34)) pen.z f.z
      else
        ((m.stamp (-n) (-rd3 s (o + 37)) pen.x f.x).stamp (-t1) (-rd3 s (o + 40)) pen.y f.y).stamp (-t2) (-rd3 s (o + 43)) pen.z f.z
    gather s base i list (k + 1) last m

/-- The primal update of body i (Eqs. 4-6). -/
def primal (base : Nat) (offsets list : Array Nat) (s : FloatArray) (i : Nat) : FloatArray :=
  let o := i * BS
  let mass := s.get! (o + 30)
  let moment := s.get! (o + 31)
  let inverseH2 := F_1_0 / (DT * DT)
  let ml := mass * inverseH2
  let ma := moment * inverseH2
  let q := rdQ s (o + 3)
  let m : System := ⟨ml, F_0_0, ml, F_0_0, F_0_0, ml, ma, F_0_0, ma, F_0_0, F_0_0, ma, F_0_0, F_0_0, F_0_0, F_0_0, F_0_0, F_0_0, F_0_0, F_0_0, F_0_0,
    (rd3 s o - rd3 s (o + 20)) * ml, quatDiff q (rdQ s (o + 23)) * ma⟩
  let m := gather s base i list offsets[i]! offsets[i + 1]! m
  let (dl, da) := m.solve (-m.bl) (-m.ba)
  wrQ (wr3 s o (rd3 s o + dl)) (o + 3) (quatAdd q da)

def F_WIRE_QUANTUM : Float := 0.000001

/-- Whether any body moved a wire quantum between two states: its centre, or a corner turned by its rotation. -/
def movedAQuantum (a b : FloatArray) (count : Nat) : Bool := Id.run do
  for i in [0:count] do
    let o := i * BS
    let d := rd3 b o - rd3 a o
    let r := quatDiff (rdQ b (o + 3)) (rdQ a (o + 3)) * BOUND
    if d.dot d >= F_WIRE_QUANTUM * F_WIRE_QUANTUM || r.dot r >= F_WIRE_QUANTUM * F_WIRE_QUANTUM then return true
  return false

/-- The dual update of one contact (Eqs. 11, 16). -/
def dual (beta : Float) (base : Nat) (s : FloatArray) (c : Nat) : FloatArray :=
  let o := base + c * CS
  let a := toIndex (s.get! o)
  let b := toIndex (s.get! (o + 1))
  let (cv, f, scale, bound) := evaluate s o (a * BS) (b * BS)
  let s := wr3 s (o + 23) f
  let k := rd3 s (o + 20)
  let s := if f.x < F_0_0 then s.set! (o + 20) (min (k.x + beta * cv.x.abs) PENALTY_MAX) else s
  if scale <= bound then
    let s := (s.set! (o + 21) (min (k.y + beta * cv.y.abs) PENALTY_MAX)).set! (o + 22) (min (k.z + beta * cv.z.abs) PENALTY_MAX)
    s.set! (o + 26) (if (cv.y * cv.y + cv.z * cv.z).sqrt < STICK_THRESHOLD then F_1_0 else F_0_0)
  else s

/-- Inertial targets and the adaptive warm start of body i (Eq. 2, and the VBD warm start). -/
def beginStep (gravity : Float) (s : FloatArray) (i : Nat) : FloatArray :=
  let o := i * BS
  let p := rd3 s o
  let q := rdQ s (o + 3)
  let v := rd3 s (o + 7)
  let w := rd3 s (o + 10)
  let accel := (v.y - s.get! (o + 28)) / DT
  let weight := max F_0_0 (min F_1_0 (-accel / gravity.abs))
  let weight := if weight == weight then weight else F_0_0
  let g : V3 := ⟨F_0_0, gravity, F_0_0⟩
  let s := wr3 s (o + 20) (p + v * DT + g * (DT * DT))
  let s := wrQ s (o + 23) (quatAdd q (w * DT))
  let s := wrQ (wr3 s (o + 13) p) (o + 16) q
  wrQ (wr3 s o (p + v * DT + g * (weight * DT * DT))) (o + 3) (quatAdd q (w * DT))

/-- Velocities from the positions (BDF1). -/
def endStep (s : FloatArray) (i : Nat) : FloatArray :=
  let o := i * BS
  let s := wr3 s (o + 27) (rd3 s (o + 7))
  let s := wr3 s (o + 7) ((rd3 s o - rd3 s (o + 13)) * (F_1_0 / DT))
  wr3 s (o + 10) (quatDiff (rdQ s (o + 3)) (rdQ s (o + 16)) * (F_1_0 / DT))

/-- Insertion sort of the manifold entries: the floor ones arrive sorted, so only pair entries move. -/
partial def insertEntry (a : Array Nat) (e : Nat) (j : Nat) : Array Nat :=
  if j > 0 && a[j - 1]! > e then insertEntry (a.set! j a[j - 1]!) e (j - 1) else a.set! j e

def sortManifolds (m : Array Nat) : Array Nat := Id.run do
  let mut m := m
  for i in [1:m.size] do
    m := insertEntry m m[i]! i
  return m

/-- Insertion step: shifts the entries above slot j whose x exceeds the key's right, then places the key. A recursive
    function rather than a `while`, which would box its captured locals every pass. -/
partial def insertAt (s : FloatArray) (key : Nat) (x : Float) (order : Array Nat) (j : Nat) : Array Nat :=
  if j > 0 && s.get! (order[j - 1]! * BS) > x then insertAt s key x (order.set! j order[j - 1]!) (j - 1)
  else order.set! j key

/-- Insertion sort of the cube order by x; nearly sorted from the last step, so close to linear. -/
def sortOrder (s : FloatArray) (order : Array Nat) : Array Nat := Id.run do
  let mut order := order
  for i in [1:order.size] do
    let key := order[i]!
    order := insertAt s key (s.get! (key * BS)) order i
  return order

partial def unionFind (parent : Array Nat) (i : Nat) : Nat :=
  let p := parent[i]!
  if p == i then i else unionFind parent p

def unite (parent : Array Nat) (a b : Nat) : Array Nat :=
  let ra := unionFind parent a
  let rb := unionFind parent b
  if ra < rb then parent.set! rb ra else if rb < ra then parent.set! ra rb else parent

def ISLAND_REACH : Float := 2.0 * (0.1 + 0.06)

/-- The Slang kernel (slang/AvbdSlang/Solve.lean, compiled by slangc): the same iterations on float deltas. -/
@[extern "cube_avbd_solve"] opaque avbdSolve (s : FloatArray) (records : ByteArray) (count contacts iterations : USize)
  (params : @& FloatArray) : FloatArray × ByteArray

def kernelParams (beta gravity : Float) : FloatArray :=
  ⟨#[DT, ALPHA, beta, PENALTY_MAX, STICK_THRESHOLD, F_WIRE_QUANTUM, BOUND, gravity]⟩

/-- The sweep from body a over the bodies after it in x order, while they lie within window along x: joins islands
    and queues cube-cube contacts. Scalar locals and recursion only, so a pass allocates nothing. -/
partial def sweep (w : World) (order : Array Nat) (count : Nat) (reach window : Float) (a ib : Nat) (g : Gen)
    : Gen :=
  if ib >= count then g else
  let b := order[ib]!
  let oa := a * BS
  let ob := b * BS
  let xa := g.s.get! oa
  if !(g.s.get! ob - xa < window) then g else
  let dx := g.s.get! ob - xa
  let dy := g.s.get! (ob + 1) - g.s.get! (oa + 1)
  let dz := g.s.get! (ob + 2) - g.s.get! (oa + 2)
  let g := if dx.abs < ISLAND_REACH && dy.abs < ISLAND_REACH && dz.abs < ISLAND_REACH then
      let ⟨gs, gm, gc, gp⟩ := g
      ⟨gs, gm, gc, unite gp a b⟩
    else g
  -- cubeContacts' bounding-sphere rejection, here so a far pair costs no call (the swapped difference only flips
  -- sign, so the squares are the same).
  let near := dx * dx + dy * dy + dz * dz <= (F_2_0 * BOUND + w.margin) * (F_2_0 * BOUND + w.margin)
  let g := if dx.abs < reach && near then (if a < b then cubeContacts w g a b else cubeContacts w g b a) else g
  sweep w order count reach window a (ib + 1) g

def step (w : World) : World := Id.run do
  let count := w.count
  let bodyEnd := (count + 1) * BS
  -- The new state: the body region, then this step's contacts.
  -- Room for last step's request count twice over, so the pushes below rarely regrow it.
  let ns := floatPrefix w.s bodyEnd.toUSize (bodyEnd + (2 * w.contacts + 8) * REQUEST).toUSize
  let order := sortOrder ns w.order
  let old := w
  let mut g : Gen := ⟨ns, Array.emptyWithCapacity (count * 2), 0, Array.range count⟩
  for i in [0:count] do
    g := floorContacts old g i
  let reach := F_2_0 * BOUND + w.margin
  for ia in [0:count] do
    g := sweep old order count reach (max reach ISLAND_REACH) order[ia]! (ia + 1) g
  let parent := g.parent
  let island := (Array.range count).map (fun i => unionFind parent i)
  let contacts := g.contacts
  let manifolds := sortManifolds g.manifolds
  let records := buildContacts g.s w.records count.toUSize w.contacts.toUSize contacts.toUSize
    (contactParams w.margin w.penaltyMin)
  -- Jolt stops iterating once an iteration applies no impulse; here once no body moved a wire quantum (1 um).
  if w.kernel then
    -- The kernel runs the step's start and end itself; the request tail after the bodies is left for the next copy.
    let (s, records) := avbdSolve g.s records count.toUSize contacts.toUSize w.iterations.toUSize
      (kernelParams w.beta w.gravity)
    return { w with s, records, contacts, order, manifolds, island, contactsLastStep := contacts }
  -- The oracle: the same iterations in Lean, on the records widened to doubles after the bodies.
  let mut s := appendRecords (floatPrefix g.s bodyEnd.toUSize bodyEnd.toUSize) records
  s := forRange (beginStep w.gravity) 0 count s
  -- Body-to-contact lists (Cloth.Avbd.AdjacencyKwise's CSR with K = 2); the kernel builds its own.
  let mut counts := Array.replicate (count + 2) 0
  for c in [0:contacts] do
    let o := bodyEnd + c * CS
    counts := counts.modify (toIndex (s.get! o)) (· + 1)
    counts := counts.modify (toIndex (s.get! (o + 1))) (· + 1)
  let mut offsets := Array.replicate (count + 2) 0
  for i in [0:count + 1] do
    offsets := offsets.set! (i + 1) (offsets[i]! + counts[i]!)
  let mut cursor := offsets
  let mut list := Array.replicate (offsets[count + 1]!) 0
  for c in [0:contacts] do
    let o := bodyEnd + c * CS
    let a := toIndex (s.get! o)
    let b := toIndex (s.get! (o + 1))
    list := list.set! cursor[a]! c
    cursor := cursor.modify a (· + 1)
    list := list.set! cursor[b]! c
    cursor := cursor.modify b (· + 1)
  for _ in [0:w.iterations] do
    let before := s
    s := forRange (primal bodyEnd offsets list) 0 count s
    s := forRange (dual w.beta bodyEnd) 0 contacts s
    if !movedAQuantum before s count then break
  s := forRange endStep 0 count s
  let records := recordsOf s bodyEnd.toUSize (contacts * CS).toUSize
  return { w with s := floatPrefix s bodyEnd.toUSize bodyEnd.toUSize, records, contacts, order, manifolds, island, contactsLastStep := contacts }

/-! ## Ops and output -/

@[inline] def mix (hash bits : UInt64) : UInt64 :=
  let h := (hash ^^^ bits) * 0x100000001b3
  h ^^^ (h >>> 29)

@[extern "cube_digest"] opaque digestState (s : @& FloatArray) (count stride : USize) : UInt64

def digest (w : World) : UInt64 := digestState w.s w.count.toUSize BS.toUSize

def HOLD_MAX_SPEED : Float := 6.0
def HOLD_MAX_ANGULAR_SPEED : Float := 12.0

/-- Velocity-limited tracking toward the hand, so a held cube pushed into another resolves through contacts. -/
def driveHeld (w : World) (i : Nat) : FloatArray :=
  let o := i * BS
  let s := w.s
  let p := rd3 s o
  let hp := rd3 w.hand (i * 7)
  let lin : V3 := (hp - p) * (F_1_0 / DT)
  let speed := (lin.dot lin).sqrt
  let lin : V3 := if speed > HOLD_MAX_SPEED then lin * (HOLD_MAX_SPEED / speed) else lin
  let q := rdQ s (o + 3)
  let t : Q := rdQ w.hand (i * 7 + 3)
  -- e = t * conj(q), the turn from the body to the hand in world axes.
  let bw := q.w
  let bx := -q.x
  let by_ := -q.y
  let bz := -q.z
  let ew := t.w * bw - t.x * bx - t.y * by_ - t.z * bz
  let ex := t.w * bx + t.x * bw + t.y * bz - t.z * by_
  let ey := t.w * by_ - t.x * bz + t.y * bw + t.z * bx
  let ez := t.w * bz + t.x * by_ - t.y * bx + t.z * bw
  let (ew, ex, ey, ez) := if ew < F_0_0 then (-ew, -ex, -ey, -ez) else (ew, ex, ey, ez)
  let sine := (ex * ex + ey * ey + ez * ez).sqrt
  let rate := if sine > F_1_0em300 then F_2_0 * Float.atan2 sine ew / (sine * DT) else F_0_0
  let ang : V3 := ⟨ex * rate, ey * rate, ez * rate⟩
  let aspeed := (ang.dot ang).sqrt
  let ang : V3 := if aspeed > HOLD_MAX_ANGULAR_SPEED then ang * (HOLD_MAX_ANGULAR_SPEED / aspeed) else ang
  wr3 (wr3 s (o + 7) lin) (o + 10) ang

@[inline] def readU32 (b : ByteArray) (o : Nat) : Nat :=
  -- In UInt32: a Nat shift goes through GMP.
  ((b.get! o).toUInt32 ||| ((b.get! (o + 1)).toUInt32 <<< 8) ||| ((b.get! (o + 2)).toUInt32 <<< 16)
    ||| ((b.get! (o + 3)).toUInt32 <<< 24)).toNat

@[inline] def readF64 (b : ByteArray) (o : Nat) : Float := Id.run do
  let mut bits : UInt64 := 0
  for k in [0:8] do
    bits := bits ||| ((b.get! (o + k)).toUInt64 <<< (8 * k).toUInt64)
  return Float.ofBits bits

def clampAbs (x limit : Float) : Float := max (-limit) (min limit x)

/-- Applies the ops of one input buffer, steps once. -/
def tick (w : World) (input : ByteArray) : World := Id.run do
  let mut w := { w with forced := Array.replicate w.count false, held := Array.replicate w.count false }
  let ops := if input.size >= 8 && readU32 input 0 == 0x3149504E then min (readU32 input 4) ((input.size - 8) / 64) else 0
  for k in [0:ops] do
    let o := 8 + k * 64
    let opcode := readU32 input o
    let gid := readU32 input (o + 4)
    if opcode == 2 then
      let c := readF64 input (o + 8)
      let count := if c >= F_1_0 then c.toUInt64.toNat else w.count
      return reset count (readF64 input (o + 16)).toUInt64.toNat (readF64 input (o + 32)).toUInt64.toNat
        (readF64 input (o + 40)).toUInt64.toNat
    if gid >= 1 && gid <= w.count then
      let i := gid - 1
      w := { w with forced := w.forced.set! i true }
      if opcode == 0 then
        let mut hand := w.hand
        for c in [0:7] do
          hand := hand.set! (i * 7 + c) (readF64 input (o + 8 + 8 * c))
        w := { w with hand, held := w.held.set! i true }
      else if opcode == 1 then
        let o2 := i * BS
        let mut s := w.s
        for c in [0:3] do
          s := s.set! (o2 + 7 + c) (clampAbs (readF64 input (o + 8 + 8 * c)) F_100_0)
          s := s.set! (o2 + 10 + c) (clampAbs (readF64 input (o + 32 + 8 * c)) F_200_0)
        w := { w with s }
  for i in [0:w.count] do
    if w.held[i]! then
      w := { w with s := driveHeld w i }
  return step w

@[inline] def pushU32 (b : ByteArray) (v : Nat) : ByteArray :=
  let v := v.toUInt32
  (((b.push v.toUInt8).push (v >>> 8).toUInt8).push (v >>> 16).toUInt8).push (v >>> 24).toUInt8

@[inline] def pushU64 (b : ByteArray) (v : UInt64) : ByteArray :=
  pushU32 (pushU32 b (v &&& 0xFFFFFFFF).toNat) (v >>> 32).toNat

@[extern "cube_emit_bodies"] opaque emitBodies (b : ByteArray) (s : @& FloatArray) (count stride : USize)
  (flags : @& Array UInt32) : ByteArray

def emit (w : World) (tickNumber : Nat) : ByteArray := Id.run do
  let mut b := ByteArray.emptyWithCapacity (32 + 64 * w.count)
  b := pushU32 b 0x314F504E
  b := pushU32 b tickNumber
  b := pushU32 b w.count
  b := pushU32 b w.count
  b := pushU64 b (digest w)
  b := pushU64 b w.contactsLastStep.toUInt64
  let flags := (Array.range w.count).map fun i =>
    ((if w.forced[i]! then 2 else 0) ||| (w.island[i]! <<< 8)).toUInt32
  b := emitBodies b w.s w.count.toUSize BS.toUSize flags
  return b

end Cube
