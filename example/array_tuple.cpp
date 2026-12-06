// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/array.hpp>
#include <cstdio>
#include <tuple>
#include <type_traits>

int main()
{
    // tag::tuple[]
    vstd::array<int, 3> a {{1, 2, 3}};

    // Structured bindings
    auto& [x, y, z] = a;
    y = 20;
    std::printf("x = %d, y = %d, z = %d\n", x, y, z);

    // get<I> and the tuple interface
    std::printf("get<2> = %d, tuple_size = %zu\n", vstd::get<2>(a), std::tuple_size<vstd::array<int, 3>>::value);
    static_assert(std::is_same_v<std::tuple_element_t<1, vstd::array<int, 3>>, int>);

    // to_array copies a built-in array
    const int raw[] {4, 5, 6};
    const auto copy {vstd::to_array(raw)};
    static_assert(std::is_same_v<decltype(copy), const vstd::array<int, 3>>);

    // and moves the elements of a temporary one
    const auto from_temporary {vstd::to_array({7, 8})};
    std::printf("copy[2] = %d, from_temporary[1] = %d\n", copy[2], from_temporary[1]);

    // swap
    vstd::array<int, 3> b {{9, 9, 9}};
    swap(a, b);
    std::printf("after swap: a[0] = %d, b[1] = %d\n", a[0], b[1]);
    // end::tuple[]

    if (a[0] != 9 || b[1] != 20 || copy[2] != 6 || from_temporary[1] != 8 || vstd::get<2>(b) != 3)
    {
        return 1;
    }

    return 0;
}
