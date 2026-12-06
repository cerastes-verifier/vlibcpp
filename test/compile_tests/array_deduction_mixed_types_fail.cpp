// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: the deduction guide of vstd::array needs every initializer to have the same type.

#include <vlibcpp/array.hpp>

int main()
{
    vstd::array a {1, 2L};

    return static_cast<int>(a.size());
}
