-- SPDX-FileCopyrightText: 2026 K. S. Ernest (iFire) Lee
-- SPDX-License-Identifier: MIT
import AvbdSlang.Solve

/-!
# Contact records of one cube tick, as one Slang kernel

For each contact the narrowphase found: the anchors in each body's frame, the match against last step's
contacts (warm start, Eq. 19, and static-friction anchors), the basis, the step-start error C0 and the angular
Jacobian rows. The host passes only small differences (each world point minus its body's position, and the
two positions' difference), so float holds them.

Buffers: `request` 16 floats per contact (a, b, normal from b to a, xA − pa, xB − pb, pa − pb, 0), `oldRange`
(first, count) of last step's contacts per request, `rotation` a float4 (w, x, y, z) per body, `old` and `out`
46-float contact records, `params` (margin, penalty min, penalty max, alpha, gamma, friction, squared match radius,
cube bound, half extent, the floor's top less its centre). `sizes` holds the pair requests and the cube count; the
floor pass appends its requests and leaves the total in sizes[0].
-/

namespace AvbdSlang
open LeanSlang

def cross (a b : E) : E := call "cross" [a, b]

/-- Rotates v by the unit quaternion q (w in x): v + 2w(u × v) + u × (2 u × v), u the vector part. -/
def rotateFn (name : String) (inverse : Bool) : SlangFunctionDecl :=
  { retType := F3, name, params := [{ name := "q", type := F4 }, { name := "p", type := F3 }]
    body :=
      [ let1 F3 "uq" (if inverse then -(call "float3" [qx (v "q"), qy (v "q"), qz (v "q")])
          else call "float3" [qx (v "q"), qy (v "q"), qz (v "q")])
      , let1 F3 "tq" (cross (v "uq") (v "p") * f 2.0)
      , .retExpr (v "p" + v "tq" * qw (v "q") + cross (v "uq") (v "tq")) ] }

/-- The floor narrowphase, before the records: each cube's corners below the margin over the floor plane y = 0, at
    most four in corner order, appended as requests after the pair requests Lean queued, each matched against the
    cube's floor contacts of last step (`oldFloor`, first and count per cube). `floorIn` holds per cube its position
    less the floor's (x, y, z) and its height. -/
def floorPass : List SlangStmt :=
  let req (i : E) : E := .index (v "request") i
  let half := pv 8
  let axis (bit : E) : E := sel (eq bit (u 0)) half (-half)
  [ let1 U "nreq" (call "int" [.index (v "sizes") (u 0)])
  , let1 U "ncubes" (call "int" [.index (v "sizes") (u 1)])
  , forI "i" (u 0) (v "ncubes")
      [ let1 F4 "fin" (.index (v "floorIn") (v "i"))
      , let1 F4 "qc" (.index (v "rotation") (v "i"))
      , let1 U "first" (v "nreq")
      , let1 U "added" (u 0)
      , .ifThen (lt (mem (v "fin") "w" - pv 7) (pv 0))
          ((List.range 4).map (fun k =>
              let corner := call "float3" [axis (u (k % 2)), axis (u (k / 2 % 2)), axis (u (k / 4))]
              let1 F3 s!"o{k}" (call "rotate" [v "qc", corner]))
          -- Corner 7 - k is corner k negated, and so is its rotation, exactly (each step is linear, rounding is odd).
          ++ (List.range 8).map (fun k =>
              let off : E := if k < 4 then v s!"o{k}" else -(v s!"o{7 - k}")
              .ifThen (andE (lt (mem (v "fin") "w" + mem off "y") (pv 0)) (lt (v "added") (u 4)))
                  ([ let1 F3 "off" off
                   , let1 U "wq" (v "nreq" * u 16)
                   , set (req (v "wq")) (call "float" [v "ncubes"])
                   , set (req (v "wq" + u 1)) (call "float" [v "i"]) ]
                   ++ st3 req (v "wq" + u 2) (call "float3" [f 0.0, f (-1.0), f 0.0])
                   ++ st3 req (v "wq" + u 5) (call "float3" [mem (v "off") "x" + mem (v "fin") "x", pv 9,
                        mem (v "off") "z" + mem (v "fin") "z"])
                   ++ st3 req (v "wq" + u 8) (v "off")
                   ++ st3 req (v "wq" + u 11) (-(call "float3" [mem (v "fin") "x", mem (v "fin") "y", mem (v "fin") "z"]))
                   ++ [ set (req (v "wq" + u 14)) (f 0.0), set (req (v "wq" + u 15)) (f 0.0)
                      , set (.index (v "oldRange") (v "nreq" * u 2)) (.index (v "oldFloor") (v "i" * u 2))
                      , set (.index (v "oldRange") (v "nreq" * u 2 + u 1)) (.index (v "oldFloor") (v "i" * u 2 + u 1))
                      , set (v "nreq") (v "nreq" + u 1), set (v "added") (v "added" + u 1) ]) [])) []
      , set (.index (v "floorOut") (v "i" * u 2)) (v "first")
      , set (.index (v "floorOut") (v "i" * u 2 + u 1)) (v "added") ]
  , set (.index (v "sizes") (u 0)) (v "nreq") ]

/-- The record of request r. For a floor request (A the floor, last in the list) A's rotation is the identity and the
    normal is (0, -1, 0), so the basis is the constant (0, -1, 0), (0, -0, -1), (1, 0, 0): its products reduce to
    picking components (exact, up to the sign of an exact zero). -/
def record (floor : Bool) : List SlangStmt :=
  let ro := v "ro"
  let wr3 (k : Nat) (x : E) := st3 (fun i => .index (v "out") i) (v "w" + u k) x
  let old (k : Nat) : E := .index (v "old") (v "o" + u k)
  let oldv (k : Nat) : E := call "float3" [old k, old (k + 1), old (k + 2)]
  let clampP (x : E) : E := call "max" [pv 1, call "min" [pv 2, x * pv 4]]
  let x (e : E) := mem e "x"
  let y (e : E) := mem e "y"
  let z (e : E) := mem e "z"
  let zero := f 0.0
  -- cross(a, n), cross(a, t1), cross(a, t2) for the floor's constant basis.
  let crossRow (a : E) (row : Nat) : E :=
    if floor then match row with
      | 0 => call "float3" [z a, zero, -(x a)]
      | 1 => call "float3" [-(y a), x a, zero]
      | _ => call "float3" [zero, z a, -(y a)]
    else cross a (v (match row with | 0 => "n" | 1 => "t1" | _ => "t2"))
  let rec3 : E := if floor then call "float3" [-(y (v "d")) + pv 0, -(z (v "d")), x (v "d")]
    else call "float3" [dot (v "n") (v "d") + pv 0, dot (v "t1") (v "d"), dot (v "t2") (v "d")]
  [ let1 U "ro" (v "r" * u 16)
      , let1 U "a" (call "int" [.index (v "request") ro])
      , let1 U "b" (call "int" [.index (v "request") (ro + u 1)])
      , let1 F3 "n" (if floor then call "float3" [zero, f (-1.0), zero] else ld3 (fun i => .index (v "request") i) (ro + u 2))
      , let1 F4 "qb" (.index (v "rotation") (v "b"))
      , let1 F3 "rA" (f 0.0)
      , let1 F3 "rB" (call "rotateInverse" [v "qb", ld3 (fun i => .index (v "request") i) (ro + u 8)])
      , let1 F3 "pen" (f 0.0), let1 F3 "lam" (f 0.0), let1 F "stick" (f 0.0)
      , let1 F3 "bAnchor" (v "rB")
      , let1 U "found" (u 0)
      , let1 U "o" (u 0)
      -- The last old contact whose B anchor is within the match radius; a stuck one moves the anchor compared.
      , forI "k" (u 0) (call "int" [.index (v "oldRange") (v "r" * u 2 + u 1)]) (
          [ set (v "o") ((call "int" [.index (v "oldRange") (v "r" * u 2)] + v "k") * u 46)
          , let1 F3 "dd" (oldv 14 - v "bAnchor")
          , .ifThen (lt (dot (v "dd") (v "dd")) (pv 6))
              [ set (v "found") (v "o" + u 1)
              , .ifThen (gt (old 26) (f 0.5)) [set (v "bAnchor") (oldv 14)] [] ] [] ])
      , .ifThen (gt (v "found") (u 0))
          [ set (v "o") (v "found" - u 1)
          , set (v "stick") (old 26), set (v "pen") (oldv 20), set (v "lam") (oldv 23)
          , .ifThen (gt (v "stick") (f 0.5)) [set (v "rA") (oldv 11), set (v "rB") (oldv 14)] [] ] []
      -- A's anchor in its frame only when no stuck anchor replaces it (the match compares B's alone).
      , .ifThen (gt (v "stick") (f 0.5)) []
          [set (v "rA") (if floor then ld3 (fun i => .index (v "request") i) (ro + u 5)
            else call "rotateInverse" [.index (v "rotation") (v "a"), ld3 (fun i => .index (v "request") i) (ro + u 5)])]
    ] ++ (if floor then
      [ let1 F3 "t1" (call "float3" [zero, -zero, f (-1.0)]), let1 F3 "t2" (call "float3" [f 1.0, zero, zero]) ]
    else [
      -- Giles' orthonormal basis.
        let1 F3 "t1" (sel (gt (call "abs" [mem (v "n") "x"]) (call "abs" [mem (v "n") "z"]))
          (call "float3" [-(mem (v "n") "y"), mem (v "n") "x", f 0.0])
          (call "float3" [f 0.0, -(mem (v "n") "z"), mem (v "n") "y"]))
      , set (v "t1") (v "t1" * (f 1.0 / call "sqrt" [dot (v "t1") (v "t1")]))
      , let1 F3 "t2" (cross (v "n") (v "t1"))
    ]) ++
    [ let1 F3 "rAw" (if floor then v "rA" else call "rotate" [.index (v "rotation") (v "a"), v "rA"])
      , let1 F3 "rBw" (call "rotate" [v "qb", v "rB"])
      , let1 F3 "d" (ld3 (fun i => .index (v "request") i) (ro + u 11) + v "rAw" - v "rBw")
      , let1 U "w" (v "r" * u 46)
      , set (.index (v "out") (v "w")) (call "float" [v "a"])
      , set (.index (v "out") (v "w" + u 1)) (call "float" [v "b"]) ]
      ++ wr3 2 (v "n") ++ wr3 5 (v "t1") ++ wr3 8 (v "t2") ++ wr3 11 (v "rA") ++ wr3 14 (v "rB")
      ++ wr3 17 rec3
      ++ wr3 20 (call "float3" [clampP (mem (v "pen") "x"), clampP (mem (v "pen") "y"), clampP (mem (v "pen") "z")])
      ++ wr3 23 (v "lam" * (pv 3 * pv 4))
      ++ [ set (.index (v "out") (v "w" + u 26)) (v "stick"), set (.index (v "out") (v "w" + u 27)) (pv 5) ]
      ++ wr3 28 (crossRow (v "rAw") 0) ++ wr3 31 (crossRow (v "rAw") 1) ++ wr3 34 (crossRow (v "rAw") 2)
      ++ wr3 37 (crossRow (v "rBw") 0) ++ wr3 40 (crossRow (v "rBw") 1) ++ wr3 43 (crossRow (v "rBw") 2)

def buildFn : SlangFunctionDecl :=
  { attrs := [.shaderCompute, .numthreads 1 1 1], name := "main"
    params := [{ name := "tid", type := .vec .uint 3, semantic := .svDispatchThreadId }]
    body := (([0, 1, 2, 3, 4, 5, 6, 7, 8, 9]).map (fun k => let1 F s!"p{k}" (param k)))
      ++ [let1 U "npair" (call "int" [.index (v "sizes") (u 0)])] ++ floorPass
      ++ [ forI "r" (u 0) (v "npair") (record false), forI "r" (v "npair") (v "nreq") (record true) ] }

def contactsModule : SlangShaderModule :=
  { globals := [ bnd 0 "request" (.rwBuf F), bnd 1 "oldRange" (.rwBuf U), bnd 2 "rotation" (.roBuf F4),
                 bnd 3 "old" (.roBuf F), bnd 4 "out" (.rwBuf F), bnd 5 "sizes" (.rwBuf U), bnd 6 "params" (.roBuf F),
                 bnd 7 "floorIn" (.roBuf F4), bnd 8 "oldFloor" (.roBuf U), bnd 9 "floorOut" (.rwBuf U) ]
    functions := [rotateFn "rotate" false, rotateFn "rotateInverse" true, buildFn] }

end AvbdSlang
