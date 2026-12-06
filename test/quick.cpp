// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The smallest program that uses vlibcpp: built by the tests, and by cmake_install_test and cmake_subdir_test, which
// check that a consumer's include path reaches both vlibcpp's headers and <cerastes.h>.

#include <vlibcpp.hpp>

#ifndef CERASTES_REQUIRES
#  error "<vlibcpp.hpp> did not reach <cerastes.h>"
#endif

int main()
{
    return 0;
}
