// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// vstd::array<T, 0>: the standard's behaviour for N == 0, which std::array shares.  What it leaves unspecified (the
// value of data(), begin() and end(), and what operator[], front() and back() do) is not tested here.

#include <vlibcpp/array.hpp>
#include "lightweight_test.hpp"

#include <algorithm>
#include <compare>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace {

// Neither default constructible nor copy assignable, and nothing but its constructor.
struct no_default
{
    explicit no_default(int x) : v {x} {}

    int v;
};

struct not_swappable
{
    int v;

    not_swappable() = default;
    not_swappable(const not_swappable&) = delete;
    not_swappable& operator=(const not_swappable&) = delete;
};

using zero = vstd::array<int, 0>;

static_assert(std::is_same_v<zero::value_type, int>);
static_assert(std::is_same_v<zero::size_type, std::size_t>);
static_assert(std::is_same_v<zero::difference_type, std::ptrdiff_t>);
static_assert(std::is_same_v<zero::reference, int&>);
static_assert(std::is_same_v<zero::const_reference, const int&>);
static_assert(std::is_same_v<zero::pointer, int*>);
static_assert(std::is_same_v<zero::const_pointer, const int*>);
static_assert(std::is_same_v<zero::reverse_iterator, std::reverse_iterator<zero::iterator>>);
static_assert(std::is_same_v<zero::const_reverse_iterator, std::reverse_iterator<zero::const_iterator>>);
static_assert(std::is_aggregate_v<zero>);
static_assert(std::is_aggregate_v<vstd::array<no_default, 0>>);
static_assert(std::is_trivially_copyable_v<zero>);
static_assert(std::is_standard_layout_v<zero>);
static_assert(std::tuple_size_v<zero> == 0U);
static_assert(std::tuple_size_v<vstd::array<std::string, 0>> == 0U);

// An element type that cannot be default constructed does not stop the array from being.
static_assert(std::is_default_constructible_v<vstd::array<no_default, 0>>);
static_assert(std::is_copy_constructible_v<vstd::array<no_default, 0>>);
static_assert(std::is_same_v<vstd::array<no_default, 0>::value_type, no_default>);
static_assert(std::is_swappable_v<vstd::array<no_default, 0>>);
static_assert(std::is_swappable_v<vstd::array<not_swappable, 0>>);
static_assert(std::is_nothrow_swappable_v<zero>);
static_assert(std::is_nothrow_swappable_v<vstd::array<std::string, 0>>);

static_assert(noexcept(std::declval<zero&>().begin()));
static_assert(noexcept(std::declval<const zero&>().end()));
static_assert(noexcept(std::declval<zero&>().rbegin()));
static_assert(noexcept(std::declval<const zero&>().rend()));
static_assert(noexcept(std::declval<const zero&>().cbegin()));
static_assert(noexcept(std::declval<const zero&>().cend()));
static_assert(noexcept(std::declval<const zero&>().crbegin()));
static_assert(noexcept(std::declval<const zero&>().crend()));
static_assert(noexcept(std::declval<const zero&>().size()));
static_assert(noexcept(std::declval<const zero&>().max_size()));
static_assert(noexcept(std::declval<const zero&>().empty()));
static_assert(noexcept(std::declval<zero&>().data()));
static_assert(noexcept(std::declval<const zero&>().data()));
static_assert(noexcept(std::declval<zero&>().swap(std::declval<zero&>())));
static_assert(noexcept(vstd::swap(std::declval<zero&>(), std::declval<zero&>())));

static_assert(std::contiguous_iterator<zero::iterator>);
static_assert(std::contiguous_iterator<zero::const_iterator>);
static_assert(std::ranges::contiguous_range<zero>);
static_assert(std::ranges::sized_range<zero>);
static_assert(std::ranges::contiguous_range<const zero>);

static_assert(std::is_same_v<decltype(std::declval<const zero&>() <=> std::declval<const zero&>()),
                             std::strong_ordering>);

constexpr bool constant_zero()
{
    zero a {};
    const zero b {};
    zero c {};

    bool ok {a.size() == 0U && a.max_size() == 0U && a.empty() && b.empty() && b.size() == 0U};
    ok = ok && a.begin() == a.end() && b.begin() == b.end() && a.cbegin() == a.cend();
    ok = ok && a.rbegin() == a.rend() && b.rbegin() == b.rend() && a.crbegin() == a.crend();
    ok = ok && a.end() - a.begin() == 0 && a.rend() - a.rbegin() == 0;

    a.fill(5);
    a.swap(c);
    vstd::swap(a, c);

    ok = ok && a == b && !(a != b) && !(a < b) && a <= b && !(a > b) && a >= b;
    ok = ok && std::is_eq(a <=> b) && (a <=> b) == std::strong_ordering::equal;

    int visited {0};
    for (int e : a)
    {
        visited += e;
        ++visited;
    }

    return ok && visited == 0;
}

static_assert(constant_zero());

template <vstd::array<int, 0> A>
constexpr std::size_t size_of_parameter()
{
    return A.size();
}

static_assert(size_of_parameter<vstd::array<int, 0> {}>() == 0U);

static_assert(vstd::array<no_default, 0> {}.size() == 0U);
static_assert(vstd::array<no_default, 0> {}.empty());

void test_zero()
{
    zero a {};
    const zero& ca {a};

    VLIBCPP_TEST_EQ(a.size(), 0U);
    VLIBCPP_TEST_EQ(a.max_size(), 0U);
    VLIBCPP_TEST(a.empty());
    VLIBCPP_TEST(ca.empty());
    VLIBCPP_TEST(a.begin() == a.end());
    VLIBCPP_TEST(ca.begin() == ca.end());
    VLIBCPP_TEST(a.cbegin() == a.cend());
    VLIBCPP_TEST(a.rbegin() == a.rend());
    VLIBCPP_TEST(ca.rbegin() == ca.rend());
    VLIBCPP_TEST(a.crbegin() == a.crend());
    VLIBCPP_TEST(a.end() - a.begin() == 0);
    VLIBCPP_TEST(std::ranges::begin(a) == std::ranges::end(a));
    VLIBCPP_TEST_EQ(std::ranges::size(a), 0U);
    VLIBCPP_TEST(std::ranges::empty(a));
    VLIBCPP_TEST_EQ(std::ranges::distance(a), 0);
    VLIBCPP_TEST(std::begin(a) == std::end(a));
    VLIBCPP_TEST(std::empty(a));
    VLIBCPP_TEST_EQ(std::size(a), 0U);

    // data() is unspecified, but it must be a pointer to the element type.
    static_assert(std::is_same_v<decltype(a.data()), int*>);
    static_assert(std::is_same_v<decltype(ca.data()), const int*>);
    static_assert(std::is_same_v<decltype(a.begin()), zero::iterator>);
    static_assert(std::is_same_v<decltype(ca.begin()), zero::const_iterator>);
    static_assert(std::is_same_v<decltype(a.end()), zero::iterator>);
    static_assert(std::is_same_v<decltype(a.rbegin()), zero::reverse_iterator>);
    static_assert(std::is_same_v<decltype(ca.rbegin()), zero::const_reverse_iterator>);

    // A range-for does nothing.
    int iterations {0};
    for (int e : a)
    {
        iterations += e;
        ++iterations;
    }
    VLIBCPP_TEST_EQ(iterations, 0);

    // The algorithms accept the empty range.
    std::ranges::sort(a);
    VLIBCPP_TEST(std::ranges::is_sorted(a));
    VLIBCPP_TEST(std::ranges::find(a, 1) == a.end());
    VLIBCPP_TEST(!std::ranges::any_of(a, [](int) { return true; }));
    VLIBCPP_TEST(std::ranges::all_of(a, [](int) { return false; }));
    VLIBCPP_TEST_EQ(std::ranges::count(a, 0), 0);
}

void test_zero_fill_swap_compare()
{
    zero a {};
    zero b {};
    a.fill(7);
    VLIBCPP_TEST_EQ(a.size(), 0U);

    a.swap(b);
    vstd::swap(a, b);
    {
        using std::swap;
        swap(a, b);
    }
    VLIBCPP_TEST_EQ(a.size(), 0U);
    VLIBCPP_TEST_EQ(b.size(), 0U);

    VLIBCPP_TEST(a == b);
    VLIBCPP_TEST(!(a != b));
    VLIBCPP_TEST(!(a < b));
    VLIBCPP_TEST(a <= b);
    VLIBCPP_TEST(!(a > b));
    VLIBCPP_TEST(a >= b);
    VLIBCPP_TEST(std::is_eq(a <=> b));

    // Copy and assignment of an empty array
    const zero c {a};
    zero d {};
    d = c;
    VLIBCPP_TEST(d == c);

    // A class element type, which need not be default constructible or comparable for the array to be used.
    vstd::array<no_default, 0> n {};
    const vstd::array<no_default, 0> m {n};
    n = m;
    n.swap(n);
    VLIBCPP_TEST(n.empty());
    VLIBCPP_TEST(n.begin() == n.end());
    VLIBCPP_TEST_EQ(n.size(), 0U);
    VLIBCPP_TEST_EQ(m.max_size(), 0U);

    vstd::array<std::string, 0> s {};
    vstd::array<std::string, 0> t {};
    s.fill("ignored");
    s.swap(t);
    VLIBCPP_TEST(s == t);
    VLIBCPP_TEST(s.empty());
    VLIBCPP_TEST_EQ(s.size(), 0U);
}

void test_zero_at_throws()
{
    zero a {};
    const zero& ca {a};

    bool threw {false};

    try
    {
        static_cast<void>(a.at(0));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);

    threw = false;

    try
    {
        static_cast<void>(ca.at(0));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);

    threw = false;

    try
    {
        static_cast<void>(a.at(5));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);

    threw = false;

    try
    {
        static_cast<void>(ca.at(static_cast<std::size_t>(-1)));
    }
    catch (const std::exception& e)
    {
        threw = dynamic_cast<const std::out_of_range*>(&e) != nullptr;
    }

    VLIBCPP_TEST(threw);

    // An element type that is not default constructible
    vstd::array<no_default, 0> n {};
    threw = false;

    try
    {
        static_cast<void>(n.at(0));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);

    const vstd::array<std::string, 0> s {};
    threw = false;

    try
    {
        static_cast<void>(s.at(0));
    }
    catch (const std::out_of_range&)
    {
        threw = true;
    }

    VLIBCPP_TEST(threw);
}

void test_zero_initialization()
{
    // Every form of initialization of an empty array compiles and leaves it empty.
    const vstd::array<int, 0> a {};
    const vstd::array<int, 0> b = {};
    const vstd::array<int, 0> c {{}};
    const vstd::array<int, 0> d = {{}};
    const vstd::array<no_default, 0> e {};
    const vstd::array<no_default, 0> f = {};
    const vstd::array<no_default, 0> e2 {{}};
    const vstd::array<no_default, 0> f2 = {{}};
    const vstd::array<not_swappable, 0> g {};
    const vstd::array<int[2], 0> h {};

    VLIBCPP_TEST(a.empty() && b.empty() && c.empty() && d.empty() && e.empty() && e2.empty());
    VLIBCPP_TEST(f.empty() && f2.empty() && g.empty() && h.empty());

    // The tuple interface of an empty array has no elements: its deduction from nothing is not possible, but a copy is.
    const auto copy {a};
    static_assert(std::is_same_v<std::remove_const_t<decltype(copy)>, vstd::array<int, 0>>);
    VLIBCPP_TEST(copy == a);
}

} // namespace

int main()
{
    test_zero();
    test_zero_fill_swap_compare();
    test_zero_at_throws();
    test_zero_initialization();

    return vlibcpp_test::report_errors();
}
