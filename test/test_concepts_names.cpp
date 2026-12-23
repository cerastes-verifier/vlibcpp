// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Names every name that <vlibcpp/concepts.hpp> provides (each concept, and ranges::swap), so that a name that is
// missing is a compile error.  Each concept is used as an expression of type bool, as the constraint of a template
// parameter (which only a concept can be), and in a requires-clause.  The answers are the other tests'
// (test_concepts_*.cpp).

#include <vlibcpp/concepts.hpp>
#include "check.hpp"

#include <type_traits>

namespace {

// A concept C, constrained as C<T, ARGS...>: satisfied by T.
#define NAME_CONCEPT(NAME, T, ...)                                                              \
    static_assert(std::is_same_v<decltype(vstd::NAME<T __VA_OPT__(, ) __VA_ARGS__>), bool>);    \
    template <vstd::NAME __VA_OPT__(<__VA_ARGS__>) X>                                           \
    constexpr int constrained_##NAME()                                                          \
    {                                                                                           \
        return 1;                                                                               \
    }                                                                                           \
    template <typename X>                                                                       \
        requires vstd::NAME<X __VA_OPT__(, ) __VA_ARGS__>                                       \
    constexpr int required_##NAME()                                                             \
    {                                                                                           \
        return 2;                                                                               \
    }                                                                                           \
    static_assert(constrained_##NAME<T>() + required_##NAME<T>() == 3)

using int_function = int (*)(int);
using int_relation = bool (*)(int, int);

// Language-related concepts.
NAME_CONCEPT(same_as, int, int);
NAME_CONCEPT(convertible_to, int, long);
NAME_CONCEPT(common_reference_with, int&, const int&);
NAME_CONCEPT(common_with, int, long);
NAME_CONCEPT(integral, int);
NAME_CONCEPT(signed_integral, int);
NAME_CONCEPT(unsigned_integral, unsigned);
NAME_CONCEPT(floating_point, double);
NAME_CONCEPT(assignable_from, int&, int);
NAME_CONCEPT(swappable, int);
NAME_CONCEPT(swappable_with, int&, int&);
NAME_CONCEPT(destructible, int);
NAME_CONCEPT(constructible_from, int, int);
NAME_CONCEPT(default_initializable, int);
NAME_CONCEPT(move_constructible, int);
NAME_CONCEPT(copy_constructible, int);

struct base
{
};

struct derived : base
{
};

NAME_CONCEPT(derived_from, derived, base);

// Comparison concepts.
NAME_CONCEPT(equality_comparable, int);
NAME_CONCEPT(equality_comparable_with, int, long);
NAME_CONCEPT(totally_ordered, int);
NAME_CONCEPT(totally_ordered_with, int, long);

// Object concepts.
NAME_CONCEPT(movable, int);
NAME_CONCEPT(copyable, int);
NAME_CONCEPT(semiregular, int);
NAME_CONCEPT(regular, int);

// Callable concepts.
NAME_CONCEPT(invocable, int_function, int);
NAME_CONCEPT(regular_invocable, int_function, int);
NAME_CONCEPT(predicate, int_relation, int, int);
NAME_CONCEPT(relation, int_relation, int, int);
NAME_CONCEPT(equivalence_relation, int_relation, int, int);
NAME_CONCEPT(strict_weak_order, int_relation, int, int);

// ranges::swap is a constant object of a semiregular class type, not a function (so no argument-dependent lookup finds
// it, and it can be passed as an argument).
static_assert(std::is_const_v<decltype(vstd::ranges::swap)>);
static_assert(std::is_class_v<std::remove_const_t<decltype(vstd::ranges::swap)>>);
static_assert(vstd::semiregular<std::remove_const_t<decltype(vstd::ranges::swap)>>);
static_assert(std::is_same_v<decltype(vstd::ranges::swap(vstd::detail::declval<int&>(), vstd::detail::declval<int&>())),
                             void>);

} // namespace

TEST(concepts_names, swap_is_an_object)
{
    const auto exchange {vstd::ranges::swap};
    int a {1};
    int b {2};
    exchange(a, b);
    CHECK_EQ_INT(a, 2);
    CHECK_EQ_INT(b, 1);
}
