// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The helpers that vlibcpp's contracts share.

#ifndef VLIBCPP_DETAIL_CONTRACTS_HPP
#define VLIBCPP_DETAIL_CONTRACTS_HPP

#include <vlibcpp/detail/config.hpp>

#include <cstddef>
#include <type_traits>

namespace vstd {
namespace detail {

// The types whose built-in == the cerastes front end reads: the integers, the enumerations and the pointers.
template <typename T>
concept contract_comparable = std::is_integral_v<std::remove_cv_t<T>> || std::is_enum_v<std::remove_cv_t<T>> ||
                              std::is_pointer_v<std::remove_cv_t<T>>;

// a == b for two values of a type that contract_comparable accepts (cv-qualified or not), and true for any other type.
// The value postconditions of the containers are stated for the element types whose == is built in (integers,
// enumerations and pointers).  For every other element type this is true, so the postcondition says nothing: the front
// end type-checks a contract of a member of a class template for every instance of the class, whether or not the member
// is ever called, so a contract that wrote a == b would break an instance of a type that has no ==.
template <typename T, typename U>
CERASTES_PURE constexpr bool contract_equal(const T& a, const U& b) noexcept
{
    if constexpr (contract_comparable<T> && contract_comparable<U> &&
                  std::is_same_v<std::remove_cv_t<T>, std::remove_cv_t<U>>)
    {
        return a == b;
    }
    else
    {
        return true;
    }
}

// The bodies of the quantifiers of the contracts over arrays, for cerastes_forall(f, args...): the first parameter is
// the quantified variable, the others take the arguments in order.  They are pure functions, not lambdas, because the
// front end reads a call of a pure function in the lambda of a function template's contract as a call from ordinary
// code and rejects it in every instance.  Each says "j is not an index of the array, or the elements at j are equal".
// The arguments of cerastes_forall must be lvalues, so a bound that is a template argument is a template argument of
// the function (N), and a bound that is a variable of a loop is a parameter (n).

// a[j] equals b[j] for every j < N.
template <typename T, typename U, std::size_t N>
CERASTES_PURE constexpr bool contract_equal_at(std::size_t j, const T* a, const U* b) noexcept
{
    return !(j < N) || contract_equal<T, U>(a[j], b[j]);
}

// a[j] equals b[j] for every j < n.
template <typename T, typename U>
CERASTES_PURE constexpr bool contract_equal_below(std::size_t j, const T* a, const U* b, std::size_t n) noexcept
{
    return !(j < n) || contract_equal<T, U>(a[j], b[j]);
}

// a[j] equals x for every j < N.
template <typename T, std::size_t N>
CERASTES_PURE constexpr bool contract_value_at(std::size_t j, const T* a, const T& x) noexcept
{
    return !(j < N) || contract_equal<T, T>(a[j], x);
}

// a[j] equals x for every j < n.
template <typename T>
CERASTES_PURE constexpr bool contract_value_below(std::size_t j, const T* a, const T& x, std::size_t n) noexcept
{
    return !(j < n) || contract_equal<T, T>(a[j], x);
}

// After a swap of a and b (the arrays are old_a and old_b on entry): a[j] is old_b[j] and b[j] is old_a[j] for every
// j < N.
template <typename T, std::size_t N>
CERASTES_PURE constexpr bool contract_swapped_at(std::size_t j, const T* a, const T* b, const T* old_a,
                                                 const T* old_b) noexcept
{
    return !(j < N) || (contract_equal<T, T>(a[j], old_b[j]) && contract_equal<T, T>(b[j], old_a[j]));
}

} // namespace detail
} // namespace vstd

#endif // VLIBCPP_DETAIL_CONTRACTS_HPP
