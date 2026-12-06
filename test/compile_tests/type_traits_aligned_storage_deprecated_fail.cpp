// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::aligned_storage_t is deprecated in C++23 (the deprecation is made an error here).

#include <vlibcpp/type_traits.hpp>

#pragma GCC diagnostic error "-Wdeprecated-declarations"

int main()
{
    vstd::aligned_storage_t<4U> storage;

    return static_cast<int>(sizeof(storage)) - 4;
}
