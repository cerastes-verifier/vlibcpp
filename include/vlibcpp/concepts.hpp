// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// <vlibcpp/concepts.hpp>: the counterpart of <concepts>, in namespace vstd: every concept of that header, and the
// customization point object vstd::ranges::swap.  The concepts are vstd's own, defined with the traits of
// <vlibcpp/type_traits.hpp>, not std's: vstd::integral and std::integral are different concepts, and neither subsumes
// the other.  Nothing here uses a std trait or concept.
//
// Each concept is the formula of [concepts], with the same conjuncts in the same order, because which concept subsumes
// which is observable; the one exception is invocable, which is is_invocable_v and not a call of std::invoke (the same
// condition).  What each is written with, for cerastes (a trait T, a requires-expression R, or other concepts C;
// <vlibcpp/type_traits.hpp> says which traits are compiler builtins):
//   T: same_as, derived_from, integral, floating_point, destructible, invocable.
//   C: common_reference_with, move_constructible, copy_constructible, unsigned_integral, copyable, semiregular,
//      regular, regular_invocable, relation, equivalence_relation, strict_weak_order.
//   T and C: signed_integral, constructible_from, movable.
//   T and R: convertible_to (static_cast).
//   R: swappable (ranges::swap).
//   R and C: common_with (static_cast), default_initializable (T {} and ::new T), swappable_with (ranges::swap),
//      equality_comparable, equality_comparable_with, totally_ordered and totally_ordered_with (the comparison
//      operators, whose results are boolean-testable).
//   T, R and C: assignable_from (=), predicate (invoke_result_t, and a boolean-testable result).
// boolean-testable is convertible_to<bool>, of the value and of its negation (R).  ranges::swap is constrained by
// is_class, is_union and is_enum, by the validity of an unqualified swap, and by move_constructible and
// assignable_from.
// The concepts that name a common type or a common reference also use vstd's common_type_t and common_reference_t.
// A concept can state only the syntax: the semantic requirements of [concepts] ("models") are not checked.
//
// The comparison concepts of two types follow P2404 (C++23: a common reference to which a move-only type converts as an
// rvalue is enough) in every standard, as libstdc++ does.
//
// ranges::swap is the only function, and has no cerastes contract yet.

#ifndef VLIBCPP_CONCEPTS_HPP
#define VLIBCPP_CONCEPTS_HPP

#include <vlibcpp/detail/config.hpp>
#include <vlibcpp/type_traits.hpp>

#include <cstddef>

namespace vstd {

// Language-related concepts.

namespace detail {

// Through this concept, not is_same_v itself, same_as<T, U> and same_as<U, T> subsume each other.
template <typename T, typename U>
concept same_as_impl = is_same_v<T, U>;

} // namespace detail

template <typename T, typename U>
concept same_as = detail::same_as_impl<T, U> && detail::same_as_impl<U, T>;

template <typename Derived, typename Base>
concept derived_from =
    is_base_of_v<Base, Derived> &&
    is_convertible_v<const volatile Derived*, const volatile Base*>;

template <typename From, typename To>
concept convertible_to =
    is_convertible_v<From, To> &&
    requires
    {
        static_cast<To>(detail::declval<From>());
    };

template <typename T, typename U>
concept common_reference_with =
    same_as<common_reference_t<T, U>, common_reference_t<U, T>> &&
    convertible_to<T, common_reference_t<T, U>> &&
    convertible_to<U, common_reference_t<T, U>>;

template <typename T, typename U>
concept common_with =
    same_as<common_type_t<T, U>, common_type_t<U, T>> &&
    requires
    {
        static_cast<common_type_t<T, U>>(detail::declval<T>());
        static_cast<common_type_t<T, U>>(detail::declval<U>());
    } &&
    common_reference_with<add_lvalue_reference_t<const T>, add_lvalue_reference_t<const U>> &&
    common_reference_with<add_lvalue_reference_t<common_type_t<T, U>>,
                          common_reference_t<add_lvalue_reference_t<const T>, add_lvalue_reference_t<const U>>>;

template <typename T>
concept integral = is_integral_v<T>;

template <typename T>
concept signed_integral = integral<T> && is_signed_v<T>;

template <typename T>
concept unsigned_integral = integral<T> && !signed_integral<T>;

template <typename T>
concept floating_point = is_floating_point_v<T>;

template <typename LHS, typename RHS>
concept assignable_from =
    is_lvalue_reference_v<LHS> &&
    common_reference_with<const remove_reference_t<LHS>&, const remove_reference_t<RHS>&> &&
    requires(LHS lhs, RHS&& rhs)
    {
        { lhs = static_cast<RHS&&>(rhs) } -> same_as<LHS>;
    };

template <typename T>
concept destructible = is_nothrow_destructible_v<T>;

template <typename T, typename... Args>
concept constructible_from = destructible<T> && is_constructible_v<T, Args...>;

namespace detail {

// The definition "T t;" is well-formed: T can be default-initialized (so a const int cannot).
template <typename T>
inline constexpr bool is_default_initializable = requires
{
    ::new T;
};

} // namespace detail

template <typename T>
concept default_initializable =
    constructible_from<T> &&
    requires
    {
        T {};
    } &&
    detail::is_default_initializable<T>;

template <typename T>
concept move_constructible = constructible_from<T, T> && convertible_to<T, T>;

template <typename T>
concept copy_constructible =
    move_constructible<T> &&
    constructible_from<T, T&> && convertible_to<T&, T> &&
    constructible_from<T, const T&> && convertible_to<const T&, T> &&
    constructible_from<T, const T> && convertible_to<const T, T>;

namespace detail {
namespace ranges_swap {

// The context of [concept.swappable]: an unqualified swap with only this deleted function visible, so that a swap is
// found by argument-dependent lookup, and an unconstrained swap(T&, T&) is not selected (std::swap included).  Unlike
// swap_context of <vlibcpp/type_traits.hpp>, where std::swap is visible.
template <typename T>
void swap(T&, T&) = delete;

template <typename T>
concept class_or_enum = is_class_v<T> || is_union_v<T> || is_enum_v<T>;

template <typename T, typename U>
concept adl_swappable_with =
    (class_or_enum<remove_cvref_t<T>> || class_or_enum<remove_cvref_t<U>>) &&
    requires(T&& t, U&& u)
    {
        swap(static_cast<T&&>(t), static_cast<U&&>(u));
    };

template <typename T, typename U>
concept lvalue_arrays_of_equal_extent =
    is_lvalue_reference_v<T> && is_lvalue_reference_v<U> &&
    is_bounded_array_v<remove_reference_t<T>> && is_bounded_array_v<remove_reference_t<U>> &&
    extent_v<remove_reference_t<T>> == extent_v<remove_reference_t<U>>;

struct swap_fn
{
    // A swap found by argument-dependent lookup.
    template <typename T, typename U>
        requires adl_swappable_with<T, U>
    constexpr void operator()(T&& t, U&& u) const
        noexcept(noexcept(swap(static_cast<T&&>(t), static_cast<U&&>(u))))
    {
        static_cast<void>(swap(static_cast<T&&>(t), static_cast<U&&>(u)));
    }

    // Two lvalue arrays of equal extent, element by element (and so an array of arrays, recursively).  The parameters
    // are forwarding references here and below because T& would also bind to a const rvalue.
    template <typename T, typename U>
        requires lvalue_arrays_of_equal_extent<T, U> && requires(const swap_fn& self, T&& t, U&& u)
        {
            self(*t, *u);
        }
    constexpr void operator()(T&& t, U&& u) const
        noexcept(noexcept(detail::declval<const swap_fn&>()(*t, *u)))
    {
        for (std::size_t i {0U}; i < extent_v<remove_reference_t<T>>; ++i)
        {
            (*this)(t[i], u[i]);
        }
    }

    // Two lvalues of one type, through a temporary.
    template <typename T, typename U>
        requires (!adl_swappable_with<T, U> && is_lvalue_reference_v<T> && is_same_v<T, U> &&
                  move_constructible<remove_reference_t<T>> && assignable_from<T, remove_reference_t<T>>)
    constexpr void operator()(T&& t, U&& u) const
        noexcept(is_nothrow_move_constructible_v<remove_reference_t<T>> &&
                 is_nothrow_move_assignable_v<remove_reference_t<T>>)
    {
        remove_reference_t<T> temp(static_cast<remove_reference_t<T>&&>(t));
        t = static_cast<remove_reference_t<T>&&>(u);
        u = static_cast<remove_reference_t<T>&&>(temp);
    }
};

} // namespace ranges_swap
} // namespace detail

namespace ranges {

// In an inline namespace, so that the object does not conflict with a friend function swap that a class in
// vstd::ranges defines.
inline namespace cpo {

inline constexpr detail::ranges_swap::swap_fn swap {};

} // namespace cpo
} // namespace ranges

template <typename T>
concept swappable = requires(T& a, T& b)
{
    ranges::swap(a, b);
};

template <typename T, typename U>
concept swappable_with =
    common_reference_with<T, U> &&
    requires(T&& t, U&& u)
    {
        ranges::swap(static_cast<T&&>(t), static_cast<T&&>(t));
        ranges::swap(static_cast<U&&>(u), static_cast<U&&>(u));
        ranges::swap(static_cast<T&&>(t), static_cast<U&&>(u));
        ranges::swap(static_cast<U&&>(u), static_cast<T&&>(t));
    };

// Comparison concepts.

namespace detail {

template <typename T>
concept boolean_testable_impl = convertible_to<T, bool>;

// The standard's boolean-testable.
template <typename T>
concept boolean_testable = boolean_testable_impl<T> && requires(T&& t)
{
    { !static_cast<T&&>(t) } -> boolean_testable_impl;
};

// The standard's comparison-common-type-with (P2404).
template <typename T, typename U, typename C = common_reference_t<const T&, const U&>>
concept comparison_common_type_with_impl =
    same_as<common_reference_t<const T&, const U&>, common_reference_t<const U&, const T&>> &&
    requires
    {
        requires convertible_to<const T&, const C&> || convertible_to<T, const C&>;
        requires convertible_to<const U&, const C&> || convertible_to<U, const C&>;
    };

template <typename T, typename U>
concept comparison_common_type_with = comparison_common_type_with_impl<remove_cvref_t<T>, remove_cvref_t<U>>;

template <typename T, typename U>
concept weakly_equality_comparable_with = requires(const remove_reference_t<T>& t, const remove_reference_t<U>& u)
{
    { t == u } -> boolean_testable;
    { t != u } -> boolean_testable;
    { u == t } -> boolean_testable;
    { u != t } -> boolean_testable;
};

template <typename T, typename U>
concept partially_ordered_with = requires(const remove_reference_t<T>& t, const remove_reference_t<U>& u)
{
    { t < u } -> boolean_testable;
    { t > u } -> boolean_testable;
    { t <= u } -> boolean_testable;
    { t >= u } -> boolean_testable;
    { u < t } -> boolean_testable;
    { u > t } -> boolean_testable;
    { u <= t } -> boolean_testable;
    { u >= t } -> boolean_testable;
};

} // namespace detail

template <typename T>
concept equality_comparable = detail::weakly_equality_comparable_with<T, T>;

template <typename T, typename U>
concept equality_comparable_with =
    equality_comparable<T> && equality_comparable<U> &&
    detail::comparison_common_type_with<T, U> &&
    equality_comparable<common_reference_t<const remove_reference_t<T>&, const remove_reference_t<U>&>> &&
    detail::weakly_equality_comparable_with<T, U>;

template <typename T>
concept totally_ordered = equality_comparable<T> && detail::partially_ordered_with<T, T>;

template <typename T, typename U>
concept totally_ordered_with =
    totally_ordered<T> && totally_ordered<U> &&
    equality_comparable_with<T, U> &&
    totally_ordered<common_reference_t<const remove_reference_t<T>&, const remove_reference_t<U>&>> &&
    detail::partially_ordered_with<T, U>;

// Object concepts.

template <typename T>
concept movable = is_object_v<T> && move_constructible<T> && assignable_from<T&, T> && swappable<T>;

template <typename T>
concept copyable =
    copy_constructible<T> && movable<T> &&
    assignable_from<T&, T&> && assignable_from<T&, const T&> && assignable_from<T&, const T>;

template <typename T>
concept semiregular = copyable<T> && default_initializable<T>;

template <typename T>
concept regular = semiregular<T> && equality_comparable<T>;

// Callable concepts.  regular_invocable, equivalence_relation and strict_weak_order add only semantic requirements.

template <typename F, typename... Args>
concept invocable = is_invocable_v<F, Args...>;

template <typename F, typename... Args>
concept regular_invocable = invocable<F, Args...>;

template <typename F, typename... Args>
concept predicate = regular_invocable<F, Args...> && detail::boolean_testable<invoke_result_t<F, Args...>>;

template <typename R, typename T, typename U>
concept relation = predicate<R, T, T> && predicate<R, U, U> && predicate<R, T, U> && predicate<R, U, T>;

template <typename R, typename T, typename U>
concept equivalence_relation = relation<R, T, U>;

template <typename R, typename T, typename U>
concept strict_weak_order = relation<R, T, U>;

} // namespace vstd

#endif // VLIBCPP_CONCEPTS_HPP
