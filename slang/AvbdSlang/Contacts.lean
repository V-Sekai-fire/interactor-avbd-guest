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
46-float contact records, `params` (margin, penalty min, penalty max, alpha, gamma, friction, squared match radius).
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

def buildFn : SlangFunctionDecl :=
  let ro := v "ro"
  let wr3 (k : Nat) (x : E) := st3 (fun i => .index (v "out") i) (v "w" + u k) x
  let old (k : Nat) : E := .index (v "old") (v "o" + u k)
  let oldv (k : Nat) : E := call "float3" [old k, old (k + 1), old (k + 2)]
  let clampP (x : E) : E := call "max" [param 1, call "min" [param 2, x * param 4]]
  { attrs := [.shaderCompute, .numthreads 1 1 1], name := "main"
    params := [{ name := "tid", type := .vec .uint 3, semantic := .svDispatchThreadId }]
    body := [ .forCount "r" (u 0) (call "int" [.index (v "sizes") (u 0)]) (
      [ let1 U "ro" (v "r" * u 16)
      , let1 U "a" (call "int" [.index (v "request") ro])
      , let1 U "b" (call "int" [.index (v "request") (ro + u 1)])
      , let1 F3 "n" (ld3 (fun i => .index (v "request") i) (ro + u 2))
      , let1 F4 "qa" (.index (v "rotation") (v "a"))
      , let1 F4 "qb" (.index (v "rotation") (v "b"))
      , let1 F3 "rA" (f 0.0)
      , let1 F3 "rB" (call "rotateInverse" [v "qb", ld3 (fun i => .index (v "request") i) (ro + u 8)])
      , let1 F3 "pen" (f 0.0), let1 F3 "lam" (f 0.0), let1 F "stick" (f 0.0)
      , let1 F3 "bAnchor" (v "rB")
      , let1 U "found" (u 0)
      , let1 U "o" (u 0)
      -- The last old contact whose B anchor is within the match radius; a stuck one moves the anchor compared.
      , .forCount "k" (u 0) (call "int" [.index (v "oldRange") (v "r" * u 2 + u 1)]) (
          [ set (v "o") ((call "int" [.index (v "oldRange") (v "r" * u 2)] + v "k") * u 46)
          , let1 F3 "dd" (oldv 14 - v "bAnchor")
          , .ifThen (lt (dot (v "dd") (v "dd")) (param 6))
              [ set (v "found") (v "o" + u 1)
              , .ifThen (gt (old 26) (f 0.5)) [set (v "bAnchor") (oldv 14)] [] ] [] ])
      , .ifThen (gt (v "found") (u 0))
          [ set (v "o") (v "found" - u 1)
          , set (v "stick") (old 26), set (v "pen") (oldv 20), set (v "lam") (oldv 23)
          , .ifThen (gt (v "stick") (f 0.5)) [set (v "rA") (oldv 11), set (v "rB") (oldv 14)] [] ] []
      -- A's anchor in its frame only when no stuck anchor replaces it (the match compares B's alone).
      , .ifThen (gt (v "stick") (f 0.5)) []
          [set (v "rA") (call "rotateInverse" [v "qa", ld3 (fun i => .index (v "request") i) (ro + u 5)])]
      -- Giles' orthonormal basis.
      , let1 F3 "t1" (sel (gt (call "abs" [mem (v "n") "x"]) (call "abs" [mem (v "n") "z"]))
          (call "float3" [-(mem (v "n") "y"), mem (v "n") "x", f 0.0])
          (call "float3" [f 0.0, -(mem (v "n") "z"), mem (v "n") "y"]))
      , set (v "t1") (v "t1" * (f 1.0 / call "sqrt" [dot (v "t1") (v "t1")]))
      , let1 F3 "t2" (cross (v "n") (v "t1"))
      , let1 F3 "rAw" (call "rotate" [v "qa", v "rA"])
      , let1 F3 "rBw" (call "rotate" [v "qb", v "rB"])
      , let1 F3 "d" (ld3 (fun i => .index (v "request") i) (ro + u 11) + v "rAw" - v "rBw")
      , let1 U "w" (v "r" * u 46)
      , set (.index (v "out") (v "w")) (call "float" [v "a"])
      , set (.index (v "out") (v "w" + u 1)) (call "float" [v "b"]) ]
      ++ wr3 2 (v "n") ++ wr3 5 (v "t1") ++ wr3 8 (v "t2") ++ wr3 11 (v "rA") ++ wr3 14 (v "rB")
      ++ wr3 17 (call "float3" [dot (v "n") (v "d") + param 0, dot (v "t1") (v "d"), dot (v "t2") (v "d")])
      ++ wr3 20 (call "float3" [clampP (mem (v "pen") "x"), clampP (mem (v "pen") "y"), clampP (mem (v "pen") "z")])
      ++ wr3 23 (v "lam" * (param 3 * param 4))
      ++ [ set (.index (v "out") (v "w" + u 26)) (v "stick"), set (.index (v "out") (v "w" + u 27)) (param 5) ]
      ++ wr3 28 (cross (v "rAw") (v "n")) ++ wr3 31 (cross (v "rAw") (v "t1")) ++ wr3 34 (cross (v "rAw") (v "t2"))
      ++ wr3 37 (cross (v "rBw") (v "n")) ++ wr3 40 (cross (v "rBw") (v "t1")) ++ wr3 43 (cross (v "rBw") (v "t2"))) ] }

def contactsModule : SlangShaderModule :=
  { globals := [ bnd 0 "request" (.roBuf F), bnd 1 "oldRange" (.roBuf U), bnd 2 "rotation" (.roBuf F4),
                 bnd 3 "old" (.roBuf F), bnd 4 "out" (.rwBuf F), bnd 5 "sizes" (.roBuf U), bnd 6 "params" (.roBuf F) ]
    functions := [rotateFn "rotate" false, rotateFn "rotateInverse" true, buildFn] }

end AvbdSlang
