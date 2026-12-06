#!/bin/bash
set -e
cd "$(dirname "$0")"
L=~/.elan/toolchains/leanprover--lean4---v4.34.1
S=/mnt/fire/5-repository/riscv64-sysroot/sysroot; G=/home/fire/src/interactor-gnm-guest/build
RV="--target=riscv64-unknown-linux-gnu --sysroot=$S -march=rv64gc -mabi=lp64d -O2 -ffp-contract=off"
INC="-I$G/lean-gen/include -I$G/_deps/lean4-src/src/include"
OBJ=""
for m in "$@"; do f=${m//.//}; mkdir -p ir/$(dirname $f); LEAN_PATH=ir $L/bin/lean -o ir/$f.olean -c ir/$f.c $f.lean; clang $RV $INC -c ir/$f.c -o ir/$f.o; OBJ="$OBJ ir/$f.o"; done
clang $RV $INC -c shim.c -o shim.o
clang++ $RV -fuse-ld=lld -B$S/lib/gcc-cross/14 -L$S/lib/gcc-cross/14 -static -Wl,--gc-sections $OBJ shim.o $G/libleaninit_guest.a $G/libleanrt_guest.a $G/_deps/libuv-build/libuv.a -lpthread -o cube.elf
