// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// vstd::array's non-member functions and its tuple interface: the comparisons, swap, to_array, get, tuple_size and
// tuple_element, structured bindings and class template argument deduction.  Every check here also holds for
// std::array.

#include <vlibcpp/array.hpp>
#include "check.hpp"

#include <algorithm>
#include <compare>
#include <cstddef>
#include <functional>
#include <limits>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

namespace {

// Only operator<: the array's <=> falls back to it (the standard's synth-three-way), giving a weak_ordering.
struct less_only
{
    int v;

    friend constexpr bool operator<(const less_only& x, const less_only& y)
    {
        return x.v < y.v;
    }
};

// A swap found by argument-dependent lookup, which counts its calls.
int counted_swaps {0};

struct counted
{
    int v;

    friend void swap(counted& x, counted& y) noexcept
    {
        ++counted_swaps;
        std::swap(x.v, y.v);
    }
};

struct may_throw_swap
{
    int v;

    friend void swap(may_throw_swap& x, may_throw_swap& y) noexcept(false)
    {
        std::swap(x.v, y.v);
    }
};

// Neither copyable nor movable: not swappable.
struct not_swappable
{
    int v;

    not_swappable() = default;
    not_swappable(const not_swappable&) = delete;
    not_swappable& operator=(const not_swappable&) = delete;
};

static_assert(!std::is_swappable_v<not_swappable>);

// Comparisons: the result types

using int3 = vstd::array<int, 3>;
using double2 = vstd::array<double, 2>;

static_assert(std::is_same_v<decltype(std::declval<const int3&>() == std::declval<const int3&>()), bool>);
static_assert(std::is_same_v<decltype(std::declval<const int3&>() != std::declval<const int3&>()), bool>);
static_assert(std::is_same_v<decltype(std::declval<const int3&>() < std::declval<const int3&>()), bool>);
static_assert(std::is_same_v<decltype(std::declval<const int3&>() <= std::declval<const int3&>()), bool>);
static_assert(std::is_same_v<decltype(std::declval<const int3&>() > std::declval<const int3&>()), bool>);
static_assert(std::is_same_v<decltype(std::declval<const int3&>() >= std::declval<const int3&>()), bool>);
static_assert(std::is_same_v<decltype(std::declval<const int3&>() <=> std::declval<const int3&>()),
                             std::strong_ordering>);
static_assert(std::is_same_v<decltype(std::declval<const vstd::array<less_only, 2>&>() <=>
                                      std::declval<const vstd::array<less_only, 2>&>()),
                             std::weak_ordering>);
static_assert(std::is_same_v<decltype(std::declval<const double2&>() <=> std::declval<const double2&>()),
                             std::partial_ordering>);
static_assert(std::is_same_v<decltype(std::declval<const vstd::array<std::string, 2>&>() <=>
                                      std::declval<const vstd::array<std::string, 2>&>()),
                             std::strong_ordering>);
static_assert(std::is_same_v<decltype(std::declval<const vstd::array<int, 0>&>() <=>
                                      std::declval<const vstd::array<int, 0>&>()),
                             std::strong_ordering>);
static_assert(std::three_way_comparable<int3>);
static_assert(std::equality_comparable<int3>);
static_assert(std::totally_ordered<int3>);
static_assert(std::equality_comparable<vstd::array<std::string, 2>>);
static_assert(std::three_way_comparable<vstd::array<less_only, 2>>);

constexpr bool constant_comparisons()
{
    constexpr int3 a {1, 2, 3};
    constexpr int3 same {1, 2, 3};
    constexpr int3 less {1, 2, 2};
    constexpr int3 greater {1, 3, 0};

    bool ok {a == same && !(a != same) && a != less && a != greater && !(a == less)};
    ok = ok && less < a && a < greater && a <= same && a >= same && a > less && greater > a;
    ok = ok && !(a < same) && !(a > same) && !(a < less) && !(a > greater);
    ok = ok && (a <=> same) == 0 && (a <=> less) > 0 && (a <=> greater) < 0;
    ok = ok && std::is_eq(a <=> same) && std::is_gt(a <=> less) && std::is_lt(a <=> greater);

    constexpr vstd::array<less_only, 2> p {{{1}, {2}}};
    constexpr vstd::array<less_only, 2> q {{{1}, {3}}};
    ok = ok && p < q && p <= q && q > p && q >= p && !(q < p) && std::is_lt(p <=> q) && std::is_gt(q <=> p) &&
         std::is_eq(p <=> p);

    constexpr double nan {std::numeric_limits<double>::quiet_NaN()};
    constexpr double2 x {1.0, nan};
    constexpr double2 y {1.0, nan};
    constexpr double2 z {2.0, nan};
    ok = ok && (x <=> y) == std::partial_ordering::unordered && !(x == y) && x != y;
    ok = ok && !(x < y) && !(x <= y) && !(x > y) && !(x >= y);
    ok = ok && std::is_lt(x <=> z) && x < z && z > x && std::is_gt(z <=> x);

    constexpr vstd::array<int, 0> e1 {};
    constexpr vstd::array<int, 0> e2 {};
    ok = ok && e1 == e2 && !(e1 != e2) && !(e1 < e2) && e1 <= e2 && !(e1 > e2) && e1 >= e2 && std::is_eq(e1 <=> e2);

    return ok;
}

static_assert(constant_comparisons());

TEST(array_nonmembers, integer_comparisons)
{
    const int3 a {1, 2, 3};
    const int3 same {1, 2, 3};
    const int3 differs_last {1, 2, 4};
    const int3 differs_first {0, 9, 9};
    const int3 differs_middle {1, 3, 0};

    CHECK(a == same);
    CHECK(!(a != same));
    CHECK(!(a < same));
    CHECK(a <= same);
    CHECK(!(a > same));
    CHECK(a >= same);
    CHECK(std::is_eq(a <=> same));
    CHECK((a <=> same) == std::strong_ordering::equal);

    CHECK(!(a == differs_last));
    CHECK(a != differs_last);
    CHECK(a < differs_last);
    CHECK(a <= differs_last);
    CHECK(!(a > differs_last));
    CHECK(!(a >= differs_last));
    CHECK((a <=> differs_last) == std::strong_ordering::less);

    CHECK(a > differs_first);
    CHECK(a >= differs_first);
    CHECK(!(a < differs_first));
    CHECK(!(a <= differs_first));
    CHECK(a != differs_first);
    CHECK((a <=> differs_first) == std::strong_ordering::greater);

    // The first difference decides, whatever follows it
    CHECK(a < differs_middle);
    CHECK(differs_middle > a);
    CHECK((differs_middle <=> a) == std::strong_ordering::greater);

    const vstd::array<int, 1> one {5};
    const vstd::array<int, 1> other {6};
    CHECK(one < other);
    CHECK(one != other);
    CHECK(one == one);
}

TEST(array_nonmembers, other_element_comparisons)
{
    // A class type with a non-trivial copy
    const vstd::array<std::string, 2> s {"abc", "def"};
    const vstd::array<std::string, 2> t {"abc", "def"};
    const vstd::array<std::string, 2> u {"abc", "deg"};
    CHECK(s == t);
    CHECK(s != u);
    CHECK(s < u);
    CHECK(u >= s);
    CHECK(std::is_lt(s <=> u));
    CHECK(std::is_eq(s <=> t));

    // Only operator<: the weak ordering of synth-three-way
    const vstd::array<less_only, 3> a {{{1}, {2}, {3}}};
    const vstd::array<less_only, 3> b {{{1}, {2}, {3}}};
    const vstd::array<less_only, 3> c {{{1}, {2}, {4}}};
    const vstd::array<less_only, 3> d {{{0}, {9}, {9}}};
    CHECK((a <=> b) == std::weak_ordering::equivalent);
    CHECK((a <=> c) == std::weak_ordering::less);
    CHECK((c <=> a) == std::weak_ordering::greater);
    CHECK((a <=> d) == std::weak_ordering::greater);
    CHECK(a < c);
    CHECK(a <= c);
    CHECK(a <= b);
    CHECK(a >= b);
    CHECK(c > a);
    CHECK(c >= a);
    CHECK(!(a < b));
    CHECK(!(a > b));
    CHECK(d < a);

    // Doubles, with and without a NaN
    const double nan {std::numeric_limits<double>::quiet_NaN()};
    const double2 p {1.0, 2.0};
    const double2 q {1.0, 2.0};
    const double2 r {1.0, 3.0};
    const double2 n1 {1.0, nan};
    const double2 n2 {1.0, nan};
    const double2 n3 {2.0, nan};
    const double2 n4 {nan, 0.0};

    CHECK(p == q);
    CHECK(!(p != q));
    CHECK(p < r);
    CHECK(std::is_lt(p <=> r));
    CHECK(std::is_eq(p <=> q));
    CHECK((p <=> q) == std::partial_ordering::equivalent);
    CHECK((p <=> r) == std::partial_ordering::less);
    CHECK((r <=> p) == std::partial_ordering::greater);

    CHECK((n1 <=> n2) == std::partial_ordering::unordered);
    CHECK((n1 <=> p) == std::partial_ordering::unordered);
    CHECK((n4 <=> p) == std::partial_ordering::unordered);
    CHECK(!std::is_eq(n1 <=> n2));
    CHECK(!std::is_lt(n1 <=> n2));
    CHECK(!std::is_gt(n1 <=> n2));
    CHECK(!std::is_lteq(n1 <=> n2));
    CHECK(!std::is_gteq(n1 <=> n2));
    CHECK(std::is_neq(n1 <=> n2));
    CHECK(!(n1 == n2));
    CHECK(n1 != n2);
    CHECK(!(n1 < n2));
    CHECK(!(n1 <= n2));
    CHECK(!(n1 > n2));
    CHECK(!(n1 >= n2));

    // A difference before the NaN decides: the NaN is never reached.
    CHECK(std::is_lt(n1 <=> n3));
    CHECK(n1 < n3);
    CHECK(n3 > n1);
    CHECK(!(n1 == n3));

    // An array holding a NaN is not equal to itself.
    CHECK(!(n1 == n1));

    // Different elements of an array of arrays are not compared with ==, but the array of arrays of arrays is.
    const vstd::array<vstd::array<int, 2>, 2> m1 {{{1, 2}, {3, 4}}};
    const vstd::array<vstd::array<int, 2>, 2> m2 {{{1, 2}, {3, 5}}};
    CHECK(m1 != m2);
    CHECK(m1 < m2);
    CHECK(m1 == m1);

    // N == 0
    const vstd::array<std::string, 0> e1 {};
    const vstd::array<std::string, 0> e2 {};
    CHECK(e1 == e2);
    CHECK(!(e1 != e2));
    CHECK(!(e1 < e2));
    CHECK(e1 <= e2);
    CHECK(!(e1 > e2));
    CHECK(e1 >= e2);
    CHECK(std::is_eq(e1 <=> e2));

    // Const elements
    const vstd::array<const int, 2> ci {1, 2};
    const vstd::array<const int, 2> cj {1, 3};
    CHECK(ci != cj);
    CHECK(ci < cj);
}

// swap

static_assert(std::is_swappable_v<int3>);
static_assert(std::is_nothrow_swappable_v<int3>);
static_assert(std::is_swappable_v<vstd::array<std::string, 2>>);
static_assert(std::is_swappable_v<vstd::array<may_throw_swap, 2>>);
static_assert(!std::is_nothrow_swappable_v<vstd::array<may_throw_swap, 2>>);
static_assert(!noexcept(vstd::swap(std::declval<vstd::array<may_throw_swap, 2>&>(),
                                   std::declval<vstd::array<may_throw_swap, 2>&>())));
static_assert(noexcept(vstd::swap(std::declval<int3&>(), std::declval<int3&>())));
static_assert(std::is_swappable_v<vstd::array<counted, 4>>);
static_assert(std::is_nothrow_swappable_v<vstd::array<counted, 4>>);
static_assert(!std::is_swappable_v<vstd::array<not_swappable, 2>>);
static_assert(!std::is_swappable_v<vstd::array<const int, 2>>);

// N == 0: swappable whatever the element type is, and nothing is swapped
static_assert(std::is_swappable_v<vstd::array<int, 0>>);
static_assert(std::is_nothrow_swappable_v<vstd::array<int, 0>>);
static_assert(std::is_swappable_v<vstd::array<not_swappable, 0>>);

constexpr bool constant_swap()
{
    int3 a {1, 2, 3};
    int3 b {4, 5, 6};
    vstd::swap(a, b);

    bool ok {a[0] == 4 && a[2] == 6 && b[0] == 1 && b[2] == 3};

    a.swap(b);
    ok = ok && a[0] == 1 && b[0] == 4;

    using std::swap;
    swap(a, b);
    ok = ok && a[1] == 5 && b[1] == 2;

    vstd::array<int, 0> e {};
    vstd::array<int, 0> f {};
    vstd::swap(e, f);
    e.swap(f);

    return ok && e.size() == 0U;
}

static_assert(constant_swap());

TEST(array_nonmembers, swap)
{
    vstd::array<int, 3> a {1, 2, 3};
    vstd::array<int, 3> b {4, 5, 6};

    vstd::swap(a, b);
    CHECK_EQ_INT(a[0], 4);
    CHECK_EQ_INT(a[1], 5);
    CHECK_EQ_INT(a[2], 6);
    CHECK_EQ_INT(b[0], 1);
    CHECK_EQ_INT(b[1], 2);
    CHECK_EQ_INT(b[2], 3);

    {
        using std::swap;
        swap(a, b);
    }

    CHECK_EQ_INT(a[0], 1);
    CHECK_EQ_INT(b[2], 6);

    std::ranges::swap(a, b);
    CHECK_EQ_INT(a[0], 4);
    CHECK_EQ_INT(b[0], 1);

    vstd::swap(a, a);
    CHECK_EQ_INT(a[0], 4);
    CHECK_EQ_INT(a[2], 6);

    // Class elements
    vstd::array<std::string, 2> s {"left", "L"};
    vstd::array<std::string, 2> t {"right", "R"};
    vstd::swap(s, t);
    CHECK_EQ_STR(s[0], "right");
    CHECK_EQ_STR(t[1], "L");

    // An element with its own swap, found by argument-dependent lookup: it is called once per element, member or not.
    vstd::array<counted, 3> x {{{1}, {2}, {3}}};
    vstd::array<counted, 3> y {{{4}, {5}, {6}}};

    counted_swaps = 0;
    vstd::swap(x, y);
    CHECK_EQ_INT(counted_swaps, 3);
    CHECK_EQ_INT(x[0].v, 4);
    CHECK_EQ_INT(x[2].v, 6);
    CHECK_EQ_INT(y[1].v, 2);

    counted_swaps = 0;
    x.swap(y);
    CHECK_EQ_INT(counted_swaps, 3);
    CHECK_EQ_INT(x[0].v, 1);
    CHECK_EQ_INT(y[2].v, 6);

    // A swap that may throw
    vstd::array<may_throw_swap, 2> m {{{1}, {2}}};
    vstd::array<may_throw_swap, 2> n {{{3}, {4}}};
    vstd::swap(m, n);
    CHECK_EQ_INT(m[0].v, 3);
    CHECK_EQ_INT(n[1].v, 2);

    // Move-only elements
    vstd::array<std::unique_ptr<int>, 2> p {};
    vstd::array<std::unique_ptr<int>, 2> q {};
    p[0] = std::make_unique<int>(1);
    q[1] = std::make_unique<int>(2);
    vstd::swap(p, q);
    CHECK(p[0] == nullptr);
    CHECK_EQ_INT(*p[1], 2);
    CHECK_EQ_INT(*q[0], 1);
}

// to_array

namespace to_array_checks {

constexpr bool lvalue_and_rvalue()
{
    int lv[3] {1, 2, 3};
    const vstd::array<int, 3> a {vstd::to_array(lv)};
    const vstd::array<int, 3> b {vstd::to_array(std::move(lv))};
    const vstd::array<long, 3> c {vstd::to_array<long>({4, 5, 6})};
    const vstd::array<int, 2> d {vstd::to_array({7, 8})};
    const auto e {vstd::to_array("xy")};

    return a[0] == 1 && a[2] == 3 && b[1] == 2 && c[0] == 4 && c[2] == 6 && d[1] == 8 && e.size() == 3U && e[0] == 'x' &&
           e[2] == '\0';
}

static_assert(lvalue_and_rvalue());

constexpr int const_source[3] {1, 2, 3};

static_assert(std::is_same_v<decltype(vstd::to_array(const_source)), vstd::array<int, 3>>);
static_assert(vstd::to_array(const_source)[1] == 2);
static_assert(std::is_same_v<decltype(vstd::to_array("abc")), vstd::array<char, 4>>);
static_assert(vstd::to_array("abc").size() == 4U);
static_assert(vstd::to_array("abc")[3] == '\0');
static_assert(std::is_same_v<decltype(vstd::to_array({1, 2, 3})), vstd::array<int, 3>>);
static_assert(std::is_same_v<decltype(vstd::to_array<long>({1, 2, 3})), vstd::array<long, 3>>);
static_assert(std::is_same_v<decltype(vstd::to_array({1.0, 2.0})), vstd::array<double, 2>>);

} // namespace to_array_checks

TEST(array_nonmembers, to_array)
{
    int lv[4] {1, 2, 3, 4};
    const auto a {vstd::to_array(lv)};
    static_assert(std::is_same_v<std::remove_const_t<decltype(a)>, vstd::array<int, 4>>);
    CHECK_EQ_INT(a[0], 1);
    CHECK_EQ_INT(a[3], 4);

    // A copy: changing the source leaves the array alone.
    lv[0] = 100;
    CHECK_EQ_INT(a[0], 1);

    const int cl[3] {7, 8, 9};
    const auto b {vstd::to_array(cl)};
    static_assert(std::is_same_v<std::remove_const_t<decltype(b)>, vstd::array<int, 3>>);
    CHECK_EQ_INT(b[2], 9);

    // A string literal: the terminating null is an element, and const is removed.
    const auto s {vstd::to_array("abc")};
    static_assert(std::is_same_v<std::remove_const_t<decltype(s)>, vstd::array<char, 4>>);
    CHECK_EQ_SIZE(s.size(), 4U);
    CHECK_EQ_INT(s[0], 'a');
    CHECK_EQ_INT(s[2], 'c');
    CHECK_EQ_INT(s[3], '\0');
    CHECK_EQ_STR(s.data(), "abc");

    auto w {vstd::to_array(L"hi")};
    static_assert(std::is_same_v<decltype(w), vstd::array<wchar_t, 3>>);
    w[0] = L'H';
    CHECK(w[0] == L'H');

    // A braced list (an rvalue array), with and without the element type
    const auto d {vstd::to_array({1, 2, 3})};
    const auto e {vstd::to_array<long>({1, 2, 3})};
    const auto f {vstd::to_array<std::string>({"a", "bc"})};
    static_assert(std::is_same_v<std::remove_const_t<decltype(d)>, vstd::array<int, 3>>);
    static_assert(std::is_same_v<std::remove_const_t<decltype(e)>, vstd::array<long, 3>>);
    static_assert(std::is_same_v<std::remove_const_t<decltype(f)>, vstd::array<std::string, 2>>);
    CHECK_EQ_INT(d[2], 3);
    CHECK_EQ_INT(e[1], 2L);
    CHECK_EQ_STR(f[1], "bc");

    // Class elements, copied from an lvalue array
    const std::string strings[2] {"copied", "also"};
    const auto g {vstd::to_array(strings)};
    CHECK_EQ_STR(g[0], "copied");
    CHECK_EQ_STR(strings[0], "copied");

    // An rvalue array moves its elements
    std::string movable[2] {"a string that is long enough to leave the small buffer", "another long string, too"};
    const auto h {vstd::to_array(std::move(movable))};
    CHECK_EQ_STR(h[0], "a string that is long enough to leave the small buffer");
    CHECK_EQ_STR(h[1], "another long string, too");
    CHECK(movable[0].empty());
    CHECK(movable[1].empty());

    // Move-only elements: only the rvalue overload applies.
    std::unique_ptr<int> owners[2] {std::make_unique<int>(1), std::make_unique<int>(2)};
    const auto moved {vstd::to_array(std::move(owners))};
    static_assert(std::is_same_v<std::remove_const_t<decltype(moved)>, vstd::array<std::unique_ptr<int>, 2>>);
    CHECK(owners[0] == nullptr);
    CHECK(owners[1] == nullptr);
    CHECK_EQ_INT(*moved[0], 1);
    CHECK_EQ_INT(*moved[1], 2);

    const auto from_list {
        vstd::to_array({std::make_unique<int>(5), std::make_unique<int>(6), std::make_unique<int>(7)})};
    static_assert(std::is_same_v<std::remove_const_t<decltype(from_list)>, vstd::array<std::unique_ptr<int>, 3>>);
    CHECK_EQ_INT(*from_list[0], 5);
    CHECK_EQ_INT(*from_list[2], 7);

    // The result compares as the array of the same elements
    CHECK(vstd::to_array({1, 2, 3}) == (vstd::array<int, 3> {1, 2, 3}));
    CHECK(vstd::to_array({1, 2, 3}) < (vstd::array<int, 3> {1, 2, 4}));
}

// get, tuple_size and tuple_element

static_assert(std::tuple_size_v<vstd::array<int, 3>> == 3U);
static_assert(std::tuple_size_v<const vstd::array<int, 3>> == 3U);
static_assert(std::tuple_size_v<vstd::array<std::string, 7>> == 7U);
static_assert(std::tuple_size_v<vstd::array<int, 0>> == 0U);
static_assert(std::is_same_v<std::tuple_element_t<0, vstd::array<int, 3>>, int>);
static_assert(std::is_same_v<std::tuple_element_t<2, vstd::array<int, 3>>, int>);
static_assert(std::is_same_v<std::tuple_element_t<1, vstd::array<std::string, 2>>, std::string>);
static_assert(std::is_same_v<std::tuple_element_t<0, const vstd::array<int, 3>>, const int>);
static_assert(std::is_same_v<std::tuple_element_t<1, vstd::array<const int, 3>>, const int>);
static_assert(std::is_same_v<std::tuple_element_t<1, vstd::array<int[2], 3>>, int[2]>);

static_assert(std::is_same_v<decltype(vstd::get<0>(std::declval<vstd::array<int, 3>&>())), int&>);
static_assert(std::is_same_v<decltype(vstd::get<2>(std::declval<vstd::array<int, 3>&&>())), int&&>);
static_assert(std::is_same_v<decltype(vstd::get<1>(std::declval<const vstd::array<int, 3>&>())), const int&>);
static_assert(std::is_same_v<decltype(vstd::get<1>(std::declval<const vstd::array<int, 3>&&>())), const int&&>);
static_assert(std::is_same_v<decltype(vstd::get<0>(std::declval<vstd::array<std::string, 1>&>())), std::string&>);
static_assert(std::is_same_v<decltype(vstd::get<0>(std::declval<vstd::array<const int, 1>&>())), const int&>);
static_assert(noexcept(vstd::get<0>(std::declval<vstd::array<int, 3>&>())));
static_assert(noexcept(vstd::get<0>(std::declval<vstd::array<int, 3>&&>())));
static_assert(noexcept(vstd::get<0>(std::declval<const vstd::array<int, 3>&>())));
static_assert(noexcept(vstd::get<0>(std::declval<const vstd::array<int, 3>&&>())));

constexpr bool constant_get()
{
    vstd::array<int, 3> a {1, 2, 3};
    const vstd::array<int, 3>& ca {a};

    bool ok {vstd::get<0>(a) == 1 && vstd::get<2>(ca) == 3 && &vstd::get<1>(a) == &a[1] && &vstd::get<1>(ca) == &a[1]};
    vstd::get<0>(a) = 10;
    vstd::get<2>(a) += 5;
    ok = ok && a[0] == 10 && a[2] == 8;

    int moved {vstd::get<1>(std::move(a))};
    ok = ok && moved == 2;

    const int copied {vstd::get<1>(std::move(ca))};
    ok = ok && copied == 2;

    auto [x, y, z] = a;
    ok = ok && x == 10 && y == 2 && z == 8;

    auto& [rx, ry, rz] = a;
    rx = 1;
    rz = 3;
    ok = ok && a[0] == 1 && a[2] == 3 && ry == 2;

    return ok;
}

static_assert(constant_get());

TEST(array_nonmembers, get_and_tuple_interface)
{
    vstd::array<int, 3> a {1, 2, 3};
    const vstd::array<int, 3>& ca {a};

    CHECK_EQ_INT(vstd::get<0>(a), 1);
    CHECK_EQ_INT(vstd::get<1>(a), 2);
    CHECK_EQ_INT(vstd::get<2>(a), 3);
    CHECK_EQ_INT(vstd::get<2>(ca), 3);
    CHECK_EQ_PTR(&vstd::get<1>(a), &a[1]);
    CHECK_EQ_PTR(&vstd::get<1>(ca), &a[1]);

    vstd::get<1>(a) = 20;
    CHECK_EQ_INT(a[1], 20);

    int&& rv {vstd::get<0>(std::move(a))};
    CHECK_EQ_PTR(&rv, &a[0]);
    const int&& crv {vstd::get<2>(std::move(ca))};
    CHECK_EQ_PTR(&crv, &a[2]);

    // An rvalue array's element can be moved from
    vstd::array<std::string, 2> s {"a long string, far beyond the small buffer of any string", "b"};
    const std::string taken {vstd::get<0>(std::move(s))};
    CHECK_EQ_STR(taken, "a long string, far beyond the small buffer of any string");
    CHECK(s[0].empty());
    CHECK_EQ_STR(s[1], "b");

    vstd::array<std::unique_ptr<int>, 1> u {};
    u[0] = std::make_unique<int>(3);
    const std::unique_ptr<int> v {vstd::get<0>(std::move(u))};
    CHECK_EQ_INT(*v, 3);
    CHECK(u[0] == nullptr);
}

TEST(array_nonmembers, structured_bindings)
{
    vstd::array<int, 3> a {1, 2, 3};

    // By value: copies, so writing leaves the array alone.
    {
        auto [x, y, z] = a;
        CHECK_EQ_INT(x, 1);
        CHECK_EQ_INT(y, 2);
        CHECK_EQ_INT(z, 3);
        x = 100;
        CHECK_EQ_INT(a[0], 1);
        CHECK_EQ_INT(x, 100);
        CHECK(&x != &a[0]);
    }

    // By reference: writing goes through.
    {
        auto& [x, y, z] = a;
        CHECK_EQ_PTR(&x, &a[0]);
        CHECK_EQ_PTR(&z, &a[2]);
        x = 10;
        y = 20;
        z = 30;
        CHECK_EQ_INT(a[0], 10);
        CHECK_EQ_INT(a[1], 20);
        CHECK_EQ_INT(a[2], 30);
    }

    // By const reference
    {
        const auto& [x, y, z] = a;
        CHECK_EQ_INT(x + y + z, 60);
        static_assert(std::is_same_v<decltype(x), const int>);
        CHECK_EQ_PTR(&y, &a[1]);
    }

    // By forwarding reference to an rvalue
    {
        auto&& [x, y, z] = vstd::array<int, 3> {7, 8, 9};
        CHECK_EQ_INT(x, 7);
        CHECK_EQ_INT(z, 9);
        x = 70;
        CHECK_EQ_INT(x + y, 78);
    }

    // The types of the names
    {
        vstd::array<std::string, 2> s {"first", "second"};
        auto& [p, q] = s;
        static_assert(std::is_same_v<decltype(p), std::string>);
        p += "!";
        CHECK_EQ_STR(s[0], "first!");
        CHECK_EQ_STR(q, "second");

        const vstd::array<double, 2> d {1.5, 2.5};
        const auto& [m, n] = d;
        static_assert(std::is_same_v<decltype(m), const double>);
        CHECK(m < n);
    }

    // One element
    {
        vstd::array<int, 1> one {4};
        auto& [only] = one;
        only = 5;
        CHECK_EQ_INT(one[0], 5);
    }
}

// Class template argument deduction

constexpr vstd::array deduced_ints {1, 2, 3};
constexpr vstd::array deduced_chars {'a', 'b'};
constexpr vstd::array deduced_doubles {1.5, 2.5, 3.5, 4.5};

static_assert(std::is_same_v<std::remove_const_t<decltype(deduced_ints)>, vstd::array<int, 3>>);
static_assert(std::is_same_v<std::remove_const_t<decltype(deduced_chars)>, vstd::array<char, 2>>);
static_assert(std::is_same_v<std::remove_const_t<decltype(deduced_doubles)>, vstd::array<double, 4>>);
static_assert(deduced_ints.size() == 3U);
static_assert(deduced_ints[2] == 3);
static_assert(deduced_chars.back() == 'b');
static_assert(vstd::array {1, 2, 3, 4, 5}.size() == 5U);
static_assert(std::is_same_v<decltype(vstd::array {1U}), vstd::array<unsigned, 1>>);

TEST(array_nonmembers, deduction)
{
    vstd::array a {1, 2, 3};
    static_assert(std::is_same_v<decltype(a), vstd::array<int, 3>>);
    CHECK_EQ_SIZE(a.size(), 3U);
    CHECK_EQ_INT(a[0], 1);
    CHECK_EQ_INT(a.back(), 3);

    vstd::array b = {1.5, 2.5};
    static_assert(std::is_same_v<decltype(b), vstd::array<double, 2>>);

    vstd::array c {std::string {"x"}};
    static_assert(std::is_same_v<decltype(c), vstd::array<std::string, 1>>);
    CHECK_EQ_STR(c[0], "x");

    // Arguments are deduced by value, so an array of const char* and not of arrays of char
    vstd::array d {"ab", "cd", "ef"};
    static_assert(std::is_same_v<decltype(d), vstd::array<const char*, 3>>);
    CHECK_EQ_STR(d[1], "cd");

    const int k {5};
    vstd::array e {k, k};
    static_assert(std::is_same_v<decltype(e), vstd::array<int, 2>>);

    int i {1};
    int j {2};
    vstd::array f {i, j};
    static_assert(std::is_same_v<decltype(f), vstd::array<int, 2>>);
    f[0] = 9;
    CHECK_EQ_INT(i, 1);

    vstd::array g {std::make_unique<int>(1), std::make_unique<int>(2)};
    static_assert(std::is_same_v<decltype(g), vstd::array<std::unique_ptr<int>, 2>>);
    CHECK_EQ_INT(*g[1], 2);
}

} // namespace
