// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/concepts.hpp>
#include <cstddef>
#include <cstdio>

// tag::basic[]
struct point
{
    int x;
    int y;

    friend constexpr bool operator==(const point& a, const point& b) noexcept
    {
        return a.x == b.x && a.y == b.y;
    }
};

// A concept is a condition on types, and works in static_assert
static_assert(vstd::integral<int> && !vstd::integral<double>);
static_assert(vstd::regular<point> && !vstd::totally_ordered<point>);
static_assert(vstd::same_as<vstd::common_reference_t<int&, const int&>, const int&>);

// A constrained template parameter: remainder<double> does not exist
template <vstd::integral T>
constexpr T remainder(T a, T b)
{
    return static_cast<T>(a % b);
}

// A concept of two types in a requires-clause, and a callable concept
template <typename T, std::size_t N, typename U, typename Pred>
    requires vstd::equality_comparable_with<T, U> && vstd::predicate<Pred&, const T&>
constexpr std::size_t count_equal_if(const T (&values)[N], const U& wanted, Pred pred)
{
    std::size_t n {0U};

    for (const T& value : values)
    {
        if (value == wanted && pred(value))
        {
            ++n;
        }
    }

    return n;
}
// end::basic[]

// tag::subsumption[]
// Every type
template <typename T>
constexpr const char* kind(const T&)
{
    return "other";
}

// More constrained than the one above, so chosen for an integral type
template <vstd::integral T>
constexpr const char* kind(const T&)
{
    return "integral";
}

// signed_integral<T> is integral<T> && is_signed_v<T>, so it subsumes integral<T> and is chosen for a signed type
template <vstd::signed_integral T>
constexpr const char* kind(const T&)
{
    return "signed integral";
}
// end::subsumption[]

constexpr bool is_even(const int& v)
{
    return v % 2 == 0;
}

int main()
{
    // tag::basic[]
    constexpr int values[] {2, 3, 2, 5};
    std::printf("remainder(17, 5) = %d\n", remainder(17, 5));
    std::printf("count_equal_if(values, 2L, is_even) = %zu\n", count_equal_if(values, 2L, is_even));
    // end::basic[]

    // tag::subsumption[]
    std::printf("1.5: %s, 1U: %s, 1: %s\n", kind(1.5), kind(1U), kind(1));
    // end::subsumption[]

    if (remainder(17, 5) != 2 || count_equal_if(values, 2L, is_even) != 2U || count_equal_if(values, 3L, is_even) != 0U)
    {
        return 1;
    }

    if (kind(1.5)[0] != 'o' || kind(1U)[0] != 'i' || kind(1)[0] != 's')
    {
        return 1;
    }

    return 0;
}
