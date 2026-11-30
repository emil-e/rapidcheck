#!/bin/bash -eu

cmake -S . -B build \
  -DCMAKE_C_COMPILER="$CC" \
  -DCMAKE_CXX_COMPILER="$CXX" \
  -DCMAKE_C_FLAGS="$CFLAGS" \
  -DCMAKE_CXX_FLAGS="$CXXFLAGS" \
  -DRC_ENABLE_TESTS=OFF \
  -DRC_ENABLE_EXAMPLES=OFF
cmake --build build --parallel

$CXX $CXXFLAGS -std=c++11 \
  -Iinclude -Isrc \
  test/fuzz/RapidCheckFuzzTarget.cpp \
  build/librapidcheck.a \
  $LIB_FUZZING_ENGINE \
  -o "$OUT/rapidcheck_fuzzer"
