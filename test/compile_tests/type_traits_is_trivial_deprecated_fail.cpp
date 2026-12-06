// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::is_trivial_v is deprecated in C++26 (the deprecation is made an error here).

#include <vlibcpp/type_traits.hpp>

#pragma GCC diagnostic error "-Wdeprecated-declarations"

int main()
{
    return vstd::is_trivial_v<int> ? 0 : 1;
}
