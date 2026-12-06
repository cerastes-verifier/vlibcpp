// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::to_array of a multidimensional array.

#include <vlibcpp/array.hpp>

int main()
{
    int a[2][2] {{1, 2}, {3, 4}};
    const auto b {vstd::to_array(a)};

    return static_cast<int>(b.size());
}
