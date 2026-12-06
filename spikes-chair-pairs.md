# Spike: chair-and-person pairs at scale (layout 10)

Recorded before main widened the chair's side spacing (F_0_21 to F_0_222); rebased onto main, where layout 10 uses the wider spacing.

Count / 55 pairs of layout 7 (a person seated on a chair, 55 cubes) on a square grid, 2 m apart, so each pair is
its own island. Engine at 38ef6c0. Seed 1, 300 ticks; every run passes. Layout 7's digests are unchanged.

| Pairs | Cubes | Native ms/tick | Native µs/pair | Contacts | FlowRV instr/tick | FlowRV instr/pair |
|---|---|---|---|---|---|---|
| 1 | 55 | 0.18 | 178 | 305 | 1,109,291 | 1.11M |
| 4 | 220 | 0.64 | 160 | 1,185 | 4,409,497 | 1.10M |
| 16 | 880 | 2.86 | 179 | 4,753 | 17,932,474 | 1.12M |
| 64 | 3,520 | 11.9 | 185 | 19,339 | | |
| 256 | 14,080 | 55.8 | 218 | 76,900 | | |

CPK (156,716 pairs, 15 Hz): native ~180 µs/pair is ~420 cores (~6,800 shared-cpu-1x). FlowRV 1.11M instr/pair at
~70M instr/s is ~37,000 cores. A seated person costs ~305 contacts; a sit attachment as joints is the next spike.
