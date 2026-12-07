#!/bin/bash
# The engine for the browser: the Lean engine, both kernels and the Lean runtime as wasm32 with threads (itch.io
# serves the page cross-origin isolated, so SharedArrayBuffer and the sweep pool work). Run from a scratch copy of
# lean/ (cwd), inside `nix shell nixpkgs#emscripten`. TARGET=bench (default) builds the bench for node.
set -e
L=${LEAN:-$HOME/.elan/toolchains/leanprover--lean4---v4.34.1}
G=$(cd "$(dirname "$0")" && pwd)
# The guest runtime's Lean source (patched for LEAN_NO_UV) and its generated headers and Init C, same release.
R=${LEAN_RUNTIME_BUILD:-/home/fire/src/interactor-gnm-guest/build}
LS=$R/_deps/lean4-src/src
SLANG_INCLUDE=${SLANG_INCLUDE:-/home/fire/slang/include}
NETPHYS_SOURCE=${NETPHYS_SOURCE:-/mnt/fire/5-repository/datasource-foundationdb-netphys-headers}
TARGET=${TARGET:-bench}
FLAGS="-O2 -pthread -fwasm-exceptions -ffp-contract=off"
INC="-I$R/lean-gen/include -I$LS/include -I$R/_deps/libuv-src/include"
mkdir -p ir/Cube wasm/rt wasm/init
LEAN_PATH=ir $L/bin/lean -o ir/Cube/Engine.olean -c ir/Cube/Engine.c Cube/Engine.lean
LEAN_PATH=ir $L/bin/lean -o ir/Cube/Bench.olean -c ir/Cube/Bench.c Cube/Bench.lean
# The runtime and Init change only with the Lean release: built once into wasm/.
if [ ! -f wasm/libleanrt.a ]; then
	ls $LS/runtime/*.cpp | xargs -P"$(nproc)" -I{} sh -c 'em++ '"$FLAGS"' -std=c++20 -w -DNDEBUG -DLEAN_EXPORTING \
		-DLEAN_MULTI_THREAD -DLEAN_NO_UV -DLEAN_NO_OPENSSL -DLEAN_EMSCRIPTEN -DLEAN_BUILD_TYPE=\"Release\" \
		-I'"$LS"' '"$INC"' -c {} -o wasm/rt/$(basename {} .cpp).o'
	emar rcs wasm/libleanrt.a wasm/rt/*.o
fi
if [ ! -f wasm/libleaninit.a ]; then
	ls $R/lean-gen/init/*.c | xargs -P"$(nproc)" -I{} sh -c 'emcc '"$FLAGS"' -w -DNDEBUG '"$INC"' -c {} -o wasm/init/$(basename {} .c).o'
	emar rcs wasm/libleaninit.a wasm/init/*.o
fi
for f in avbd_host avbd_contacts_host; do
	# Slang's prelude knows no wasm platform; its Linux branch is the one these hosts compile for natively.
	em++ -std=c++17 $FLAGS -include "$G/slang_wasm.h" -DSLANG_PLATFORM -DSLANG_LINUX=1 -fno-rtti -I"$SLANG_INCLUDE" -I"$NETPHYS_SOURCE" $INC -c "$G/$f.cpp" -o "$f.wasm.o"
done
emcc $FLAGS -w $INC -c ir/Cube/Engine.c -o Engine.wasm.o
emcc $FLAGS -c "$G/wasm_shim.c" -o wasm_shim.o
case $TARGET in
	bench) emcc $FLAGS -w $INC -c ir/Cube/Bench.c -o Bench.wasm.o
		em++ $FLAGS Engine.wasm.o Bench.wasm.o wasm_shim.o avbd_host.wasm.o avbd_contacts_host.wasm.o \
		wasm/libleaninit.a wasm/libleanrt.a -sALLOW_MEMORY_GROWTH=1 -sNODERAWFS=1 -sPTHREAD_POOL_SIZE=8 \
		-sSTACK_SIZE=8MB -o bench.js ;;
esac
