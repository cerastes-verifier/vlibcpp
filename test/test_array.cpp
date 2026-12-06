// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// vstd::array: the types, the initialization and the members, at run time and in constant evaluation.  Every check
// here also holds for std::array (what vlibcpp chooses itself is in test_array_vstd.cpp).

#include <vlibcpp/array.hpp>
#include "lightweight_test.hpp"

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

void test_initialization()
{
    const int3 full {1, 2, 3};
    VLIBCPP_TEST_EQ(full[0], 1);
    VLIBCPP_TEST_EQ(full[1], 2);
    VLIBCPP_TEST_EQ(full[2], 3);

    const vstd::array<int, 5> partial {7, 8};
    VLIBCPP_TEST_EQ(partial[0], 7);
    VLIBCPP_TEST_EQ(partial[1], 8);
    VLIBCPP_TEST_EQ(partial[2], 0);
    VLIBCPP_TEST_EQ(partial[3], 0);
    VLIBCPP_TEST_EQ(partial[4], 0);

    const vstd::array<int, 4> value_initialized {};
    for (int e : value_initialized)
    {
        VLIBCPP_TEST_EQ(e, 0);
    }

    // Brace elision, and the explicit inner braces
    const vstd::array<int, 3> elided = {4, 5, 6};
    const vstd::array<int, 3> explicit_braces = {{4, 5, 6}};
    VLIBCPP_TEST_EQ(elided[2], 6);
    VLIBCPP_TEST_EQ(explicit_braces[0], 4);

    const vstd::array<point, 2> points {{{1, 2}, {3, 4}}};
    VLIBCPP_TEST_EQ(points[0].x, 1);
    VLIBCPP_TEST_EQ(points[0].y, 2);
    VLIBCPP_TEST_EQ(points[1].x, 3);
    VLIBCPP_TEST_EQ(points[1].y, 4);

    const vstd::array<point, 3> partial_points {{{1, 2}}};
    VLIBCPP_TEST_EQ(partial_points[0].y, 2);
    VLIBCPP_TEST_EQ(partial_points[2].x, 0);

    const vstd::array<std::string, 3> strings {"a", "bc"};
    VLIBCPP_TEST_EQ(strings[0], "a");
    VLIBCPP_TEST_EQ(strings[1], "bc");
    VLIBCPP_TEST(strings[2].empty());

    // Copy and assignment
    int3 copy {full};
    VLIBCPP_TEST_EQ(copy[1], 2);
    copy[1] = 20;
    VLIBCPP_TEST_EQ(full[1], 2);
    copy = full;
    VLIBCPP_TEST_EQ(copy[1], 2);

    const int3 moved {std::move(copy)};
    VLIBCPP_TEST_EQ(moved[2], 3);
}

void test_size_and_empty()
{
    const int3 a {1, 2, 3};
    VLIBCPP_TEST_EQ(a.size(), 3U);
    VLIBCPP_TEST_EQ(a.max_size(), 3U);
    VLIBCPP_TEST(!a.empty());

    const vstd::array<char, 1> one {'x'};
    VLIBCPP_TEST_EQ(one.size(), 1U);
    VLIBCPP_TEST(!one.empty());

    const vstd::array<int, 1000> big {};
    VLIBCPP_TEST_EQ(big.size(), 1000U);
    VLIBCPP_TEST_EQ(big.max_size(), 1000U);
    VLIBCPP_TEST_EQ(sizeof(big), sizeof(int) * 1000U);

    static_assert(std::is_same_v<decltype(a.size()), std::size_t>);
    static_assert(std::is_same_v<decltype(a.max_size()), std::size_t>);
    static_assert(std::is_same_v<decltype(a.empty()), bool>);
}

void test_element_access()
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

    VLIBCPP_TEST_EQ(a[0], 10);
    VLIBCPP_TEST_EQ(a[3], 40);
    VLIBCPP_TEST_EQ(ca[1], 20);
    VLIBCPP_TEST_EQ(a.at(2), 30);
    VLIBCPP_TEST_EQ(ca.at(3), 40);
    VLIBCPP_TEST_EQ(a.front(), 10);
    VLIBCPP_TEST_EQ(a.back(), 40);
    VLIBCPP_TEST_EQ(ca.front(), 10);
    VLIBCPP_TEST_EQ(ca.back(), 40);

    // The references are to the elements themselves, which are contiguous.
    VLIBCPP_TEST(&a[0] == a.data());
    VLIBCPP_TEST(&a[3] == a.data() + 3);
    VLIBCPP_TEST(&a.at(1) == &a[1]);
    VLIBCPP_TEST(&a.front() == &a[0]);
    VLIBCPP_TEST(&a.back() == &a[3]);
    VLIBCPP_TEST(ca.data() == a.data());
    VLIBCPP_TEST(&ca[2] == &a[2]);

    a[1] = 21;
    a.at(2) = 31;
    a.front() = 11;
    a.back() = 41;
    VLIBCPP_TEST_EQ(a[0], 11);
    VLIBCPP_TEST_EQ(a[1], 21);
    VLIBCPP_TEST_EQ(a[2], 31);
    VLIBCPP_TEST_EQ(a[3], 41);

    a.data()[0] = 12;
    *(a.data() + 3) = 42;
    VLIBCPP_TEST_EQ(ca.front(), 12);
    VLIBCPP_TEST_EQ(ca.back(), 42);

    // One element: front and back are the same object.
    vstd::array<int, 1> one {5};
    VLIBCPP_TEST(&one.front() == &one.back());
    VLIBCPP_TEST_EQ(one.front(), 5);
}

void test_at_throws()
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

    VLIBCPP_TEST(threw);

    threw = false;

    try
    {
        static_cast<void>(ca.at(3));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);

    threw = false;

    try
    {
        static_cast<void>(a.at(static_cast<std::size_t>(-1)));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);

    threw = false;

    try
    {
        static_cast<void>(ca.at(1000U));
    }
    catch (const std::exception& e)
    {
        threw = dynamic_cast<const std::out_of_range*>(&e) != nullptr;
    }

    VLIBCPP_TEST(threw);

    // In range: no exception, for the first and the last index.
    threw = false;

    try
    {
        VLIBCPP_TEST_EQ(a.at(0), 1);
        VLIBCPP_TEST_EQ(a.at(2), 3);
        VLIBCPP_TEST_EQ(ca.at(0), 1);
        VLIBCPP_TEST_EQ(ca.at(2), 3);
    }
    catch (...)
    {
        threw = true;
    }

    VLIBCPP_TEST(!threw);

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

    VLIBCPP_TEST(threw);
    VLIBCPP_TEST_EQ(one.at(0), 9);
}

void test_fill_and_swap()
{
    vstd::array<int, 4> a {1, 2, 3, 4};
    a.fill(8);
    for (int e : a)
    {
        VLIBCPP_TEST_EQ(e, 8);
    }

    vstd::array<int, 4> b {5, 6, 7, 9};
    a.swap(b);
    VLIBCPP_TEST_EQ(a[0], 5);
    VLIBCPP_TEST_EQ(a[3], 9);
    VLIBCPP_TEST_EQ(b[0], 8);
    VLIBCPP_TEST_EQ(b[3], 8);

    a.swap(a);
    VLIBCPP_TEST_EQ(a[1], 6);

    vstd::array<std::string, 2> s {"one", "two"};
    vstd::array<std::string, 2> t {"three", "four"};
    s.swap(t);
    VLIBCPP_TEST_EQ(s[0], "three");
    VLIBCPP_TEST_EQ(s[1], "four");
    VLIBCPP_TEST_EQ(t[0], "one");
    VLIBCPP_TEST_EQ(t[1], "two");

    s.fill("x");
    VLIBCPP_TEST_EQ(s[0], "x");
    VLIBCPP_TEST_EQ(s[1], "x");

    vstd::array<may_throw_swap, 2> x {{{1}, {2}}};
    vstd::array<may_throw_swap, 2> y {{{3}, {4}}};
    x.swap(y);
    VLIBCPP_TEST_EQ(x[0].v, 3);
    VLIBCPP_TEST_EQ(y[1].v, 2);

    // fill copies the value, also from an element of the array itself
    vstd::array<std::string, 3> u {"a", "b", "c"};
    u.fill(u[1]);
    VLIBCPP_TEST_EQ(u[0], "b");
    VLIBCPP_TEST_EQ(u[2], "b");
}

void test_iterators()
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

    VLIBCPP_TEST(a.end() - a.begin() == 4);
    VLIBCPP_TEST(ca.end() - ca.begin() == 4);
    VLIBCPP_TEST(a.cend() - a.cbegin() == 4);
    VLIBCPP_TEST(a.rend() - a.rbegin() == 4);
    VLIBCPP_TEST(ca.rend() - ca.rbegin() == 4);
    VLIBCPP_TEST(a.crend() - a.crbegin() == 4);
    VLIBCPP_TEST(a.begin() != a.end());
    VLIBCPP_TEST(a.rbegin() != a.rend());
    VLIBCPP_TEST(&*a.begin() == &a[0]);
    VLIBCPP_TEST(&*ca.begin() == &ca[0]);
    VLIBCPP_TEST(&*a.cbegin() == &a[0]);
    VLIBCPP_TEST(&*(a.end() - 1) == &a[3]);
    VLIBCPP_TEST(&*a.rbegin() == &a[3]);
    VLIBCPP_TEST(&*(a.rend() - 1) == &a[0]);
    VLIBCPP_TEST(a.rbegin().base() == a.end());
    VLIBCPP_TEST(a.rend().base() == a.begin());
    VLIBCPP_TEST(std::addressof(*a.crbegin()) == &a[3]);

    // Forward and reverse order
    int expected {1};
    for (auto it = a.begin(); it != a.end(); ++it)
    {
        VLIBCPP_TEST_EQ(*it, expected);
        ++expected;
    }

    expected = 4;
    for (auto it = ca.rbegin(); it != ca.rend(); ++it)
    {
        VLIBCPP_TEST_EQ(*it, expected);
        --expected;
    }

    expected = 1;
    for (int e : a)
    {
        VLIBCPP_TEST_EQ(e, expected);
        ++expected;
    }

    // Writing through the iterators
    *a.begin() = 10;
    *a.rbegin() = 40;
    a.begin()[1] = 20;
    VLIBCPP_TEST_EQ(a[0], 10);
    VLIBCPP_TEST_EQ(a[1], 20);
    VLIBCPP_TEST_EQ(a[3], 40);

    for (int& e : a)
    {
        e *= 2;
    }

    VLIBCPP_TEST_EQ(a[0], 20);
    VLIBCPP_TEST_EQ(a[3], 80);

    // Random access
    auto it {a.begin()};
    it += 2;
    VLIBCPP_TEST_EQ(*it, 6);
    VLIBCPP_TEST_EQ(it[1], 80);
    VLIBCPP_TEST_EQ(*(it - 1), 40);
    VLIBCPP_TEST(a.begin() < it);
    VLIBCPP_TEST(it - a.begin() == 2);

    // Empty-range algorithm on a one-element array
    vstd::array<int, 1> one {3};
    VLIBCPP_TEST(one.begin() + 1 == one.end());
    VLIBCPP_TEST(one.rbegin() + 1 == one.rend());
}

void test_iterator_concepts_and_ranges()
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
    VLIBCPP_TEST_EQ(std::ranges::size(a), 4U);
    VLIBCPP_TEST(!std::ranges::empty(a));
    VLIBCPP_TEST(std::ranges::data(a) == a.data());
    VLIBCPP_TEST_EQ(std::ranges::distance(a), 4);

    std::ranges::sort(a);
    VLIBCPP_TEST_EQ(a[0], 1);
    VLIBCPP_TEST_EQ(a[1], 2);
    VLIBCPP_TEST_EQ(a[2], 3);
    VLIBCPP_TEST_EQ(a[3], 4);
    VLIBCPP_TEST(std::ranges::is_sorted(a));

    const auto found {std::ranges::find(a, 3)};
    VLIBCPP_TEST(found == a.begin() + 2);
    VLIBCPP_TEST(std::ranges::find(a, 99) == a.end());
    VLIBCPP_TEST_EQ(std::ranges::count(a, 2), 1);

    std::ranges::reverse(a);
    VLIBCPP_TEST_EQ(a[0], 4);
    VLIBCPP_TEST_EQ(a[3], 1);

    std::ranges::fill(a, 6);
    VLIBCPP_TEST(std::ranges::all_of(a, [](int e) { return e == 6; }));

    const array4 b {1, 2, 3, 4};
    VLIBCPP_TEST(std::ranges::equal(b, vstd::array<int, 4> {1, 2, 3, 4}));
    VLIBCPP_TEST(std::ranges::max(b) == 4);
    VLIBCPP_TEST(std::ranges::min(b) == 1);

    std::string s;
    for (auto it = std::ranges::rbegin(b); it != std::ranges::rend(b); ++it)
    {
        s += static_cast<char>('0' + *it);
    }

    VLIBCPP_TEST_EQ(s, "4321");

    // The standard algorithms with the iterator pairs
    vstd::array<int, 5> c {5, 1, 4, 2, 3};
    std::sort(c.begin(), c.end());
    VLIBCPP_TEST(std::is_sorted(c.cbegin(), c.cend()));
}

void test_element_types()
{
    // A type without ==, <, or a default constructor is fine for everything that does not compare or default-construct.
    vstd::array<no_equality, 3> n {{{1}, {2}, {3}}};
    n.fill(no_equality {7});
    VLIBCPP_TEST_EQ(n[0].v, 7);
    VLIBCPP_TEST_EQ(n.back().v, 7);
    n[1].v = 8;
    VLIBCPP_TEST_EQ(n.at(1).v, 8);
    VLIBCPP_TEST_EQ(n.front().v, 7);
    VLIBCPP_TEST(std::ranges::any_of(n, [](const no_equality& e) { return e.v == 8; }));

    vstd::array<no_equality, 3> m {{{1}, {2}, {3}}};
    n.swap(m);
    VLIBCPP_TEST_EQ(n[0].v, 1);
    VLIBCPP_TEST_EQ(m[0].v, 7);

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
    VLIBCPP_TEST_EQ(d[0], 4);
    VLIBCPP_TEST_EQ(d.at(2), 6);
    VLIBCPP_TEST_EQ(d.back(), 6);
    int sum {0};
    for (int e : d)
    {
        sum += e;
    }
    VLIBCPP_TEST_EQ(sum, 15);

    // Arrays of arrays
    vstd::array<int[2], 2> aa {{{1, 2}, {3, 4}}};
    static_assert(std::is_same_v<vstd::array<int[2], 2>::value_type, int[2]>);
    static_assert(std::is_same_v<decltype(aa[0]), int(&)[2]>);
    static_assert(std::is_same_v<decltype(aa.data()), int(*)[2]>);
    static_assert(sizeof(aa) == sizeof(int) * 4U);
    VLIBCPP_TEST_EQ(aa[0][0], 1);
    VLIBCPP_TEST_EQ(aa[0][1], 2);
    VLIBCPP_TEST_EQ(aa[1][0], 3);
    VLIBCPP_TEST_EQ(aa.at(1)[1], 4);
    VLIBCPP_TEST_EQ(aa.front()[1], 2);
    VLIBCPP_TEST_EQ(aa.back()[0], 3);
    aa[1][1] = 40;
    VLIBCPP_TEST_EQ(aa.back()[1], 40);
    VLIBCPP_TEST_EQ(aa.size(), 2U);

    // Arrays of vstd::array
    vstd::array<vstd::array<int, 2>, 2> nested {{{1, 2}, {3, 4}}};
    VLIBCPP_TEST_EQ(nested[1][0], 3);
    VLIBCPP_TEST_EQ(nested.at(0).at(1), 2);
    nested[0].fill(0);
    VLIBCPP_TEST_EQ(nested[0][1], 0);
    VLIBCPP_TEST_EQ(nested.size() * nested[0].size(), 4U);

    // A non-trivially-copyable element
    vstd::array<std::string, 3> s {"alpha", "beta", "gamma"};
    const vstd::array<std::string, 3> copy {s};
    s[0] = "changed";
    VLIBCPP_TEST_EQ(copy[0], "alpha");
    VLIBCPP_TEST_EQ(s[0], "changed");
    VLIBCPP_TEST_EQ(s.back().size(), 5U);
    VLIBCPP_TEST_EQ(s.at(1), "beta");
    const vstd::array<std::string, 3> moved {std::move(s)};
    VLIBCPP_TEST_EQ(moved[2], "gamma");

    // A move-only element
    vstd::array<std::unique_ptr<int>, 2> p {};
    VLIBCPP_TEST(p[0] == nullptr);
    p[0] = std::make_unique<int>(5);
    p.back() = std::make_unique<int>(6);
    VLIBCPP_TEST_EQ(*p.front(), 5);
    VLIBCPP_TEST_EQ(*p.at(1), 6);
    vstd::array<std::unique_ptr<int>, 2> q {std::move(p)};
    VLIBCPP_TEST_EQ(*q[0], 5);
    VLIBCPP_TEST_EQ(*q[1], 6);
    q.swap(p);
    VLIBCPP_TEST_EQ(*p[1], 6);
    VLIBCPP_TEST(q[0] == nullptr);
    static_assert(!std::is_copy_constructible_v<vstd::array<std::unique_ptr<int>, 2>>);
    static_assert(std::is_move_constructible_v<vstd::array<std::unique_ptr<int>, 2>>);

    // A class type with an element that is not default constructible, initialized in full
    struct no_default
    {
        explicit no_default(int x) : v {x} {}
        int v;
    };

    vstd::array<no_default, 2> nd {no_default {1}, no_default {2}};
    VLIBCPP_TEST_EQ(nd[0].v, 1);
    VLIBCPP_TEST_EQ(nd.back().v, 2);
    VLIBCPP_TEST_EQ(nd.at(0).v, 1);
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

int main()
{
    test_initialization();
    test_size_and_empty();
    test_element_access();
    test_at_throws();
    test_fill_and_swap();
    test_iterators();
    test_iterator_concepts_and_ranges();
    test_element_types();

    return vlibcpp_test::report_errors();
}
