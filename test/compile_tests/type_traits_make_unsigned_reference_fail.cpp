// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::make_unsigned of a reference.

#include <vlibcpp/type_traits.hpp>

int main()
{
    int i {0};
    vstd::make_unsigned_t<int&> x {i};

    return static_cast<int>(x);
}
