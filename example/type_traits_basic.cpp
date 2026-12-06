// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/type_traits.hpp>
#include <cstdio>

// tag::basic[]
struct point
{
    int x;
    int y;
};

enum class color : unsigned char
{
    red,
    green
};

// Categories, properties and transformations are values or types, and work in static_assert
static_assert(vstd::is_integral_v<int>);
static_assert(vstd::is_class_v<point> && vstd::is_aggregate_v<point>);
static_assert(vstd::is_enum_v<color>);
static_assert(vstd::is_same_v<vstd::remove_cvref_t<const point&>, point>);
static_assert(vstd::is_same_v<vstd::make_unsigned_t<int>, unsigned int>);
static_assert(vstd::is_same_v<vstd::decay_t<int (&)[3]>, int*>);
static_assert(vstd::rank_v<int[2][3]> == 2U);
static_assert(vstd::extent_v<int[2][3], 1> == 3U);

// A constrained function template
template <typename T>
    requires vstd::is_arithmetic_v<T>
constexpr T twice(T v)
{
    return static_cast<T>(v + v);
}

// if constexpr chooses on a trait
template <typename T>
constexpr const char* describe()
{
    if constexpr (vstd::is_pointer_v<T>)
    {
        return "pointer";
    }
    else if constexpr (vstd::is_enum_v<T>)
    {
        return "enumeration";
    }
    else if constexpr (vstd::is_integral_v<T>)
    {
        return vstd::is_signed_v<T> ? "signed integer" : "unsigned integer";
    }
    else if constexpr (vstd::is_class_v<T>)
    {
        return "class";
    }
    else
    {
        return "other";
    }
}

// The logical traits short-circuit, and enable_if selects an overload
template <typename T>
vstd::enable_if_t<vstd::conjunction_v<vstd::is_integral<T>, vstd::negation<vstd::is_same<T, bool>>>, int> to_int(T v)
{
    return static_cast<int>(v);
}
// end::basic[]

int main()
{
    // tag::basic[]
    std::printf("twice(21) = %d\n", twice(21));
    std::printf("int: %s, unsigned: %s, color: %s, point: %s, int*: %s, double: %s\n", describe<int>(),
                describe<unsigned>(), describe<color>(), describe<point>(), describe<int*>(), describe<double>());
    std::printf("to_int(7U) = %d\n", to_int(7U));
    std::printf("is_trivially_copyable<point>: %d, is_nothrow_default_constructible<point>: %d\n",
                static_cast<int>(vstd::is_trivially_copyable_v<point>),
                static_cast<int>(vstd::is_nothrow_default_constructible_v<point>));
    // end::basic[]

    if (twice(21) != 42 || to_int(7U) != 7 || !vstd::is_trivially_copyable_v<point> ||
        !vstd::is_nothrow_default_constructible_v<point>)
    {
        return 1;
    }

    const char* const a {describe<color>()};
    const char* const b {describe<int*>()};
    if (a[0] != 'e' || b[0] != 'p' || describe<point>()[0] != 'c' || describe<double>()[0] != 'o')
    {
        return 1;
    }

    return 0;
}
