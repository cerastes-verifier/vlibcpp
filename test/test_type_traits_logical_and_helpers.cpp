// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// integral_constant, bool_constant, true_type and false_type, and the logical operations conjunction, disjunction and
// negation: the members and conversions of the helper class, that the traits derive from bool_constant (std cannot tell
// this), that vstd's types are not std's, the short-circuiting of conjunction and disjunction (an argument after the
// deciding one is not instantiated) and that their result is the deciding argument type itself.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"

#include <cstddef>
#include <type_traits>
#include <version>

namespace {

enum class colour
{
    red,
    green
};

struct point
{
    int x;
    int y;
};

// An argument that must not be instantiated: instantiating it is an error.
template <typename T>
struct hard_error : vstd::true_type
{
    static_assert(!std::is_same_v<T, T>, "hard_error was instantiated");
};

// Arguments with their own tag, to tell which one the result derives from.
template <int Tag>
struct tagged_true : vstd::true_type
{
    static constexpr int tag {Tag};
};

template <int Tag>
struct tagged_false : vstd::false_type
{
    static constexpr int tag {Tag};
};

// A type with a value that is not a bool: it converts to bool.
template <int V>
struct int_value
{
    static constexpr int value {V};
};

// integral_constant.
static_assert(std::is_same_v<vstd::integral_constant<int, 3>::value_type, int>);
static_assert(std::is_same_v<vstd::integral_constant<int, 3>::type, vstd::integral_constant<int, 3>>);
static_assert(vstd::integral_constant<int, 3>::value == 3);
static_assert(std::is_same_v<decltype(vstd::integral_constant<int, 3>::value), const int>);
static_assert(vstd::integral_constant<int, 3> {} == 3);
static_assert(vstd::integral_constant<int, 3> {}() == 3);
static_assert(std::is_same_v<decltype(vstd::integral_constant<int, 3> {}()), int>);
static_assert(static_cast<int>(vstd::integral_constant<int, -7> {}) == -7);
static_assert(vstd::integral_constant<unsigned long, 7U>::value == 7U);
static_assert(vstd::integral_constant<char, 'x'>::value == 'x');
static_assert(vstd::integral_constant<colour, colour::green>::value == colour::green);
static_assert(vstd::integral_constant<std::size_t, 5U> {}() == 5U);
static_assert(vstd::integral_constant<point, point {1, 2}>::value.y == 2);
static_assert(vstd::integral_constant<bool, true>::value);
static_assert(vstd::integral_constant<int*, nullptr>::value == nullptr);
static_assert(noexcept(vstd::integral_constant<int, 3> {}()));
static_assert(noexcept(static_cast<int>(vstd::integral_constant<int, 3> {})));
static_assert(vstd::is_empty_v<vstd::integral_constant<int, 3>>);
static_assert(vstd::is_standard_layout_v<vstd::integral_constant<int, 3>>);
static_assert(vstd::is_default_constructible_v<vstd::integral_constant<int, 3>>);
static_assert(vstd::is_copy_constructible_v<vstd::integral_constant<int, 3>>);
static_assert(vstd::is_nothrow_move_constructible_v<vstd::integral_constant<int, 3>>);
static_assert(vstd::is_class_v<vstd::integral_constant<int, 3>>);
static_assert(!std::is_same_v<vstd::integral_constant<int, 3>, vstd::integral_constant<int, 4>>);
static_assert(!std::is_same_v<vstd::integral_constant<int, 3>, vstd::integral_constant<long, 3>>);

// The conversion lets a constant be used where its value is wanted, also as a template argument.
static_assert(std::integral_constant<int, vstd::integral_constant<int, 9> {}>::value == 9);
static_assert(sizeof(int[vstd::integral_constant<int, 3> {}]) == 3 * sizeof(int));

// bool_constant, true_type and false_type.
static_assert(std::is_same_v<vstd::bool_constant<true>, vstd::integral_constant<bool, true>>);
static_assert(std::is_same_v<vstd::bool_constant<false>, vstd::integral_constant<bool, false>>);
static_assert(std::is_same_v<vstd::true_type, vstd::integral_constant<bool, true>>);
static_assert(std::is_same_v<vstd::false_type, vstd::integral_constant<bool, false>>);
static_assert(std::is_same_v<vstd::true_type, vstd::bool_constant<true>>);
static_assert(vstd::true_type::value);
static_assert(!vstd::false_type::value);
static_assert(vstd::true_type {});
static_assert(!vstd::false_type {});
static_assert(vstd::true_type {}() && !vstd::false_type {}());
static_assert(std::is_same_v<vstd::true_type::type, vstd::true_type>);
static_assert(std::is_same_v<vstd::true_type::value_type, bool>);
static_assert(!std::is_same_v<vstd::true_type, std::true_type>);
static_assert(!std::is_same_v<vstd::false_type, std::false_type>);
static_assert(!std::is_same_v<vstd::integral_constant<int, 3>, std::integral_constant<int, 3>>);
static_assert(!std::is_base_of_v<std::true_type, vstd::true_type>);
static_assert(!std::is_convertible_v<vstd::true_type, std::true_type>);
static_assert(!std::is_base_of_v<std::true_type, vstd::is_integral<int>>);

// The unary traits derive from bool_constant of their answer; rank, extent and alignment_of from integral_constant of
// std::size_t.
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_integral<int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_integral<double>>);
static_assert(std::is_base_of_v<vstd::bool_constant<true>, vstd::is_integral<int>>);
static_assert(!std::is_base_of_v<vstd::false_type, vstd::is_integral<int>>);
static_assert(std::is_same_v<vstd::is_integral<int>::type, vstd::true_type>);
static_assert(std::is_same_v<vstd::is_integral<double>::type, vstd::false_type>);
static_assert(std::is_same_v<vstd::is_integral<int>::value_type, bool>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_class<point>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_same<int, int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_same<int, long>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_constructible<int, int>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_swappable<int>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_nothrow_destructible<int>>);
static_assert(std::is_base_of_v<vstd::integral_constant<std::size_t, 2U>, vstd::rank<int[1][2]>>);
static_assert(std::is_base_of_v<vstd::integral_constant<std::size_t, 5U>, vstd::extent<int[5]>>);
static_assert(std::is_base_of_v<vstd::integral_constant<std::size_t, alignof(int)>, vstd::alignment_of<int>>);
static_assert(vstd::is_empty_v<vstd::is_integral<int>>);

// negation
static_assert(std::is_base_of_v<vstd::false_type, vstd::negation<vstd::true_type>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::negation<vstd::false_type>>);
static_assert(std::is_base_of_v<vstd::bool_constant<false>, vstd::negation<vstd::is_integral<int>>>);
static_assert(vstd::negation<vstd::false_type>::value);
static_assert(!vstd::negation<tagged_true<1>>::value);
static_assert(vstd::negation_v<vstd::is_void<int>>);
static_assert(!vstd::negation_v<vstd::is_void<void>>);
static_assert(std::is_same_v<decltype(vstd::negation_v<vstd::true_type>), const bool>);
static_assert(!vstd::negation<int_value<5>>::value);
static_assert(vstd::negation<int_value<0>>::value);
static_assert(vstd::negation<std::false_type>::value);
static_assert(!vstd::negation<std::true_type>::value);
static_assert(std::is_same_v<vstd::negation<vstd::true_type>::type, vstd::false_type>);
static_assert(std::is_same_v<vstd::negation<vstd::negation<vstd::true_type>>::type, vstd::true_type>);

// conjunction
static_assert(std::is_base_of_v<vstd::true_type, vstd::conjunction<>>);
static_assert(vstd::conjunction<>::value);
static_assert(vstd::conjunction_v<>);
static_assert(std::is_base_of_v<tagged_true<1>, vstd::conjunction<tagged_true<1>>>);
static_assert(std::is_base_of_v<tagged_true<2>, vstd::conjunction<tagged_true<1>, tagged_true<2>>>);
static_assert(std::is_base_of_v<tagged_true<3>, vstd::conjunction<tagged_true<1>, tagged_true<2>, tagged_true<3>>>);
static_assert(vstd::conjunction<tagged_true<1>, tagged_true<2>, tagged_true<3>>::tag == 3);
static_assert(std::is_base_of_v<tagged_false<2>, vstd::conjunction<tagged_true<1>, tagged_false<2>, tagged_true<3>>>);
static_assert(vstd::conjunction<tagged_true<1>, tagged_false<2>, tagged_true<3>>::tag == 2);
static_assert(vstd::conjunction<tagged_false<1>, tagged_false<2>>::tag == 1);
static_assert(!vstd::conjunction<tagged_true<1>, tagged_false<2>>::value);
static_assert(vstd::conjunction<tagged_true<1>, tagged_true<2>>::value);
static_assert(!std::is_base_of_v<tagged_true<1>, vstd::conjunction<tagged_true<1>, tagged_true<2>>>);
static_assert(vstd::conjunction_v<vstd::true_type, vstd::is_integral<int>, vstd::is_signed<int>>);
static_assert(!vstd::conjunction_v<vstd::true_type, vstd::is_integral<int>, vstd::is_unsigned<int>>);
static_assert(std::is_same_v<decltype(vstd::conjunction_v<vstd::true_type>), const bool>);
static_assert(vstd::conjunction_v<std::true_type, vstd::true_type>);
static_assert(!vstd::conjunction_v<std::true_type, std::false_type>);
// A value that is not a bool: the result derives from that argument, and conjunction_v is a bool.
static_assert(vstd::conjunction<int_value<2>>::value == 2);
static_assert(std::is_base_of_v<int_value<2>, vstd::conjunction<int_value<2>>>);
static_assert(vstd::conjunction_v<int_value<2>>);
static_assert(!vstd::conjunction_v<int_value<0>>);
static_assert(vstd::conjunction<int_value<7>, int_value<2>>::value == 2);
static_assert(vstd::conjunction<int_value<0>, int_value<2>>::value == 0);
// Short-circuit: nothing after the deciding argument is instantiated (hard_error<..> would fail a static_assert).
static_assert(!vstd::conjunction<vstd::false_type, hard_error<int>>::value);
static_assert(!vstd::conjunction_v<vstd::false_type, hard_error<int>>);
static_assert(!vstd::conjunction<vstd::true_type, vstd::false_type, hard_error<int>, hard_error<long>>::value);
static_assert(std::is_base_of_v<vstd::false_type, vstd::conjunction<vstd::false_type, hard_error<int>>>);
// The type that is the result is a complete class: it can be instantiated though the rest is not.
static_assert(sizeof(vstd::conjunction<vstd::false_type, hard_error<char>>) >= 1U);

// disjunction
static_assert(std::is_base_of_v<vstd::false_type, vstd::disjunction<>>);
static_assert(!vstd::disjunction<>::value);
static_assert(!vstd::disjunction_v<>);
static_assert(std::is_base_of_v<tagged_false<1>, vstd::disjunction<tagged_false<1>>>);
static_assert(std::is_base_of_v<tagged_false<2>, vstd::disjunction<tagged_false<1>, tagged_false<2>>>);
static_assert(vstd::disjunction<tagged_false<1>, tagged_false<2>, tagged_false<3>>::tag == 3);
static_assert(std::is_base_of_v<tagged_true<2>, vstd::disjunction<tagged_false<1>, tagged_true<2>, tagged_true<3>>>);
static_assert(vstd::disjunction<tagged_false<1>, tagged_true<2>, tagged_true<3>>::tag == 2);
static_assert(vstd::disjunction<tagged_true<1>, tagged_true<2>>::tag == 1);
static_assert(vstd::disjunction<tagged_false<1>, tagged_true<2>>::value);
static_assert(!vstd::disjunction<tagged_false<1>, tagged_false<2>>::value);
static_assert(vstd::disjunction_v<vstd::false_type, vstd::is_integral<int>, vstd::is_signed<int>>);
static_assert(!vstd::disjunction_v<vstd::false_type, vstd::is_integral<double>>);
static_assert(std::is_same_v<decltype(vstd::disjunction_v<vstd::true_type>), const bool>);
static_assert(vstd::disjunction_v<std::false_type, vstd::true_type>);
static_assert(vstd::disjunction<int_value<0>, int_value<3>>::value == 3);
static_assert(vstd::disjunction<int_value<5>, int_value<3>>::value == 5);
static_assert(vstd::disjunction_v<int_value<3>>);
static_assert(vstd::disjunction<vstd::true_type, hard_error<int>>::value);
static_assert(vstd::disjunction_v<vstd::true_type, hard_error<int>>);
static_assert(vstd::disjunction<vstd::false_type, vstd::true_type, hard_error<int>, hard_error<long>>::value);
static_assert(std::is_base_of_v<vstd::true_type, vstd::disjunction<vstd::true_type, hard_error<int>>>);
static_assert(!vstd::disjunction_v<vstd::false_type, vstd::false_type>);
static_assert(sizeof(vstd::disjunction<vstd::true_type, hard_error<char>>) >= 1U);

// The logical operations compose, as the standard's example does (and a dependent static_assert would fire if not).
template <typename... Ts>
struct all_integral : vstd::conjunction<vstd::is_integral<Ts>...>
{
};

static_assert(all_integral<>::value);
static_assert(all_integral<int, long, char>::value);
static_assert(!all_integral<int, double, hard_error<int>>::value);

template <typename... Ts>
struct any_pointer : vstd::disjunction<vstd::is_pointer<Ts>...>
{
};

static_assert(!any_pointer<>::value);
static_assert(any_pointer<int, int*, hard_error<int>>::value);

// conjunction and disjunction as template arguments' constraints.
template <typename T>
requires vstd::conjunction_v<vstd::is_integral<T>, vstd::negation<vstd::is_same<T, bool>>>
constexpr int classify(T)
{
    return 1;
}

constexpr int classify(bool)
{
    return 2;
}

static_assert(classify(3) == 1);
static_assert(classify(true) == 2);

} // namespace

int main()
{
    // At run time: the value, the conversion and the call operator.
    constexpr vstd::integral_constant<int, 5> five {};
    VLIBCPP_TEST_EQ(five.value, 5);
    VLIBCPP_TEST_EQ(static_cast<int>(five), 5);
    VLIBCPP_TEST_EQ(five(), 5);

    const int copy {five};
    VLIBCPP_TEST_EQ(copy, 5);

    int sum {0};

    for (int i {0}; i < vstd::integral_constant<int, 4> {}; ++i)
    {
        sum += i;
    }

    VLIBCPP_TEST_EQ(sum, 6);

    vstd::true_type yes;
    vstd::false_type no;

    if (yes)
    {
        sum = 100;
    }

    if (no)
    {
        sum = 200;
    }

    VLIBCPP_TEST_EQ(sum, 100);
    VLIBCPP_TEST(yes() && !no());
    VLIBCPP_TEST((vstd::conjunction_v<vstd::true_type, vstd::is_integral<int>>));
    VLIBCPP_TEST(!vstd::disjunction<>::value);

    // The object of the class can be passed by value as a tag: its type carries the value.
    VLIBCPP_TEST((std::is_same_v<decltype(vstd::bool_constant<(sizeof(int) >= 4U)> {}), vstd::true_type>));

    return vlibcpp_test::report_errors();
}
