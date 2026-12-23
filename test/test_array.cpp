// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// vstd::array: the types, the initialization and the members, at run time and in constant evaluation.  Every check
// here also holds for std::array (what vlibcpp chooses itself is in test_array_vstd.cpp).

#include <vlibcpp/array.hpp>
#include "check.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <memory>
#include <ranges>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace {

struct point
{
    int x;
    int y;
};

struct no_equality
{
    int v;
};

// Member types

using int3 = vstd::array<int, 3>;

static_assert(std::is_same_v<int3::value_type, int>);
static_assert(std::is_same_v<int3::pointer, int*>);
static_assert(std::is_same_v<int3::const_pointer, const int*>);
static_assert(std::is_same_v<int3::reference, int&>);
static_assert(std::is_same_v<int3::const_reference, const int&>);
static_assert(std::is_same_v<int3::size_type, std::size_t>);
static_assert(std::is_same_v<int3::difference_type, std::ptrdiff_t>);
static_assert(std::is_same_v<int3::reverse_iterator, std::reverse_iterator<int3::iterator>>);
static_assert(std::is_same_v<int3::const_reverse_iterator, std::reverse_iterator<int3::const_iterator>>);
static_assert(std::is_same_v<std::iterator_traits<int3::iterator>::value_type, int>);
static_assert(std::is_same_v<std::iterator_traits<int3::const_iterator>::value_type, int>);
static_assert(std::is_same_v<std::iter_reference_t<int3::iterator>, int&>);
static_assert(std::is_same_v<std::iter_reference_t<int3::const_iterator>, const int&>);

using string2 = vstd::array<std::string, 2>;

static_assert(std::is_same_v<string2::value_type, std::string>);
static_assert(std::is_same_v<string2::reference, std::string&>);
static_assert(std::is_same_v<string2::const_pointer, const std::string*>);

// Aggregate, layout, structural

static_assert(std::is_aggregate_v<int3>);
static_assert(std::is_aggregate_v<vstd::array<int, 0>>);
static_assert(std::is_aggregate_v<string2>);
static_assert(std::is_trivially_copyable_v<int3>);
static_assert(std::is_trivially_copyable_v<vstd::array<point, 4>>);
static_assert(std::is_standard_layout_v<int3>);
static_assert(std::is_standard_layout_v<vstd::array<point, 4>>);
static_assert(!std::is_trivially_copyable_v<string2>);
static_assert(std::is_copy_constructible_v<string2>);
static_assert(std::is_nothrow_move_constructible_v<string2>);
static_assert(std::is_trivially_default_constructible_v<int3>);
static_assert(sizeof(int3) == sizeof(int) * 3U);
static_assert(sizeof(vstd::array<char, 7>) == 7U);
static_assert(sizeof(vstd::array<point, 5>) == sizeof(point) * 5U);
static_assert(sizeof(vstd::array<double, 2>) == sizeof(double) * 2U);

template <vstd::array<int, 3> A>
constexpr int sum_of_parameter()
{
    return A[0] + A[1] + A[2];
}

static_assert(sum_of_parameter<vstd::array<int, 3> {1, 2, 3}>() == 6);
static_assert(std::is_same_v<std::integral_constant<int, sum_of_parameter<vstd::array<int, 3> {4, 5, 6}>()>,
                             std::integral_constant<int, 15>>);

template <vstd::array<int, 2> A>
struct holder
{
    static constexpr int first {A[0]};
    static constexpr int second {A[1]};
};

static_assert(std::is_same_v<holder<vstd::array<int, 2> {1, 2}>, holder<vstd::array<int, 2> {1, 2}>>);
static_assert(!std::is_same_v<holder<vstd::array<int, 2> {1, 2}>, holder<vstd::array<int, 2> {1, 3}>>);
static_assert(holder<vstd::array<int, 2> {7, 8}>::second == 8);

// noexcept, where the interface says so

static_assert(noexcept(std::declval<int3&>().begin()));
static_assert(noexcept(std::declval<const int3&>().begin()));
static_assert(noexcept(std::declval<int3&>().end()));
static_assert(noexcept(std::declval<const int3&>().end()));
static_assert(noexcept(std::declval<int3&>().rbegin()));
static_assert(noexcept(std::declval<const int3&>().rbegin()));
static_assert(noexcept(std::declval<int3&>().rend()));
static_assert(noexcept(std::declval<const int3&>().rend()));
static_assert(noexcept(std::declval<const int3&>().cbegin()));
static_assert(noexcept(std::declval<const int3&>().cend()));
static_assert(noexcept(std::declval<const int3&>().crbegin()));
static_assert(noexcept(std::declval<const int3&>().crend()));
static_assert(noexcept(std::declval<const int3&>().size()));
static_assert(noexcept(std::declval<const int3&>().max_size()));
static_assert(noexcept(std::declval<const int3&>().empty()));
static_assert(noexcept(std::declval<int3&>().data()));
static_assert(noexcept(std::declval<const int3&>().data()));
static_assert(noexcept(std::declval<int3&>().swap(std::declval<int3&>())));

// A swap that may throw makes array's swap (member and non-member) potentially throwing.
struct may_throw_swap
{
    int v;

    friend void swap(may_throw_swap& x, may_throw_swap& y) noexcept(false)
    {
        std::swap(x.v, y.v);
    }
};

static_assert(std::is_swappable_v<may_throw_swap>);
static_assert(!std::is_nothrow_swappable_v<may_throw_swap>);

using may_throw2 = vstd::array<may_throw_swap, 2>;

static_assert(!noexcept(std::declval<may_throw2&>().swap(std::declval<may_throw2&>())));
static_assert(noexcept(std::declval<vstd::array<point, 2>&>().swap(std::declval<vstd::array<point, 2>&>())));

// Constant evaluation of every member

constexpr bool constant_members()
{
    vstd::array<int, 5> a {1, 2, 3, 4, 5};
    const vstd::array<int, 5>& ca {a};
    bool ok {true};

    ok = ok && a.size() == 5U && a.max_size() == 5U && !a.empty();
    ok = ok && a[0] == 1 && a[4] == 5 && ca[2] == 3;
    ok = ok && a.at(1) == 2 && ca.at(3) == 4;
    ok = ok && a.front() == 1 && a.back() == 5 && ca.front() == 1 && ca.back() == 5;
    ok = ok && a.data() == &a[0] && ca.data() == &ca[0] && a.data()[2] == 3;
    ok = ok && a.end() - a.begin() == 5 && ca.end() - ca.begin() == 5;
    ok = ok && a.cend() - a.cbegin() == 5;
    ok = ok && *a.begin() == 1 && *(a.end() - 1) == 5 && *ca.cbegin() == 1;
    ok = ok && *a.rbegin() == 5 && *(a.rend() - 1) == 1 && *ca.rbegin() == 5 && *ca.crbegin() == 5;
    ok = ok && a.rend() - a.rbegin() == 5 && ca.crend() - ca.crbegin() == 5 && ca.rend() - ca.rbegin() == 5;

    a[0] = 10;
    a.at(1) = 20;
    a.front() += 1;
    a.back() = 50;
    *a.data() += 100;
    a.data()[2] = 30;
    *a.rbegin() += 1;
    ok = ok && a[0] == 111 && a[1] == 20 && a[2] == 30 && a[3] == 4 && a[4] == 51;

    for (int& e : a)
    {
        e = 7;
    }

    int sum {0};

    for (int e : ca)
    {
        sum += e;
    }

    ok = ok && sum == 35;

    vstd::array<int, 5> b {};
    b.fill(9);
    ok = ok && b[0] == 9 && b[4] == 9;
    a.swap(b);
    ok = ok && a[0] == 9 && b[0] == 7 && a[4] == 9 && b[4] == 7;

    b = a;
    b[2] = 0;
    ok = ok && a[2] == 9 && b[2] == 0;

    return ok;
}

static_assert(constant_members());

constexpr bool constant_initialization()
{
    constexpr vstd::array<int, 4> full {1, 2, 3, 4};
    constexpr vstd::array<int, 4> partial {1, 2};
    constexpr vstd::array<int, 4> empty_init {};
    constexpr vstd::array<int, 4> eq_init = {{5, 6}};

    return full[3] == 4 && partial[1] == 2 && partial[2] == 0 && partial[3] == 0 && empty_init[0] == 0 &&
           empty_init[3] == 0 && eq_init[1] == 6 && eq_init[2] == 0;
}

static_assert(constant_initialization());

constexpr vstd::array<int, 3> constant_global {3, 2, 1};

static_assert(constant_global.size() == 3U);
static_assert(constant_global.front() == 3);
static_assert(constant_global.back() == 1);
static_assert(constant_global.at(1) == 2);
static_assert(*constant_global.begin() == 3);
static_assert(*constant_global.rbegin() == 1);
static_assert(constant_global.data()[1] == 2);
static_assert(constant_global.end() - constant_global.begin() == 3);

// Run-time checks

TEST(array, initialization)
{
    const int3 full {1, 2, 3};
    CHECK_EQ_INT(full[0], 1);
    CHECK_EQ_INT(full[1], 2);
    CHECK_EQ_INT(full[2], 3);

    const vstd::array<int, 5> partial {7, 8};
    CHECK_EQ_INT(partial[0], 7);
    CHECK_EQ_INT(partial[1], 8);
    CHECK_EQ_INT(partial[2], 0);
    CHECK_EQ_INT(partial[3], 0);
    CHECK_EQ_INT(partial[4], 0);

    const vstd::array<int, 4> value_initialized {};
    for (int e : value_initialized)
    {
        CHECK_EQ_INT(e, 0);
    }

    // Brace elision, and the explicit inner braces
    const vstd::array<int, 3> elided = {4, 5, 6};
    const vstd::array<int, 3> explicit_braces = {{4, 5, 6}};
    CHECK_EQ_INT(elided[2], 6);
    CHECK_EQ_INT(explicit_braces[0], 4);

    const vstd::array<point, 2> points {{{1, 2}, {3, 4}}};
    CHECK_EQ_INT(points[0].x, 1);
    CHECK_EQ_INT(points[0].y, 2);
    CHECK_EQ_INT(points[1].x, 3);
    CHECK_EQ_INT(points[1].y, 4);

    const vstd::array<point, 3> partial_points {{{1, 2}}};
    CHECK_EQ_INT(partial_points[0].y, 2);
    CHECK_EQ_INT(partial_points[2].x, 0);

    const vstd::array<std::string, 3> strings {"a", "bc"};
    CHECK_EQ_STR(strings[0], "a");
    CHECK_EQ_STR(strings[1], "bc");
    CHECK(strings[2].empty());

    // Copy and assignment
    int3 copy {full};
    CHECK_EQ_INT(copy[1], 2);
    copy[1] = 20;
    CHECK_EQ_INT(full[1], 2);
    copy = full;
    CHECK_EQ_INT(copy[1], 2);

    const int3 moved {std::move(copy)};
    CHECK_EQ_INT(moved[2], 3);
}

TEST(array, size_and_empty)
{
    const int3 a {1, 2, 3};
    CHECK_EQ_SIZE(a.size(), 3U);
    CHECK_EQ_SIZE(a.max_size(), 3U);
    CHECK(!a.empty());

    const vstd::array<char, 1> one {'x'};
    CHECK_EQ_SIZE(one.size(), 1U);
    CHECK(!one.empty());

    const vstd::array<int, 1000> big {};
    CHECK_EQ_SIZE(big.size(), 1000U);
    CHECK_EQ_SIZE(big.max_size(), 1000U);
    CHECK_EQ_SIZE(sizeof(big), sizeof(int) * 1000U);

    static_assert(std::is_same_v<decltype(a.size()), std::size_t>);
    static_assert(std::is_same_v<decltype(a.max_size()), std::size_t>);
    static_assert(std::is_same_v<decltype(a.empty()), bool>);
}

TEST(array, element_access)
{
    vstd::array<int, 4> a {10, 20, 30, 40};
    const vstd::array<int, 4>& ca {a};

    static_assert(std::is_same_v<decltype(a[0]), int&>);
    static_assert(std::is_same_v<decltype(ca[0]), const int&>);
    static_assert(std::is_same_v<decltype(a.at(0)), int&>);
    static_assert(std::is_same_v<decltype(ca.at(0)), const int&>);
    static_assert(std::is_same_v<decltype(a.front()), int&>);
    static_assert(std::is_same_v<decltype(ca.front()), const int&>);
    static_assert(std::is_same_v<decltype(a.back()), int&>);
    static_assert(std::is_same_v<decltype(ca.back()), const int&>);
    static_assert(std::is_same_v<decltype(a.data()), int*>);
    static_assert(std::is_same_v<decltype(ca.data()), const int*>);

    CHECK_EQ_INT(a[0], 10);
    CHECK_EQ_INT(a[3], 40);
    CHECK_EQ_INT(ca[1], 20);
    CHECK_EQ_INT(a.at(2), 30);
    CHECK_EQ_INT(ca.at(3), 40);
    CHECK_EQ_INT(a.front(), 10);
    CHECK_EQ_INT(a.back(), 40);
    CHECK_EQ_INT(ca.front(), 10);
    CHECK_EQ_INT(ca.back(), 40);

    // The references are to the elements themselves, which are contiguous.
    CHECK_EQ_PTR(&a[0], a.data());
    CHECK_EQ_PTR(&a[3], a.data() + 3);
    CHECK_EQ_PTR(&a.at(1), &a[1]);
    CHECK_EQ_PTR(&a.front(), &a[0]);
    CHECK_EQ_PTR(&a.back(), &a[3]);
    CHECK_EQ_PTR(ca.data(), a.data());
    CHECK_EQ_PTR(&ca[2], &a[2]);

    a[1] = 21;
    a.at(2) = 31;
    a.front() = 11;
    a.back() = 41;
    CHECK_EQ_INT(a[0], 11);
    CHECK_EQ_INT(a[1], 21);
    CHECK_EQ_INT(a[2], 31);
    CHECK_EQ_INT(a[3], 41);

    a.data()[0] = 12;
    *(a.data() + 3) = 42;
    CHECK_EQ_INT(ca.front(), 12);
    CHECK_EQ_INT(ca.back(), 42);

    // One element: front and back are the same object.
    vstd::array<int, 1> one {5};
    CHECK_EQ_PTR(&one.front(), &one.back());
    CHECK_EQ_INT(one.front(), 5);
}

TEST(array, at_throws)
{
    vstd::array<int, 3> a {1, 2, 3};
    const vstd::array<int, 3>& ca {a};

    bool threw {false};

    try
    {
        static_cast<void>(a.at(3));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    CHECK(threw);

    threw = false;

    try
    {
        static_cast<void>(ca.at(3));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    CHECK(threw);

    threw = false;

    try
    {
        static_cast<void>(a.at(static_cast<std::size_t>(-1)));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    CHECK(threw);

    threw = false;

    try
    {
        static_cast<void>(ca.at(1000U));
    }
    catch (const std::exception& e)
    {
        threw = dynamic_cast<const std::out_of_range*>(&e) != nullptr;
    }

    CHECK(threw);

    // In range: no exception, for the first and the last index.
    threw = false;

    try
    {
        CHECK_EQ_INT(a.at(0), 1);
        CHECK_EQ_INT(a.at(2), 3);
        CHECK_EQ_INT(ca.at(0), 1);
        CHECK_EQ_INT(ca.at(2), 3);
    }
    catch (...)
    {
        threw = true;
    }

    CHECK(!threw);

    // A single element
    vstd::array<int, 1> one {9};
    threw = false;

    try
    {
        static_cast<void>(one.at(1));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    CHECK(threw);
    CHECK_EQ_INT(one.at(0), 9);
}

TEST(array, fill_and_swap)
{
    vstd::array<int, 4> a {1, 2, 3, 4};
    a.fill(8);
    for (int e : a)
    {
        CHECK_EQ_INT(e, 8);
    }

    vstd::array<int, 4> b {5, 6, 7, 9};
    a.swap(b);
    CHECK_EQ_INT(a[0], 5);
    CHECK_EQ_INT(a[3], 9);
    CHECK_EQ_INT(b[0], 8);
    CHECK_EQ_INT(b[3], 8);

    a.swap(a);
    CHECK_EQ_INT(a[1], 6);

    vstd::array<std::string, 2> s {"one", "two"};
    vstd::array<std::string, 2> t {"three", "four"};
    s.swap(t);
    CHECK_EQ_STR(s[0], "three");
    CHECK_EQ_STR(s[1], "four");
    CHECK_EQ_STR(t[0], "one");
    CHECK_EQ_STR(t[1], "two");

    s.fill("x");
    CHECK_EQ_STR(s[0], "x");
    CHECK_EQ_STR(s[1], "x");

    vstd::array<may_throw_swap, 2> x {{{1}, {2}}};
    vstd::array<may_throw_swap, 2> y {{{3}, {4}}};
    x.swap(y);
    CHECK_EQ_INT(x[0].v, 3);
    CHECK_EQ_INT(y[1].v, 2);

    // fill copies the value, also from an element of the array itself
    vstd::array<std::string, 3> u {"a", "b", "c"};
    u.fill(u[1]);
    CHECK_EQ_STR(u[0], "b");
    CHECK_EQ_STR(u[2], "b");
}

TEST(array, iterators)
{
    vstd::array<int, 4> a {1, 2, 3, 4};
    const vstd::array<int, 4>& ca {a};

    static_assert(std::is_same_v<decltype(a.begin()), vstd::array<int, 4>::iterator>);
    static_assert(std::is_same_v<decltype(ca.begin()), vstd::array<int, 4>::const_iterator>);
    static_assert(std::is_same_v<decltype(a.end()), vstd::array<int, 4>::iterator>);
    static_assert(std::is_same_v<decltype(ca.end()), vstd::array<int, 4>::const_iterator>);
    static_assert(std::is_same_v<decltype(a.cbegin()), vstd::array<int, 4>::const_iterator>);
    static_assert(std::is_same_v<decltype(a.cend()), vstd::array<int, 4>::const_iterator>);
    static_assert(std::is_same_v<decltype(a.rbegin()), vstd::array<int, 4>::reverse_iterator>);
    static_assert(std::is_same_v<decltype(ca.rbegin()), vstd::array<int, 4>::const_reverse_iterator>);
    static_assert(std::is_same_v<decltype(a.rend()), vstd::array<int, 4>::reverse_iterator>);
    static_assert(std::is_same_v<decltype(ca.rend()), vstd::array<int, 4>::const_reverse_iterator>);
    static_assert(std::is_same_v<decltype(a.crbegin()), vstd::array<int, 4>::const_reverse_iterator>);
    static_assert(std::is_same_v<decltype(a.crend()), vstd::array<int, 4>::const_reverse_iterator>);

    CHECK_EQ_INT(a.end() - a.begin(), 4);
    CHECK_EQ_INT(ca.end() - ca.begin(), 4);
    CHECK_EQ_INT(a.cend() - a.cbegin(), 4);
    CHECK_EQ_INT(a.rend() - a.rbegin(), 4);
    CHECK_EQ_INT(ca.rend() - ca.rbegin(), 4);
    CHECK_EQ_INT(a.crend() - a.crbegin(), 4);
    CHECK(a.begin() != a.end());
    CHECK(a.rbegin() != a.rend());
    CHECK_EQ_PTR(&*a.begin(), &a[0]);
    CHECK_EQ_PTR(&*ca.begin(), &ca[0]);
    CHECK_EQ_PTR(&*a.cbegin(), &a[0]);
    CHECK_EQ_PTR(&*(a.end() - 1), &a[3]);
    CHECK_EQ_PTR(&*a.rbegin(), &a[3]);
    CHECK_EQ_PTR(&*(a.rend() - 1), &a[0]);
    CHECK(a.rbegin().base() == a.end());
    CHECK(a.rend().base() == a.begin());
    CHECK_EQ_PTR(std::addressof(*a.crbegin()), &a[3]);

    // Forward and reverse order
    int expected {1};
    for (auto it = a.begin(); it != a.end(); ++it)
    {
        CHECK_EQ_INT(*it, expected);
        ++expected;
    }

    expected = 4;
    for (auto it = ca.rbegin(); it != ca.rend(); ++it)
    {
        CHECK_EQ_INT(*it, expected);
        --expected;
    }

    expected = 1;
    for (int e : a)
    {
        CHECK_EQ_INT(e, expected);
        ++expected;
    }

    // Writing through the iterators
    *a.begin() = 10;
    *a.rbegin() = 40;
    a.begin()[1] = 20;
    CHECK_EQ_INT(a[0], 10);
    CHECK_EQ_INT(a[1], 20);
    CHECK_EQ_INT(a[3], 40);

    for (int& e : a)
    {
        e *= 2;
    }

    CHECK_EQ_INT(a[0], 20);
    CHECK_EQ_INT(a[3], 80);

    // Random access
    auto it {a.begin()};
    it += 2;
    CHECK_EQ_INT(*it, 6);
    CHECK_EQ_INT(it[1], 80);
    CHECK_EQ_INT(*(it - 1), 40);
    CHECK(a.begin() < it);
    CHECK_EQ_INT(it - a.begin(), 2);

    // Empty-range algorithm on a one-element array
    vstd::array<int, 1> one {3};
    CHECK(one.begin() + 1 == one.end());
    CHECK(one.rbegin() + 1 == one.rend());
}

TEST(array, iterator_concepts_and_ranges)
{
    using array4 = vstd::array<int, 4>;

    static_assert(std::contiguous_iterator<array4::iterator>);
    static_assert(std::contiguous_iterator<array4::const_iterator>);
    static_assert(std::random_access_iterator<array4::reverse_iterator>);
    static_assert(std::random_access_iterator<array4::const_reverse_iterator>);
    static_assert(std::ranges::contiguous_range<array4>);
    static_assert(std::ranges::contiguous_range<const array4>);
    static_assert(std::ranges::sized_range<array4>);
    static_assert(std::ranges::sized_range<const array4>);
    static_assert(std::ranges::common_range<array4>);
    static_assert(std::ranges::borrowed_range<array4&>);
    static_assert(!std::ranges::borrowed_range<array4>);
    static_assert(std::ranges::output_range<array4, int>);
    static_assert(!std::ranges::output_range<const array4, int>);
    static_assert(std::is_same_v<std::ranges::range_value_t<array4>, int>);
    static_assert(std::is_same_v<std::ranges::range_reference_t<array4>, int&>);
    static_assert(std::is_same_v<std::ranges::range_reference_t<const array4>, const int&>);
    static_assert(std::ranges::contiguous_range<vstd::array<int, 0>>);
    static_assert(std::ranges::sized_range<vstd::array<int, 0>>);
    static_assert(std::contiguous_iterator<vstd::array<std::string, 2>::iterator>);

    array4 a {4, 3, 1, 2};
    CHECK_EQ_SIZE(std::ranges::size(a), 4U);
    CHECK(!std::ranges::empty(a));
    CHECK_EQ_PTR(std::ranges::data(a), a.data());
    CHECK_EQ_INT(std::ranges::distance(a), 4);

    std::ranges::sort(a);
    CHECK_EQ_INT(a[0], 1);
    CHECK_EQ_INT(a[1], 2);
    CHECK_EQ_INT(a[2], 3);
    CHECK_EQ_INT(a[3], 4);
    CHECK(std::ranges::is_sorted(a));

    const auto found {std::ranges::find(a, 3)};
    CHECK(found == a.begin() + 2);
    CHECK(std::ranges::find(a, 99) == a.end());
    CHECK_EQ_INT(std::ranges::count(a, 2), 1);

    std::ranges::reverse(a);
    CHECK_EQ_INT(a[0], 4);
    CHECK_EQ_INT(a[3], 1);

    std::ranges::fill(a, 6);
    CHECK(std::ranges::all_of(a, [](int e) { return e == 6; }));

    const array4 b {1, 2, 3, 4};
    CHECK(std::ranges::equal(b, vstd::array<int, 4> {1, 2, 3, 4}));
    CHECK_EQ_INT(std::ranges::max(b), 4);
    CHECK_EQ_INT(std::ranges::min(b), 1);

    std::string s;
    for (auto it = std::ranges::rbegin(b); it != std::ranges::rend(b); ++it)
    {
        s += static_cast<char>('0' + *it);
    }

    CHECK_EQ_STR(s, "4321");

    // The standard algorithms with the iterator pairs
    vstd::array<int, 5> c {5, 1, 4, 2, 3};
    std::sort(c.begin(), c.end());
    CHECK(std::is_sorted(c.cbegin(), c.cend()));
}

TEST(array, element_types)
{
    // A type without ==, <, or a default constructor is fine for everything that does not compare or default-construct.
    vstd::array<no_equality, 3> n {{{1}, {2}, {3}}};
    n.fill(no_equality {7});
    CHECK_EQ_INT(n[0].v, 7);
    CHECK_EQ_INT(n.back().v, 7);
    n[1].v = 8;
    CHECK_EQ_INT(n.at(1).v, 8);
    CHECK_EQ_INT(n.front().v, 7);
    CHECK(std::ranges::any_of(n, [](const no_equality& e) { return e.v == 8; }));

    vstd::array<no_equality, 3> m {{{1}, {2}, {3}}};
    n.swap(m);
    CHECK_EQ_INT(n[0].v, 1);
    CHECK_EQ_INT(m[0].v, 7);

    // Const elements: reading only.
    constexpr vstd::array<const int, 3> c {1, 2, 3};
    static_assert(std::is_same_v<vstd::array<const int, 3>::value_type, const int>);
    static_assert(std::is_same_v<vstd::array<const int, 3>::reference, const int&>);
    static_assert(std::is_same_v<decltype(c.data()), const int*>);
    static_assert(std::is_same_v<decltype(c.begin()), const int*>);
    static_assert(c[0] == 1 && c.at(1) == 2 && c.front() == 1 && c.back() == 3 && c.size() == 3U);
    static_assert(std::contiguous_iterator<vstd::array<const int, 3>::iterator>);

    vstd::array<const int, 3> d {4, 5, 6};
    static_assert(std::is_same_v<decltype(d[0]), const int&>);
    static_assert(std::is_same_v<decltype(d.front()), const int&>);
    static_assert(std::is_same_v<decltype(d.data()), const int*>);
    CHECK_EQ_INT(d[0], 4);
    CHECK_EQ_INT(d.at(2), 6);
    CHECK_EQ_INT(d.back(), 6);
    int sum {0};
    for (int e : d)
    {
        sum += e;
    }
    CHECK_EQ_INT(sum, 15);

    // Arrays of arrays
    vstd::array<int[2], 2> aa {{{1, 2}, {3, 4}}};
    static_assert(std::is_same_v<vstd::array<int[2], 2>::value_type, int[2]>);
    static_assert(std::is_same_v<decltype(aa[0]), int(&)[2]>);
    static_assert(std::is_same_v<decltype(aa.data()), int(*)[2]>);
    static_assert(sizeof(aa) == sizeof(int) * 4U);
    CHECK_EQ_INT(aa[0][0], 1);
    CHECK_EQ_INT(aa[0][1], 2);
    CHECK_EQ_INT(aa[1][0], 3);
    CHECK_EQ_INT(aa.at(1)[1], 4);
    CHECK_EQ_INT(aa.front()[1], 2);
    CHECK_EQ_INT(aa.back()[0], 3);
    aa[1][1] = 40;
    CHECK_EQ_INT(aa.back()[1], 40);
    CHECK_EQ_SIZE(aa.size(), 2U);

    // Arrays of vstd::array
    vstd::array<vstd::array<int, 2>, 2> nested {{{1, 2}, {3, 4}}};
    CHECK_EQ_INT(nested[1][0], 3);
    CHECK_EQ_INT(nested.at(0).at(1), 2);
    nested[0].fill(0);
    CHECK_EQ_INT(nested[0][1], 0);
    CHECK_EQ_SIZE(nested.size() * nested[0].size(), 4U);

    // A non-trivially-copyable element
    vstd::array<std::string, 3> s {"alpha", "beta", "gamma"};
    const vstd::array<std::string, 3> copy {s};
    s[0] = "changed";
    CHECK_EQ_STR(copy[0], "alpha");
    CHECK_EQ_STR(s[0], "changed");
    CHECK_EQ_SIZE(s.back().size(), 5U);
    CHECK_EQ_STR(s.at(1), "beta");
    const vstd::array<std::string, 3> moved {std::move(s)};
    CHECK_EQ_STR(moved[2], "gamma");

    // A move-only element
    vstd::array<std::unique_ptr<int>, 2> p {};
    CHECK(p[0] == nullptr);
    p[0] = std::make_unique<int>(5);
    p.back() = std::make_unique<int>(6);
    CHECK_EQ_INT(*p.front(), 5);
    CHECK_EQ_INT(*p.at(1), 6);
    vstd::array<std::unique_ptr<int>, 2> q {std::move(p)};
    CHECK_EQ_INT(*q[0], 5);
    CHECK_EQ_INT(*q[1], 6);
    q.swap(p);
    CHECK_EQ_INT(*p[1], 6);
    CHECK(q[0] == nullptr);
    static_assert(!std::is_copy_constructible_v<vstd::array<std::unique_ptr<int>, 2>>);
    static_assert(std::is_move_constructible_v<vstd::array<std::unique_ptr<int>, 2>>);

    // A class type with an element that is not default constructible, initialized in full
    struct no_default
    {
        explicit no_default(int x) : v {x} {}
        int v;
    };

    vstd::array<no_default, 2> nd {no_default {1}, no_default {2}};
    CHECK_EQ_INT(nd[0].v, 1);
    CHECK_EQ_INT(nd.back().v, 2);
    CHECK_EQ_INT(nd.at(0).v, 1);
}

constexpr bool constant_class_elements()
{
    vstd::array<point, 3> pts {{{1, 2}, {3, 4}, {5, 6}}};
    pts[0].x = 10;
    pts.at(1).y = 40;
    pts.back() = point {50, 60};
    pts.front().y += 1;

    vstd::array<point, 3> other {};
    other.fill(point {9, 9});
    pts.swap(other);

    return pts[0].x == 9 && other[0].x == 10 && other[0].y == 3 && other[1].y == 40 && other[2].x == 50 &&
           other.front().x == 10;
}

static_assert(constant_class_elements());

constexpr bool constant_iterator_algorithms()
{
    vstd::array<int, 6> a {5, 3, 6, 1, 4, 2};
    std::sort(a.begin(), a.end());
    bool ok {a[0] == 1 && a[5] == 6};

    std::reverse(a.begin(), a.end());
    ok = ok && a[0] == 6 && a.front() == 6 && *a.rbegin() == 1;

    int sum {0};
    for (auto it = a.crbegin(); it != a.crend(); ++it)
    {
        sum = sum * 2 + *it;
    }

    return ok && sum == 1 * 32 + 2 * 16 + 3 * 8 + 4 * 4 + 5 * 2 + 6;
}

static_assert(constant_iterator_algorithms());

} // namespace
