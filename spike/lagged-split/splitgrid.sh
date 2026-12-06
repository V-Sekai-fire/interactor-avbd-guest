#!/bin/bash
# The lagged-split grid: per level, K, partition and ghost mode, the seeds that pass, the worst dy and the jitter.
cd "$(dirname "$0")"
for lv in "27 6" "64 6" "4 5" "6 5" "8 5"; do
 for k in 1 2 4 8; do
  for p in ${PARTS:-0 1}; do
   for g in ${GHOSTS:-0 1 2}; do
    if [ $k = 1 ] && { [ $p != 0 ] || [ $g != 0 ]; }; then continue; fi
    out=$(for s in 0 1 2 3 4 5 6 7; do ./split $lv 300 $s $k $p $g; done)
    pass=$(grep -c '"pass":true' <<<"$out")
    dy=$(grep -o '"worst_dy":[0-9.e-]*' <<<"$out" | cut -d: -f2 | sort -g | tail -1)
    js=$(grep -o '"jitter_speed60":[0-9.e-]*' <<<"$out" | cut -d: -f2 | sort -g | tail -1)
    echo "level=[$lv] k=$k part=$p ghost=$g pass=$pass/8 worst_dy=$dy jitter_speed=$js"
   done
  done
 done
done
