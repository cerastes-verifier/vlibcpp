// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Must not compile: vstd::to_array of an rvalue array of an element type that cannot be moved.

#include <vlibcpp/array.hpp>

#include <utility>

struct not_movable
{
    int v;

    not_movable() = default;
    not_movable(const not_movable&) = delete;
    not_movable(not_movable&&) = delete;
};

int main()
{
    not_movable a[2] {};
    const auto b {vstd::to_array(std::move(a))};

    return static_cast<int>(b.size());
}
