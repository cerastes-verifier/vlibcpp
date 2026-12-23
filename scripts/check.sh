#!/bin/sh
# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# scripts/check.sh [config]...
# Configures, builds and tests vlibcpp in build/<config> for each config named (gcc and clang when none is named).
# A config is a compiler, optionally with a suffix:
#   gcc, clang             Debug, no sanitizer;
#   gcc-asan, clang-asan   RelWithDebInfo with -fsanitize=address,undefined (VLIBCPP_SANITIZE);
#   gcc-bench, clang-bench   Release with the benchmarks in bench/ (VLIBCPP_BENCHMARKS): the tests, and one iteration
#                          of each benchmark.  To measure, run build/<config>/bench/<component>_bench afterwards;
#   all                    every config.
# Each build runs every test once per C++ standard the compiler supports (20, 23 and 26; VLIBCPP_TEST_CXX_STANDARDS).
# The compilers are the ones CI uses on this platform (vlibc's and cerastes's):
#   Linux x86-64:  g++-16, and clang++-21 over libc++ (cerastes's Linux front end reads libc++ 21);
#   macOS arm64:   g++-16 (Homebrew), and the Command Line Tools' clang++.
# GoogleTest and Google Benchmark are the installed ones if they link with the config, else fetched
# (cmake/VlibcppTestLibraries.cmake).
# <cerastes.h> comes from ../cerastes/include unless VLIBCPP_CERASTES_INCLUDE_DIR names another directory.
set -eu

root=$(cd "$(dirname "$0")/.." && pwd)

# check <config> <cxx> <cxxflags> <build type> <sanitize list> <benchmarks: ON|OFF>
check() {
  name=$1 cxx=$2 cxxflags=$3 type=$4 sanitize=$5 benchmarks=$6
  echo "== $name: $("$cxx" --version | head -n 1)"
  set -- -S "$root" -B "$root/build/$name" -DCMAKE_BUILD_TYPE="$type" \
    -DCMAKE_CXX_COMPILER="$cxx" -DCMAKE_CXX_FLAGS="$cxxflags" \
    -DVLIBCPP_SANITIZE="$sanitize" -DVLIBCPP_BENCHMARKS="$benchmarks"
  if [ -n "${VLIBCPP_CERASTES_INCLUDE_DIR:-}" ]; then
    set -- "$@" -DVLIBCPP_CERASTES_INCLUDE_DIR="$VLIBCPP_CERASTES_INCLUDE_DIR"
  fi
  cmake "$@"
  cmake --build "$root/build/$name" --parallel
  ctest --test-dir "$root/build/$name" --output-on-failure --no-tests=error
}

# run_config <compiler> <none|asan|bench>
run_config() {
  compiler=$1 variant=$2 benchmarks=OFF
  case $variant in
    none) name=$compiler type=Debug sanitize= ;;
    asan) name=$compiler-asan type=RelWithDebInfo sanitize=address,undefined ;;
    bench) name=$compiler-bench type=Release sanitize= benchmarks=ON ;;
  esac
  case "$(uname -s)/$compiler" in
    Linux/gcc)    check "$name" g++-16 "" "$type" "$sanitize" "$benchmarks" ;;
    Linux/clang)  check "$name" clang++-21 -stdlib=libc++ "$type" "$sanitize" "$benchmarks" ;;
    Darwin/gcc)   check "$name" g++-16 "" "$type" "$sanitize" "$benchmarks" ;;
    Darwin/clang) check "$name" clang++ "" "$type" "$sanitize" "$benchmarks" ;;
    *) echo "check.sh: no compiler '$compiler' on $(uname -s) (gcc or clang)" >&2; exit 2 ;;
  esac
}

if [ $# -eq 0 ]; then
  set -- gcc clang
fi
for config in "$@"; do
  case $config in
    all)
      run_config gcc none; run_config clang none
      run_config gcc asan; run_config clang asan
      run_config gcc bench; run_config clang bench
      ;;
    gcc|clang) run_config "$config" none ;;
    gcc-asan|clang-asan) run_config "${config%-asan}" asan ;;
    gcc-bench|clang-bench) run_config "${config%-bench}" bench ;;
    *) echo "check.sh: unknown config '$config' (gcc or clang, alone or with -asan or -bench; or all)" >&2; exit 2 ;;
  esac
done
