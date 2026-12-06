// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::to_array of an lvalue array of an element type that cannot be copied.

#include <vlibcpp/array.hpp>

#include <memory>

int main()
{
    std::unique_ptr<int> a[2] {};
    const auto b {vstd::to_array(a)};

    return static_cast<int>(b.size());
}
