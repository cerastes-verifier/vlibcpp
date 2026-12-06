// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// synth-three-way, the standard's exposition-only comparison: t <=> u when T and U are three-way comparable, otherwise
// a weak_ordering made from <.

#ifndef VLIBCPP_DETAIL_SYNTH_THREE_WAY_HPP
#define VLIBCPP_DETAIL_SYNTH_THREE_WAY_HPP

#include <vlibcpp/detail/config.hpp>
#include <vlibcpp/detail/contracts.hpp>

#include <compare>
#include <concepts>
#include <type_traits>
#include <utility>

namespace vstd {
namespace detail {

// The standard's boolean-testable.
template <typename B>
concept boolean_testable = std::convertible_to<B, bool> && requires(B&& b)
{
    { !std::forward<B>(b) } -> std::convertible_to<bool>;
};

// The type of synth-three-way(t, u): compare_three_way_result_t<T, U> when T and U are three-way comparable (not named
// otherwise, which is why this is not a std::conditional_t), else weak_ordering.
template <typename T, typename U>
struct synth_three_way_category_impl
{
    using type = std::weak_ordering;
};

template <typename T, typename U>
requires std::three_way_comparable_with<T, U>
struct synth_three_way_category_impl<T, U>
{
    using type = std::compare_three_way_result_t<T, U>;
};

template <typename T, typename U = T>
using synth_three_way_category = typename synth_three_way_category_impl<T, U>::type;

// t <=> u when std::three_way_comparable_with<T, U>, otherwise weak_ordering::less if t < u, greater if u < t and
// equivalent if neither.  The result is equal to 0 only when t and u compare equal (stated for the built-in types, see
// contract_equal).
template <typename T, typename U = T>
constexpr synth_three_way_category<T, U> synth_three_way(const T& t, const U& u)
    CERASTES_ENSURES(r, !(r == std::strong_ordering::equal) || contract_equal<T, U>(t, u))
    requires requires
    {
        { t < u } -> boolean_testable;
        { u < t } -> boolean_testable;
    }
{
    if constexpr (std::three_way_comparable_with<T, U>)
    {
        return t <=> u;
    }
    else
    {
        if (t < u)
        {
            return std::weak_ordering::less;
        }
        if (u < t)
        {
            return std::weak_ordering::greater;
        }
        return std::weak_ordering::equivalent;
    }
}

template <typename T, typename U = T>
using synth_three_way_result = decltype(synth_three_way(std::declval<const T&>(), std::declval<const U&>()));

} // namespace detail
} // namespace vstd

#endif // VLIBCPP_DETAIL_SYNTH_THREE_WAY_HPP
