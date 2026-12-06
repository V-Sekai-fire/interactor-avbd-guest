#!/bin/bash
# frontier.sh <defects...>: levels x 8 seeds -> pass count per (level, defect)
B=$(dirname $0)/bench
LEVELS=("16 0" "4 5" "8 5" "27 6" "64 6")
for d in "$@"; do for L in "${LEVELS[@]}"; do
  n=0; for s in 1 2 3 4 5 6 7 8; do $B $L 300 $s $d | grep -q '"pass":true' && n=$((n+1)); done
  echo "defect=$d level=[$L] pass=$n/8"
done; done
