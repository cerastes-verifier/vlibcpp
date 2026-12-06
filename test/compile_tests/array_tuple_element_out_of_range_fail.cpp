// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: std::tuple_element_t<3, vstd::array<int, 3>> is out of range.

#include <vlibcpp/array.hpp>

#include <tuple>

int main()
{
    std::tuple_element_t<3, vstd::array<int, 3>> x {};

    return x;
}
