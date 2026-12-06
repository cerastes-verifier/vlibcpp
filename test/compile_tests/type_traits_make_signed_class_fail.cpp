// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::make_signed of a class.

#include <vlibcpp/type_traits.hpp>

struct s
{
};

int main()
{
    vstd::make_signed_t<s> x {};

    return sizeof(x) == 0;
}
