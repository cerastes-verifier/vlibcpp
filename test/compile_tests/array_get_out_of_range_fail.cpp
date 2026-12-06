// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::get<3> of a vstd::array<int, 3> is out of range.

#include <vlibcpp/array.hpp>

int main()
{
    vstd::array<int, 3> a {1, 2, 3};

    return vstd::get<3>(a);
}
