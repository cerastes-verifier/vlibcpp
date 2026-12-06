// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Explicit instantiations of vstd::integral_constant, so that every member function is compiled whether or not another
// test calls it, for the value types of every kind: an integer, a bool, an enumeration and a structural class type that
// has no operator==.  scripts/check_contracts.sh runs cerastes's front end over this file too, which type-checks the
// contract of each member in each of these instances.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"

#include <cstddef>

namespace {

enum class colour
{
    red,
    green
};

// A structural class type with no operator==: the contract of integral_constant must not apply == to it.
struct no_equality
{
    int v;
};

} // namespace

template struct vstd::integral_constant<int, 3>;
template struct vstd::integral_constant<bool, true>;
template struct vstd::integral_constant<bool, false>;
template struct vstd::integral_constant<unsigned long, 7U>;
template struct vstd::integral_constant<char, 'a'>;
template struct vstd::integral_constant<std::size_t, 0U>;
template struct vstd::integral_constant<colour, colour::green>;
template struct vstd::integral_constant<int*, nullptr>;
template struct vstd::integral_constant<no_equality, no_equality {5}>;

int main()
{
    constexpr vstd::integral_constant<int, 3> three {};
    constexpr vstd::integral_constant<colour, colour::green> green {};
    constexpr vstd::integral_constant<no_equality, no_equality {5}> five {};

    VLIBCPP_TEST_EQ(three(), 3);
    VLIBCPP_TEST_EQ(static_cast<int>(three), 3);
    VLIBCPP_TEST(green() == colour::green);
    VLIBCPP_TEST_EQ(five().v, 5);
    VLIBCPP_TEST(vstd::true_type {}());
    VLIBCPP_TEST(!vstd::false_type {}());
    VLIBCPP_TEST_EQ((vstd::integral_constant<unsigned long, 7U> {}()), 7UL);
    VLIBCPP_TEST_EQ((vstd::integral_constant<char, 'a'> {}()), 'a');

    return vlibcpp_test::report_errors();
}
