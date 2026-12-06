// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Explicit instantiations of vstd::array, so that every member function is compiled for element types whose == is built
// in (an integer, an enumeration, a pointer), for a class without ==, and for arrays of no elements, whether or not
// another test calls it.  scripts/check_contracts.sh runs cerastes's front end over this file too, which type-checks
// every contract in each of these instances.

#include <vlibcpp/array.hpp>
#include "lightweight_test.hpp"

#include <string>

namespace {

enum class colour
{
    red,
    green
};

struct no_equality
{
    int v;
};

struct no_default
{
    explicit no_default(int x) : v {x}
    {
    }

    int v;
};

} // namespace

template struct vstd::array<int, 3>;
template struct vstd::array<unsigned char, 1>;
template struct vstd::array<colour, 2>;
template struct vstd::array<int*, 2>;
template struct vstd::array<no_equality, 2>;
template struct vstd::array<std::string, 2>;
template struct vstd::array<int, 0>;
template struct vstd::array<no_equality, 0>;
template struct vstd::array<no_default, 0>;

int main()
{
    vstd::array<colour, 2> a {colour::red, colour::green};
    a.fill(colour::green);
    VLIBCPP_TEST(a[0] == colour::green);
    VLIBCPP_TEST(a[1] == colour::green);

    vstd::array<no_equality, 2> b {{{1}, {2}}};
    vstd::array<no_equality, 2> c {{{3}, {4}}};
    b.swap(c);
    VLIBCPP_TEST_EQ(b[0].v, 3);
    VLIBCPP_TEST_EQ(c[1].v, 2);

    return vlibcpp_test::report_errors();
}
