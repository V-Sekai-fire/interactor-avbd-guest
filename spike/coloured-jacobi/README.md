# Spike: coloured Gauss-Seidel and block-Jacobi for one island

Question: which in-tick parallel form of the AVBD solve keeps every frontier level stable, and how many
exchanges (barriers) per tick does it need?

The solve kernel takes `AVBD_MODE` (and `AVBD_K`) from the environment. Mode 0, the default, is the sequential
solve and is bit-identical to `main` (digests in the bench reference unchanged).
- **Mode 1, block-Jacobi.** The bodies split into K contiguous index blocks. Inside a block the solve stays
  Gauss-Seidel. A contact with an end in another block reads that end's cv from the last dual (the cache), so
  that end is seen as of the previous iteration's exchange. A K = 256 run puts each body in its own block, which
  is plain Jacobi. This costs one exchange per iteration.
- **Mode 2, coloured Gauss-Seidel.** Bodies are coloured greedily in index order over the pair contacts (the
  floor is ignored). Each iteration sweeps colour by colour, and a contact reads the cache only when its other
  end has a later colour. This costs one exchange per colour per iteration. The colouring is deterministic, so
  the answers are the same for any number of units; the erkaman.github.io post on Gauss-Seidel graph colouring (after Vivace) colours randomly,
  which would be deterministic only with a fixed seed.

Measured (native, 8 seeds per level; `itsweep.txt`, `fr_*.txt`):

| Mode | Iterations | 16 floor | 4 tower | 6 tower | 8 tower | 27 block | 64 block |
|---|---|---|---|---|---|---|---|
| sequential | 3 (default) | 8/8 | 8/8 | 8/8 | 8/8 | 8/8 | 8/8 |
| coloured | 3 | 8/8 | 8/8 | 8/8 | 4/8 | 8/8 | 8/8 |
| coloured | 4–12 | 8/8 | 8/8 | 8/8 | 8/8 | 8/8 | 8/8 |
| Jacobi K=2 | 3 | 8/8 | 8/8 | 8/8 | 1/8 | 8/8 | 8/8 |
| Jacobi K=2 | 4–16 | 8/8 | 8/8 | 8/8 | 2–8/8 | 4–7/8 | 8/8 |
| Jacobi K=4 | 3–16 | 8/8 | 0–6/8 | 0–3/8 | 0–3/8 | 0–4/8 | 0/8 |
| Jacobi K=8, 256 | 3–16 | 8/8 | 0–6/8 | 0–1/8 | 0/8 | 0–4/8 | 0/8 |

- All three planted defects fail every level in every mode (18/18).
- Colours used: 1 on the floor scene, 2 on the towers, 5–8 on the blocks.
- At 4 iterations the coloured solve costs about the same as the sequential one in one process (1.56 against
  1.43 ms summed over the six levels). Colouring itself is cheap.

## Result
- **Coloured Gauss-Seidel works.** It is stable on every level at 4 iterations, one more than sequential.
  It needs (colours × iterations) exchanges per tick: about 8 on the towers and about 32 on a 64-cube pile.
- **Block-Jacobi does not.** It holds only at K = 2, and not reliably. From K = 4 on, stacks fail even at
  16 iterations, because the weight of a stack crosses every block boundary one iteration late.

Placement: 32 exchanges at 0.5–1 ms between machines is 16–32 ms per tick, past the 15.6 ms network tick. So
coloured Gauss-Seidel fits processes on one machine (shared memory, about 10–50 µs per barrier, so 0.3–1.6 ms),
not processes across machines. Across machines the unit stays the island.

Not measured yet: real barrier round trips (lab processes, Fly), and the speedup of the solve alone. The
solve is about 16% of a pile tick; the Lean narrowphase and allocation are about 50%, and those parallelise
per pair without colouring.
