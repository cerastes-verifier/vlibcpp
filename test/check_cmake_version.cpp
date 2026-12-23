// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The version in the headers is the one in CMakeLists.txt: test/CMakeLists.txt defines VLIBCPP_TEST_PROJECT_VERSION as
// "${PROJECT_VERSION}".

#include <vlibcpp.hpp>

#include "check.hpp"

#include <cstdio>

static_assert(VLIBCPP_VERSION == VLIBCPP_VERSION_MAJOR * 100000 + VLIBCPP_VERSION_MINOR * 100 + VLIBCPP_VERSION_PATCH);
static_assert(VLIBCPP_VERSION_MINOR < 1000 && VLIBCPP_VERSION_PATCH < 100);

TEST(check_cmake_version, version)
{
    char version[64] {};
    std::snprintf(version, sizeof(version), "%d.%d.%d", VLIBCPP_VERSION_MAJOR, VLIBCPP_VERSION_MINOR,
                  VLIBCPP_VERSION_PATCH);

    CHECK_EQ_STR(version, VLIBCPP_TEST_PROJECT_VERSION);
}
