// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/array.hpp>
#include <vlibcpp/concepts.hpp>
#include <cstdio>

// tag::swap[]
// A class with its own swap, a hidden friend: argument-dependent lookup finds it
struct counted
{
    int value;
    int swaps;

    friend constexpr void swap(counted& a, counted& b) noexcept
    {
        vstd::ranges::swap(a.value, b.value);
        ++a.swaps;
        ++b.swaps;
    }
};

static_assert(vstd::swappable<int> && vstd::swappable<int[2][3]> && vstd::swappable<counted>);

// Rejected, as an unsatisfied constraint: const operands, rvalues, arrays of different extents
using swap_type = decltype(vstd::ranges::swap);
static_assert(!vstd::swappable<const int>);
static_assert(!vstd::invocable<swap_type, int, int>);
static_assert(!vstd::invocable<swap_type, int (&)[2], int (&)[3]>);
// end::swap[]

int main()
{
    // tag::swap[]
    // Two lvalues of one type, through a temporary
    int i {1};
    int j {2};
    vstd::ranges::swap(i, j);
    std::printf("i = %d, j = %d\n", i, j);

    // Arrays, element by element
    int a[2][2] {{1, 2}, {3, 4}};
    int b[2][2] {{5, 6}, {7, 8}};
    vstd::ranges::swap(a, b);
    std::printf("a[1][1] = %d, b[1][1] = %d\n", a[1][1], b[1][1]);

    // vstd::array, with the swap of <vlibcpp/array.hpp>
    vstd::array<int, 3> x {1, 2, 3};
    vstd::array<int, 3> y {4, 5, 6};
    vstd::ranges::swap(x, y);
    std::printf("x[0] = %d, y[0] = %d\n", x[0], y[0]);

    // The hidden friend
    counted c {10, 0};
    counted d {20, 0};
    vstd::ranges::swap(c, d);
    std::printf("c.value = %d, c.swaps = %d\n", c.value, c.swaps);
    // end::swap[]

    if (i != 2 || j != 1 || a[0][0] != 5 || a[1][1] != 8 || b[0][0] != 1 || b[1][1] != 4)
    {
        return 1;
    }

    if (x[0] != 4 || x[2] != 6 || y[0] != 1 || y[2] != 3)
    {
        return 1;
    }

    if (c.value != 20 || d.value != 10 || c.swaps != 1 || d.swaps != 1)
    {
        return 1;
    }

    return 0;
}
