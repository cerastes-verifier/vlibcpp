// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/array.hpp>
#include <cstdio>

int main()
{
    // tag::basic[]
    // Aggregate initialization
    vstd::array<int, 4> a {{10, 20, 30, 40}};

    // Class template argument deduction: vstd::array<int, 3>
    vstd::array b {1, 2, 3};

    std::printf("a.size() = %zu, b.size() = %zu\n", a.size(), b.size());

    // Element access: operator[], at, front, back and data
    std::printf("a[1] = %d, a.at(2) = %d, a.front() = %d, a.back() = %d\n", a[1], a.at(2), a.front(), a.back());
    a[0] = 11;
    std::printf("a.data()[0] = %d\n", a.data()[0]);

    // Iteration
    int sum {0};
    for (const int x : a)
    {
        sum += x;
    }
    std::printf("sum = %d\n", sum);

    std::printf("reversed:");
    for (auto it {a.rbegin()}; it != a.rend(); ++it)
    {
        std::printf(" %d", *it);
    }
    std::printf("\n");

    // fill
    b.fill(7);
    std::printf("after fill: %d %d %d\n", b[0], b[1], b[2]);

    // Comparison
    const vstd::array c {7, 7, 7};
    const vstd::array d {7, 7, 8};
    std::printf("b == c: %d, c < d: %d\n", static_cast<int>(b == c), static_cast<int>(c < d));
    // end::basic[]

    if (sum != 101 || !(b == c) || !(c < d) || a.at(2) != 30)
    {
        return 1;
    }

    return 0;
}
