// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/array.hpp>
#include <cstdio>
#include <stdexcept>

int main()
{
    // tag::empty[]
    vstd::array<int, 0> e {};

    std::printf("size = %zu, empty = %d, begin == end: %d\n", e.size(), static_cast<int>(e.empty()),
                static_cast<int>(e.begin() == e.end()));
    std::printf("data() == nullptr: %d\n", static_cast<int>(e.data() == nullptr));

    // Comparison, fill and swap of arrays of no elements
    vstd::array<int, 0> f {};
    e.fill(1);
    e.swap(f);
    std::printf("e == f: %d\n", static_cast<int>(e == f));

    // at always throws; operator[], front and back must not be called
    bool thrown {false};
    try
    {
        static_cast<void>(e.at(0U));
    }
    catch (const std::out_of_range& ex)
    {
        thrown = true;
        std::printf("at(0): %s\n", ex.what());
    }
    // end::empty[]

    if (!thrown || !e.empty() || !(e == f))
    {
        return 1;
    }

    return 0;
}
