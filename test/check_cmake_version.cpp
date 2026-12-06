// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The version in the headers is the one in CMakeLists.txt: test/CMakeLists.txt passes ${PROJECT_VERSION} as the
// argument.

#include <vlibcpp.hpp>

#include "lightweight_test.hpp"

#include <cstdio>

static_assert(VLIBCPP_VERSION == VLIBCPP_VERSION_MAJOR * 100000 + VLIBCPP_VERSION_MINOR * 100 + VLIBCPP_VERSION_PATCH);
static_assert(VLIBCPP_VERSION_MINOR < 1000 && VLIBCPP_VERSION_PATCH < 100);

int main(int argc, char* argv[])
{
    VLIBCPP_TEST_EQ(argc, 2);

    if (argc >= 2)
    {
        char version[64] {};
        std::snprintf(version, sizeof(version), "%d.%d.%d", VLIBCPP_VERSION_MAJOR, VLIBCPP_VERSION_MINOR,
                      VLIBCPP_VERSION_PATCH);

        VLIBCPP_TEST_CSTR_EQ(argv[1], version);
    }

    return vlibcpp_test::report_errors();
}
