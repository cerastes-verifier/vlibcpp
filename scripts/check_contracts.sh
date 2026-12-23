#!/bin/sh
# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# scripts/check_contracts.sh [file]...
# Runs cerastes's front end over each file named (every test/test_*.cpp and example/*.cpp when none is named), as C++20
# (or the standard in VLIBCPP_CONTRACTS_STD: c++20, c++23 or c++26), with -I include -I test and the directory of
# <cerastes.h>.  Code only a later standard compiles (C++23 and C++26 traits) is checked only with that standard.  GCC
# and Clang never read the CERASTES_* contracts (the macros expand to nothing), so the front end is what parses and
# type-checks them: a file passes when the front end exits 0 and reports no warning in vlibcpp's headers (include/):
# cerastes verify makes some of the front end's warnings errors, such as an unrecognized pragma.  Warnings in the tests
# and examples themselves are not checked.  It needs no GoogleTest: test/check.hpp leaves it out under the front end.
# It prints the front end's output for each file that fails, and exits nonzero if any file failed.
#
# The cerastes checkout is CERASTES_ROOT, or ../cerastes.  It must be built (scripts/bootstrap.sh in it).
# <cerastes.h> comes from VLIBCPP_CERASTES_INCLUDE_DIR, or <the checkout>/include.
set -eu

root=$(cd "$(dirname "$0")/.." && pwd)
cerastes=${CERASTES_ROOT:-$root/../cerastes}
include=${VLIBCPP_CERASTES_INCLUDE_DIR:-$cerastes/include}
std=${VLIBCPP_CONTRACTS_STD:-c++20}
case $std in
  c++20|c++23|c++26) ;;
  *) echo "check_contracts.sh: VLIBCPP_CONTRACTS_STD is '$std' (c++20, c++23 or c++26)" >&2; exit 2 ;;
esac

fe=$cerastes/scripts/cerastes-fe.sh
if [ ! -f "$fe" ] || [ ! -x "$cerastes/build/cerastes-fe" ]; then
  echo "check_contracts.sh: needs a built cerastes checkout ($fe and $cerastes/build/cerastes-fe)." >&2
  echo "  Set CERASTES_ROOT to it, and build it with scripts/bootstrap.sh in that directory." >&2
  exit 2
fi

if [ $# -eq 0 ]; then
  for f in "$root"/test/test_*.cpp "$root"/example/*.cpp; do
    if [ -f "$f" ]; then
      set -- "$@" "$f"
    fi
  done
  if [ $# -eq 0 ]; then
    echo "check_contracts.sh: no test/test_*.cpp or example/*.cpp to check" >&2
    exit 2
  fi
fi

log=$(mktemp)
trap 'rm -f "$log"' EXIT INT TERM

failed=0
for file in "$@"; do
  status=0
  "$fe" "--$std" -I "$root/include" -I "$root/test" -I "$include" "$file" >"$log" 2>&1 || status=$?
  # A diagnostic starts with the quoted file name, and EDG may wrap "line N: warning" onto the next line.
  if [ "$status" -eq 0 ] && awk -v p="\"$root/include/" '
      index($0, p) == 1 { here = 1; if ($0 ~ /line [0-9]+: warning/) { found = 1 }; next }
      here && $0 ~ /^ *line [0-9]+: warning/ { found = 1 }
      { here = 0 }
      END { exit found }' "$log"; then
    echo "ok   $file"
  elif [ "$status" -eq 0 ]; then
    echo "FAIL $file (a warning in vlibcpp's headers)"
    cat "$log"
    failed=$((failed + 1))
  else
    echo "FAIL $file (exit $status)"
    cat "$log"
    failed=$((failed + 1))
  fi
done

if [ "$failed" -ne 0 ]; then
  echo "check_contracts.sh: $failed file(s) failed the cerastes front end" >&2
  exit 1
fi
