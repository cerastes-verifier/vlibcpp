// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp.hpp>
#include <cstdio>

int main()
{
    // Every vlibcpp header defines the version macros
    std::printf("vlibcpp %d.%d.%d\n", VLIBCPP_VERSION_MAJOR, VLIBCPP_VERSION_MINOR, VLIBCPP_VERSION_PATCH);

    return 0;
}
