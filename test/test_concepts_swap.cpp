// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// ranges::swap, and the concepts swappable and swappable_with that rest on it: each of the three forms of
// [concept.swappable] (a swap found by argument-dependent lookup, arrays element by element, two lvalues through a
// temporary), at run time and in constant evaluation, with its noexcept; and the operands that ranges::swap refuses.

#include <vlibcpp/array.hpp>
#include <vlibcpp/concepts.hpp>
#include "check.hpp"
#include "type_traits_types.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

namespace concepts_swap {

// A swap in the namespace of its class, which counts its calls, and does not throw.
struct adl
{
    int value;
    int swaps;
};

constexpr void swap(adl& a, adl& b) noexcept
{
    const int value {a.value};
    a.value = b.value;
    b.value = value;
    ++a.swaps;
    ++b.swaps;
}

// Not to be called: an array has neither class nor enumeration type, so its elements are swapped one by one.
[[maybe_unused]] constexpr void swap(adl (&a)[2], adl (&b)[2]) noexcept
{
    a[0].swaps = 100;
    b[0].swaps = 100;
}

// Assignable when const, so that a const lvalue can be swapped; a const rvalue binds to const T& but is no lvalue.
struct const_assignable
{
    int* p;

    const_assignable(const const_assignable&) = default;
    const const_assignable& operator=(const const_assignable&) const;
};

// A hidden friend, that may throw and returns a value; the class cannot be moved, so nothing else can swap it.
struct hidden
{
    int value;

    constexpr explicit hidden(int v) : value {v}
    {
    }

    hidden(const hidden&) = delete;
    hidden& operator=(const hidden&) = delete;

    friend constexpr int swap(hidden& a, hidden& b)
    {
        const int old {a.value};
        a.value = b.value;
        b.value = old;
        return 1;
    }
};

// An enumeration with its own swap, which marks its operands.
enum class color
{
    red,
    green,
    swapped
};

constexpr void swap(color& a, color& b) noexcept
{
    a = color::swapped;
    b = color::swapped;
}

// A union with its own swap, which marks its operands.
union either
{
    int value;
    char other;
};

constexpr void swap(either& a, either& b) noexcept
{
    a.value = 10;
    b.value = 20;
}

// Movable, with a deleted swap: that expression is not valid, so the temporary is used.
struct deleted_friend
{
    int value;

    friend void swap(deleted_friend&, deleted_friend&) = delete;
};

// Not movable, with a deleted swap: nothing is left.
struct deleted_friend_unmovable
{
    deleted_friend_unmovable() = default;
    deleted_friend_unmovable(const deleted_friend_unmovable&) = delete;
    deleted_friend_unmovable& operator=(const deleted_friend_unmovable&) = delete;

    friend void swap(deleted_friend_unmovable&, deleted_friend_unmovable&) = delete;
};

// Two types with a common reference, that are swapped with each other: a reference proxy.
struct proxy
{
    int* target;

    constexpr explicit(false) proxy(int& x) : target {&x}
    {
    }

    friend constexpr void swap(proxy a, proxy b) noexcept
    {
        const int value {*a.target};
        *a.target = *b.target;
        *b.target = value;
    }
};

// Swapped with int in one order only.
struct one_way
{
    explicit(false) one_way(int);

    friend void swap(one_way&, one_way&);
    friend void swap(one_way&, int&);
};

// Swapped with int in both orders, but without a common reference.
struct unrelated
{
    friend void swap(unrelated&, unrelated&);
    friend void swap(unrelated&, int&);
    friend void swap(int&, unrelated&);
};

// Swapped with int in both orders, and converts to int&, but not swapped with itself.
struct not_with_itself
{
    not_with_itself(const not_with_itself&) = delete;
    not_with_itself& operator=(const not_with_itself&) = delete;

    operator int&() const;

    friend void swap(not_with_itself&, int&);
    friend void swap(int&, not_with_itself&);
};

struct throwing_move
{
    throwing_move(throwing_move&&) noexcept(false);
    throwing_move& operator=(throwing_move&&) noexcept;
};

struct throwing_assign
{
    throwing_assign(throwing_assign&&) noexcept;
    throwing_assign& operator=(throwing_assign&&) noexcept(false);
};

} // namespace concepts_swap

// A namespace with a swap for every type: like std::swap, it is no more specialized than the deleted one, so it is
// never selected.
namespace concepts_swap_greedy {

template <typename T>
void swap(T&, T&);

struct movable
{
    int value;
};

struct unmovable
{
    unmovable() = default;
    unmovable(const unmovable&) = delete;
    unmovable& operator=(const unmovable&) = delete;
};

// More specialized than the deleted one, so selected.
template <typename T>
struct box
{
    T value;
};

template <typename T>
constexpr void swap(box<T>& a, box<T>& b) noexcept
{
    a.value = T {};
    b.value = T {};
}

} // namespace concepts_swap_greedy

// A class in vstd::ranges may have a hidden friend swap: the object is in an inline namespace.
namespace vstd {
namespace ranges {

struct concepts_swap_member
{
    int value;

    friend constexpr void swap(concepts_swap_member& a, concepts_swap_member& b) noexcept
    {
        a.value = 10;
        b.value = 20;
    }
};

} // namespace ranges
} // namespace vstd

namespace {

using namespace vlibcpp_test::tt;
using namespace concepts_swap;
namespace greedy = concepts_swap_greedy;

// ranges::swap(E1, E2) is valid for operands of the types and value categories of T and U.
template <typename T, typename U = T>
concept can_swap = requires
{
    vstd::ranges::swap(vstd::detail::declval<T>(), vstd::detail::declval<U>());
};

template <typename T, typename U = T>
inline constexpr bool nothrow_swap =
    noexcept(vstd::ranges::swap(vstd::detail::declval<T>(), vstd::detail::declval<U>()));

// Against std's.
#if defined(__EDG__)
// Fewer pairs under cerastes's front end, which evaluates the products slowly.
using concept_pairs = list<void, std::nullptr_t, int, const int, double, int&, int&&, int*, scoped_enum, int[3], agg,
                           concrete, pub_d, to_int, implicit_int, move_only>;
#else
using concept_pairs = pair_types;
#endif

VLIBCPP_CHECK_FOR_ALL(all_types, vstd::swappable<T> == std::swappable<T>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs, vstd::swappable_with<T, U> == std::swappable_with<T, U>);

// swappable
static_assert(vstd::swappable<int>);
static_assert(vstd::swappable<int&>);
static_assert(vstd::swappable<int*>);
static_assert(vstd::swappable<int[3]>);
static_assert(vstd::swappable<int[2][3]>);
static_assert(vstd::swappable<agg>);
static_assert(vstd::swappable<u_plain>);
static_assert(vstd::swappable<scoped_enum>);
static_assert(vstd::swappable<std::string>);
static_assert(vstd::swappable<move_only>);
static_assert(vstd::swappable<std::unique_ptr<int>>);
static_assert(vstd::swappable<std::unique_ptr<int>[2]>);
static_assert(vstd::swappable<adl>);
static_assert(vstd::swappable<adl[2]>);
static_assert(vstd::swappable<hidden>);
static_assert(vstd::swappable<hidden[2]>);
static_assert(vstd::swappable<deleted_friend>);
static_assert(vstd::swappable<greedy::movable>);
static_assert(!vstd::swappable<void>);
static_assert(!vstd::swappable<const int>);
static_assert(!vstd::swappable<const agg>);
static_assert(!vstd::swappable<const int[3]>);
static_assert(!vstd::swappable<int[]>);
static_assert(!vstd::swappable<fn_void>);
static_assert(!vstd::swappable<del_copy>);
static_assert(!vstd::swappable<del_copy[2]>);
static_assert(!vstd::swappable<with_const>);
static_assert(!vstd::swappable<throwing>); // not destructible, so not move constructible
static_assert(!vstd::swappable<deleted_friend_unmovable>);

// The only candidate is the deleted swap, or an unconstrained one that is no better: std::swappable's answer, and not
// is_swappable's, which finds the unconstrained one.
static_assert(!vstd::swappable<greedy::unmovable>);
static_assert(vstd::is_swappable_v<greedy::unmovable>);

// The operands: lvalues that are not const, of one type, and arrays of equal extent.
static_assert(can_swap<int&>);
static_assert(can_swap<int (&)[3]>);
static_assert(!can_swap<int>);
static_assert(!can_swap<int&, int>);
static_assert(!can_swap<int, int&>);
static_assert(!can_swap<const int&>);
static_assert(!can_swap<int&, const int&>);
static_assert(!can_swap<int&, long&>);
static_assert(!can_swap<pub_d&, base_a&>);
static_assert(!can_swap<int (&)[3], int (&)[2]>);
static_assert(!can_swap<int (&)[2][3], int (&)[3][3]>);
static_assert(!can_swap<int (&)[2][3], int (&)[2][2]>);
static_assert(!can_swap<int (&)[3], long (&)[3]>);
static_assert(!can_swap<int (&&)[3]>);
static_assert(!can_swap<const int (&)[3]>);
static_assert(!can_swap<int (&)[3], int*&>);
static_assert(can_swap<adl&>);
static_assert(!can_swap<adl>);
static_assert(!can_swap<const adl&>);
static_assert(!can_swap<adl&, int&>);
static_assert(can_swap<proxy>); // rvalues, with a swap that takes them
static_assert(can_swap<const proxy&, proxy>);
static_assert(can_swap<const const_assignable&>);
static_assert(can_swap<const const_assignable (&)[2]>);
static_assert(!can_swap<const const_assignable>);
static_assert(!can_swap<const const_assignable&, const const_assignable>);
static_assert(!can_swap<const const_assignable, const const_assignable&>);
static_assert(!can_swap<const const_assignable (&&)[2]>);
static_assert(!can_swap<const const_assignable (&)[2], const const_assignable (&&)[2]>);

// swappable_with
static_assert(!vstd::swappable_with<const const_assignable, const const_assignable>);
static_assert(vstd::swappable_with<int&, int&>);
static_assert(vstd::swappable_with<int (&)[3], int (&)[3]>);
static_assert(vstd::swappable_with<proxy, proxy>);
static_assert(vstd::swappable_with<proxy, int&>);
static_assert(vstd::swappable_with<int&, proxy>);
static_assert(!vstd::swappable_with<int, int>);
static_assert(!vstd::swappable_with<const int&, const int&>);
static_assert(!vstd::swappable_with<int&, long&>);
static_assert(!vstd::swappable_with<int&, int>);
static_assert(!vstd::swappable_with<void, void>);
static_assert(can_swap<one_way&, int&> && !can_swap<int&, one_way&>);
static_assert(!vstd::swappable_with<one_way&, int&>);
static_assert(!vstd::swappable_with<int&, one_way&>);
static_assert(can_swap<unrelated&, int&> && can_swap<int&, unrelated&>);
static_assert(!vstd::common_reference_with<unrelated&, int&>);
static_assert(!vstd::swappable_with<unrelated&, int&>);

static_assert(can_swap<not_with_itself&, int&> && can_swap<int&, not_with_itself&>);
static_assert(vstd::common_reference_with<not_with_itself&, int&>);
static_assert(!vstd::swappable_with<not_with_itself&, int&>);
static_assert(!vstd::swappable_with<int&, not_with_itself&>);

// noexcept: that of the swap found, of the element's swap, or of the move constructor and the move assignment.
static_assert(nothrow_swap<int&>);
static_assert(nothrow_swap<int (&)[2][3]>);
static_assert(nothrow_swap<std::unique_ptr<int>&>);
static_assert(nothrow_swap<adl&>);
static_assert(nothrow_swap<adl (&)[2]>);
static_assert(nothrow_swap<color&>);
static_assert(nothrow_swap<proxy>);
static_assert(can_swap<hidden&> && !nothrow_swap<hidden&>);
static_assert(can_swap<hidden (&)[2]> && !nothrow_swap<hidden (&)[2]>);
static_assert(can_swap<hidden (&)[2][2]> && !nothrow_swap<hidden (&)[2][2]>);
static_assert(can_swap<throwing_move&> && !nothrow_swap<throwing_move&>);
static_assert(can_swap<throwing_assign&> && !nothrow_swap<throwing_assign&>);
static_assert(can_swap<throwing_move (&)[2]> && !nothrow_swap<throwing_move (&)[2]>);
static_assert(nothrow_swap<vstd::array<int, 3>&>);
static_assert(nothrow_swap<vstd::array<int, 0>&>);
static_assert(nothrow_swap<vstd::array<hidden, 0>&>);
static_assert(can_swap<vstd::array<throwing_move, 2>&> && !nothrow_swap<vstd::array<throwing_move, 2>&>);
static_assert(nothrow_swap<vstd::array<throwing_move, 0>&>);

// It returns void, whatever the swap found returns.
static_assert(std::is_void_v<decltype(vstd::ranges::swap(vstd::detail::declval<hidden&>(),
                                                         vstd::detail::declval<hidden&>()))>);

// Each case as a function that is evaluated both at compile time and at run time.

constexpr bool scalars()
{
    int a {1};
    int b {2};
    vstd::ranges::swap(a, b);
    vstd::ranges::swap(a, a);
    int* p {&a};
    int* q {&b};
    vstd::ranges::swap(p, q);
    scoped_enum x {scoped_enum::a};
    scoped_enum y {scoped_enum::b};
    vstd::ranges::swap(x, y);
    return a == 2 && b == 1 && p == &b && q == &a && x == scoped_enum::b && y == scoped_enum::a;
}

constexpr bool arrays()
{
    int a[3] {1, 2, 3};
    int b[3] {4, 5, 6};
    vstd::ranges::swap(a, b);
    int m[2][2] {{1, 2}, {3, 4}};
    int n[2][2] {{5, 6}, {7, 8}};
    vstd::ranges::swap(m, n);
    return a[0] == 4 && a[1] == 5 && a[2] == 6 && b[0] == 1 && b[1] == 2 && b[2] == 3 && //
           m[0][0] == 5 && m[0][1] == 6 && m[1][0] == 7 && m[1][1] == 8 &&               //
           n[0][0] == 1 && n[0][1] == 2 && n[1][0] == 3 && n[1][1] == 4;
}

constexpr bool vstd_arrays()
{
    vstd::array<int, 3> a {{1, 2, 3}};
    vstd::array<int, 3> b {{4, 5, 6}};
    vstd::ranges::swap(a, b);
    vstd::array<int, 0> e {};
    vstd::array<int, 0> f {};
    vstd::ranges::swap(e, f);
    vstd::array<int, 1> c[2] {{{1}}, {{2}}};
    vstd::array<int, 1> d[2] {{{3}}, {{4}}};
    vstd::ranges::swap(c, d);
    return a[0] == 4 && a[1] == 5 && a[2] == 6 && b[0] == 1 && b[1] == 2 && b[2] == 3 && e == f && //
           c[0][0] == 3 && c[1][0] == 4 && d[0][0] == 1 && d[1][0] == 2;
}

constexpr bool found_by_lookup()
{
    adl a {1, 0};
    adl b {2, 0};
    vstd::ranges::swap(a, b);
    adl c[2] {{1, 0}, {2, 0}};
    adl d[2] {{3, 0}, {4, 0}};
    vstd::ranges::swap(c, d);
    color x {color::red};
    color y {color::green};
    vstd::ranges::swap(x, y);
    either u {1};
    either v {2};
    vstd::ranges::swap(u, v);
    greedy::box<int> i {1};
    greedy::box<int> j {2};
    vstd::ranges::swap(i, j);
    vstd::ranges::concepts_swap_member r {1};
    vstd::ranges::concepts_swap_member s {2};
    vstd::ranges::swap(r, s);
    return a.value == 2 && b.value == 1 && a.swaps == 1 && b.swaps == 1 &&         //
           c[0].value == 3 && c[1].value == 4 && d[0].value == 1 && d[1].value == 2 && //
           c[0].swaps == 1 && c[1].swaps == 1 && d[0].swaps == 1 && d[1].swaps == 1 && //
           x == color::swapped && y == color::swapped && //
           u.value == 10 && v.value == 20 && i.value == 0 && j.value == 0 && r.value == 10 && s.value == 20;
}

constexpr bool hidden_friends()
{
    hidden a {1};
    hidden b {2};
    vstd::ranges::swap(a, b);
    hidden c[2] {hidden {1}, hidden {2}};
    hidden d[2] {hidden {3}, hidden {4}};
    vstd::ranges::swap(c, d);
    return a.value == 2 && b.value == 1 && c[0].value == 3 && c[1].value == 4 && d[0].value == 1 && d[1].value == 2;
}

constexpr bool through_a_temporary()
{
    deleted_friend a {1};
    deleted_friend b {2};
    vstd::ranges::swap(a, b);
    greedy::movable c {3};
    greedy::movable d {4};
    vstd::ranges::swap(c, d);
    return a.value == 2 && b.value == 1 && c.value == 4 && d.value == 3;
}

constexpr bool proxies()
{
    int a {1};
    int b {2};
    vstd::ranges::swap(proxy {a}, proxy {b});
    const bool swapped {a == 2 && b == 1};
    vstd::ranges::swap(proxy {a}, b);
    return swapped && a == 1 && b == 2;
}

static_assert(scalars());
static_assert(arrays());
static_assert(vstd_arrays());
static_assert(found_by_lookup());
static_assert(hidden_friends());
static_assert(through_a_temporary());
static_assert(proxies());

} // namespace

TEST(concepts_swap, scalars)
{
    CHECK(scalars());
}

TEST(concepts_swap, arrays)
{
    CHECK(arrays());
    CHECK(vstd_arrays());
}

TEST(concepts_swap, found_by_lookup)
{
    CHECK(found_by_lookup());
    CHECK(hidden_friends());
    CHECK(proxies());
}

TEST(concepts_swap, through_a_temporary)
{
    CHECK(through_a_temporary());

    std::string s {"left"};
    std::string t {"right"};
    vstd::ranges::swap(s, t);
    CHECK_EQ_STR(s, "right");
    CHECK_EQ_STR(t, "left");
}

TEST(concepts_swap, move_only_types)
{
    std::unique_ptr<int> p {std::make_unique<int>(1)};
    std::unique_ptr<int> q {};
    const int* const object {p.get()};
    vstd::ranges::swap(p, q);
    CHECK(p == nullptr);
    CHECK_EQ_PTR(q.get(), object);

    std::unique_ptr<int> a[2] {std::make_unique<int>(1), std::make_unique<int>(2)};
    std::unique_ptr<int> b[2] {std::make_unique<int>(3), nullptr};
    vstd::ranges::swap(a, b);
    CHECK_EQ_INT(*a[0], 3);
    CHECK(a[1] == nullptr);
    CHECK_EQ_INT(*b[0], 1);
    CHECK_EQ_INT(*b[1], 2);

    vstd::array<std::unique_ptr<int>, 1> x {{std::make_unique<int>(5)}};
    vstd::array<std::unique_ptr<int>, 1> y {};
    vstd::ranges::swap(x, y);
    CHECK(x[0] == nullptr);
    CHECK_EQ_INT(*y[0], 5);
}
