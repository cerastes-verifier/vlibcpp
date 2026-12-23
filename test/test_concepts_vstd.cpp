// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The concepts with vlibcpp's own types, and beside std's: vstd::array with the object, comparison and swap concepts;
// and <vlibcpp.hpp> together with <concepts> in one program, where the concepts of the same name are different, and
// neither subsumes the other.

#include <vlibcpp.hpp>
#include <concepts>

#include "check.hpp"

#include <array>
#include <cstddef>
#include <memory>
#include <string>

namespace {

struct agg
{
    int a;
};

struct no_default
{
    explicit no_default(int);
};

struct unmovable
{
    unmovable() = default;
    unmovable(const unmovable&) = delete;
    unmovable& operator=(const unmovable&) = delete;
};

// vstd::array of a type is what the type is.
static_assert(vstd::regular<vstd::array<int, 3>>);
static_assert(vstd::totally_ordered<vstd::array<int, 3>>);
static_assert(vstd::regular<vstd::array<std::string, 2>>);
static_assert(vstd::totally_ordered<vstd::array<std::string, 2>>);
static_assert(vstd::regular<vstd::array<vstd::array<int, 2>, 2>>);
static_assert(vstd::totally_ordered<vstd::array<vstd::array<int, 2>, 2>>);
static_assert(vstd::semiregular<vstd::array<agg, 3>>);
static_assert(!vstd::totally_ordered<vstd::array<agg, 3>>);
static_assert(vstd::copyable<vstd::array<no_default, 3>>);
static_assert(!vstd::default_initializable<vstd::array<no_default, 3>>);
static_assert(vstd::movable<vstd::array<std::unique_ptr<int>, 3>>);
static_assert(!vstd::copyable<vstd::array<std::unique_ptr<int>, 3>>);
static_assert(!vstd::movable<vstd::array<unmovable, 3>>);
static_assert(!vstd::swappable<vstd::array<unmovable, 3>>);
static_assert(!vstd::movable<const vstd::array<int, 3>>);
static_assert(vstd::copy_constructible<vstd::array<const int, 3>>);
static_assert(!vstd::movable<vstd::array<const int, 3>>);
static_assert(vstd::equality_comparable<vstd::array<const int, 3>>);

// The array of no elements has none of its element type's limits.
static_assert(vstd::regular<vstd::array<int, 0>>);
static_assert(vstd::totally_ordered<vstd::array<int, 0>>);
static_assert(vstd::regular<vstd::array<no_default, 0>>);
static_assert(vstd::regular<vstd::array<unmovable, 0>>);

// Arrays of different types share nothing.
static_assert(vstd::equality_comparable_with<vstd::array<int, 3>, const vstd::array<int, 3>&>);
static_assert(!vstd::equality_comparable_with<vstd::array<int, 3>, vstd::array<int, 2>>);
static_assert(!vstd::equality_comparable_with<vstd::array<int, 3>, vstd::array<long, 3>>);
static_assert(!vstd::common_reference_with<vstd::array<int, 3>, std::array<int, 3>>);
static_assert(vstd::swappable_with<vstd::array<int, 3>&, vstd::array<int, 3>&>);
static_assert(!vstd::swappable_with<vstd::array<int, 3>&, vstd::array<int, 2>&>);
static_assert(!vstd::integral<vstd::array<int, 1>>);

// Each library's concepts answer the same about the other's array.
static_assert(std::regular<vstd::array<int, 3>> && std::totally_ordered<vstd::array<int, 3>>);
static_assert(vstd::regular<std::array<int, 3>> && vstd::totally_ordered<std::array<int, 3>>);
static_assert(std::swappable<vstd::array<int, 3>> && !std::swappable<vstd::array<unmovable, 3>>);
static_assert(vstd::swappable<std::array<int, 3>> && !vstd::swappable<std::array<unmovable, 3>>);

// vstd::NAME and std::NAME are different concepts: overloads constrained with each are ambiguous, even where vstd's is
// the stronger condition.
struct both_integral
{
    template <vstd::integral T>
    static constexpr int f(T);

    template <std::integral T>
    static constexpr int f(T);
};

struct signed_and_integral
{
    template <vstd::signed_integral T>
    static constexpr int f(T);

    template <std::integral T>
    static constexpr int f(T);
};

struct both_regular
{
    template <vstd::regular T>
    static constexpr int f(T);

    template <std::regular T>
    static constexpr int f(T);
};

struct vstd_only
{
    template <vstd::signed_integral T>
    static constexpr int f(T);

    template <vstd::integral T>
    static constexpr int f(T);
};

template <typename O>
concept takes_int = requires
{
    O::f(1);
};

static_assert(!takes_int<both_integral>);
static_assert(!takes_int<signed_and_integral>);
static_assert(!takes_int<both_regular>);
static_assert(takes_int<vstd_only>);

// ranges::swap of each library, on the other's types.
constexpr bool exchange()
{
    vstd::array<int, 2> a {{1, 2}};
    vstd::array<int, 2> b {{3, 4}};
    std::ranges::swap(a, b);
    std::array<int, 2> c {{1, 2}};
    std::array<int, 2> d {{3, 4}};
    vstd::ranges::swap(c, d);
    return a[0] == 3 && a[1] == 4 && b[0] == 1 && b[1] == 2 && c[0] == 3 && c[1] == 4 && d[0] == 1 && d[1] == 2;
}

static_assert(exchange());

template <typename T, std::size_t N>
    requires vstd::totally_ordered<T> && vstd::copyable<T>
constexpr T largest(const vstd::array<T, N>& a)
{
    T result {a[0U]};
    for (std::size_t i {1U}; i < N; ++i)
    {
        if (result < a[i])
        {
            result = a[i];
        }
    }
    return result;
}

} // namespace

TEST(concepts_vstd, arrays)
{
    CHECK(exchange());
    CHECK_EQ_INT(largest(vstd::array<int, 3> {{1, 7, 3}}), 7);
    CHECK_EQ_STR(largest(vstd::array<std::string, 2> {{"b", "a"}}), "b");
}
