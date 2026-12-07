#!/bin/bash
# XPR reduce grid: per level, K, mode (5 average, 6 summed corrections), frames between reduces and the cap (µm),
# the seeds that pass, the worst dy and the jitter. Mode 3 (halo thrown away) and 2 (blind control) for reference.
cd "$(dirname "$0")" # run from the directory holding the native `split` (lean/Cube/SplitBench.lean)
for lv in ${LEVELS:-"27 6" "64 6" "125 6" "8 5"}; do
 for k in ${KS:-2 4}; do
  for cfg in "3 1 0" "5 1 0" "5 1 1000" "5 2 0" "5 2 1000" "6 1 0" "6 1 1000" "6 1 100" "6 2 1000" "2 1 0"; do
   set -- $cfg
   out=$(for s in 0 1 2 3 4 5 6 7; do ./split $lv 300 $s $k 1 $1 $2 $3; done)
   pass=$(grep -c '"pass":true' <<<"$out")
   dy=$(grep -o '"worst_dy":[0-9.e-]*' <<<"$out" | cut -d: -f2 | sort -g | tail -1)
   js=$(grep -o '"jitter_speed60":[0-9.e-]*' <<<"$out" | cut -d: -f2 | sort -g | tail -1)
   echo "level=[$lv] k=$k ghost=$1 frames=$2 cap_um=$3 pass=$pass/8 worst_dy=$dy jitter_speed=$js"
  done
 done
done
