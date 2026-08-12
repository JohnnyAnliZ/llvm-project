#!/bin/sh

#This is a convenience testing shell script, run it from main directory
set -eu

LLVM=build-wasm-min/bin/llvm
WASI=$HOME/wasi-sdk
TEST=test
SYSROOT=$WASI/share/wasi-sysroot
RESDIR=build-wasm/lib/clang/24
BUILTINS=$WASI/lib/clang/23/lib/wasm32-unknown-wasip1/libclang_rt.builtins.a

SRC=$TEST/t.cpp
OUT=${SRC%.*}

echo "Using $LLVM"

llvm() {
    wasmtime run --dir=. --dir="$WASI::$WASI" \
    "$LLVM" "$@"
}

#run clang
llvm clang --driver-mode=g++ -fno-exceptions -c "$SRC" -o "$OUT.o" --sysroot="$SYSROOT" -resource-dir="$RESDIR"

#run lld
llvm wasm-ld "$SYSROOT/lib/wasm32-wasip1/crt1.o" "$OUT.o" -L"$SYSROOT/lib/wasm32-wasip1/noeh" -L"$SYSROOT/lib/wasm32-wasip1" -lc++ -lc++abi -lc "$BUILTINS" -o "$OUT.wasm"

wasmtime run "$OUT.wasm"

