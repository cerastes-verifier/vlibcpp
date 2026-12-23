// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Which concept subsumes which: a pair of overloads, one constrained with each concept, is called with types that
// satisfy both.  If one concept subsumes the other its overload is selected; if neither does, or each does, the call is
// ambiguous.  Both follow from the formulas of [concepts], so this checks how the concepts are written, not only what
// they answer.

#include <vlibcpp/concepts.hpp>
#include "check.hpp"

#include <type_traits>

namespace {

// O::f<Ts...>() is a call that overload resolution can resolve.
template <typename O, typename... Ts>
concept resolves = requires
{
    O::template f<Ts...>();
};

// The two overloads of f<T, U, V>, constrained with WEAK (1) and STRONG (2), each a parenthesized constraint on T, U
// and V.
#define OVERLOADS(NAME, WEAK, STRONG)                                                        \
    struct NAME                                                                              \
    {                                                                                        \
        template <typename T, typename U = T, typename V = U>                                \
            requires WEAK                                                                    \
        static constexpr int f()                                                             \
        {                                                                                    \
            return 1;                                                                        \
        }                                                                                    \
        template <typename T, typename U = T, typename V = U>                                \
            requires STRONG                                                                  \
        static constexpr int f()                                                             \
        {                                                                                    \
            return 2;                                                                        \
        }                                                                                    \
    }

// STRONG subsumes WEAK, and not the other way round; the trailing arguments are types that satisfy both.
#define CHECK_SUBSUMES(NAME, STRONG, WEAK, ...)                       \
    OVERLOADS(NAME, WEAK, STRONG);                                    \
    static_assert(resolves<NAME, __VA_ARGS__> && NAME::f<__VA_ARGS__>() == 2)

// Neither subsumes the other, or each does (ONE and TWO are then equivalent); types as above, which satisfy each alone.
#define CHECK_AMBIGUOUS(NAME, ONE, TWO, ...)                          \
    OVERLOADS(NAME, ONE, TWO);                                        \
    OVERLOADS(NAME##_one, ONE, (vstd::same_as<T, NAME>));             \
    OVERLOADS(NAME##_two, (vstd::same_as<T, NAME>), TWO);             \
    static_assert(NAME##_one::f<__VA_ARGS__>() == 1);                 \
    static_assert(NAME##_two::f<__VA_ARGS__>() == 2);                 \
    static_assert(!resolves<NAME, __VA_ARGS__>)

struct base
{
};

struct derived : base
{
};

using int_relation = bool (*)(int, int);

// same_as<T, U> and same_as<U, T> are equivalent: neither overload is better on its own, and either is better with
// one more conjunct.
CHECK_AMBIGUOUS(same_either_way, (vstd::same_as<T, U>), (vstd::same_as<U, T>), int, int);
CHECK_SUBSUMES(same_and_more, (vstd::same_as<T, U> && vstd::integral<T>), (vstd::same_as<U, T>), int, int);
CHECK_SUBSUMES(same_swapped_and_more, (vstd::same_as<U, T> && vstd::integral<T>), (vstd::same_as<T, U>), int, int);

// The arithmetic concepts.
CHECK_SUBSUMES(signed_integral_integral, (vstd::signed_integral<T>), (vstd::integral<T>), int);
CHECK_SUBSUMES(unsigned_integral_integral, (vstd::unsigned_integral<T>), (vstd::integral<T>), unsigned);
CHECK_AMBIGUOUS(integral_is_not_a_trait, (vstd::integral<T>), (vstd::is_integral_v<T>), int);
CHECK_AMBIGUOUS(integral_regular, (vstd::integral<T>), (vstd::regular<T>), int);
CHECK_AMBIGUOUS(floating_point_signed, (vstd::floating_point<T>), (vstd::is_signed_v<T>), double);

// Construction and destruction.
CHECK_SUBSUMES(constructible_destructible, (vstd::constructible_from<T, U>), (vstd::destructible<T>), int, int);
CHECK_SUBSUMES(default_constructible, (vstd::default_initializable<T>), (vstd::constructible_from<T>), int);
CHECK_SUBSUMES(move_constructible_constructible, (vstd::move_constructible<T>), (vstd::constructible_from<T, T>), int);
CHECK_SUBSUMES(move_constructible_convertible, (vstd::move_constructible<T>), (vstd::convertible_to<T, T>), int);
CHECK_SUBSUMES(copy_move_constructible, (vstd::copy_constructible<T>), (vstd::move_constructible<T>), int);
CHECK_SUBSUMES(copy_constructible_const, (vstd::copy_constructible<T>), (vstd::constructible_from<T, const T&>), int);
CHECK_AMBIGUOUS(default_move, (vstd::default_initializable<T>), (vstd::move_constructible<T>), int);

// Relations between two types.
CHECK_SUBSUMES(common_reference_convertible, (vstd::common_reference_with<T, U>),
               (vstd::convertible_to<T, vstd::common_reference_t<T, U>>), int, long);
CHECK_SUBSUMES(common_common_reference, (vstd::common_with<T, U>),
               (vstd::common_reference_with<vstd::add_lvalue_reference_t<const T>,
                                            vstd::add_lvalue_reference_t<const U>>),
               int, long);
CHECK_AMBIGUOUS(common_values, (vstd::common_with<T, U>), (vstd::common_reference_with<T, U>), int, long);
CHECK_SUBSUMES(assignable_common_reference, (vstd::assignable_from<T, U>),
               (vstd::common_reference_with<const vstd::remove_reference_t<T>&, const vstd::remove_reference_t<U>&>),
               int&, long);
CHECK_SUBSUMES(swappable_common_reference, (vstd::swappable_with<T, U>), (vstd::common_reference_with<T, U>), int&,
               int&);
CHECK_AMBIGUOUS(swappable_with_itself, (vstd::swappable_with<T&, T&>), (vstd::swappable<T>), int);

// The comparison concepts.
CHECK_SUBSUMES(ordered_equality, (vstd::totally_ordered<T>), (vstd::equality_comparable<T>), int);
CHECK_SUBSUMES(equality_with_left, (vstd::equality_comparable_with<T, U>), (vstd::equality_comparable<T>), int, long);
CHECK_SUBSUMES(equality_with_right, (vstd::equality_comparable_with<T, U>), (vstd::equality_comparable<U>), int, long);
CHECK_SUBSUMES(ordered_with_equality_with, (vstd::totally_ordered_with<T, U>), (vstd::equality_comparable_with<T, U>),
               int, long);
CHECK_SUBSUMES(ordered_with_ordered, (vstd::totally_ordered_with<T, U>), (vstd::totally_ordered<U>), int, long);
CHECK_AMBIGUOUS(equality_with_swapped, (vstd::equality_comparable_with<T, U>), (vstd::equality_comparable_with<U, T>),
                int, long);

// The object concepts, each of which subsumes the one before it.
CHECK_SUBSUMES(movable_move_constructible, (vstd::movable<T>), (vstd::move_constructible<T>), int);
CHECK_SUBSUMES(movable_assignable, (vstd::movable<T>), (vstd::assignable_from<T&, T>), int);
CHECK_SUBSUMES(movable_swappable, (vstd::movable<T>), (vstd::swappable<T>), int);
CHECK_SUBSUMES(copyable_movable, (vstd::copyable<T>), (vstd::movable<T>), int);
CHECK_SUBSUMES(copyable_copy_constructible, (vstd::copyable<T>), (vstd::copy_constructible<T>), int);
CHECK_SUBSUMES(copyable_assignable, (vstd::copyable<T>), (vstd::assignable_from<T&, const T&>), int);
CHECK_SUBSUMES(semiregular_copyable, (vstd::semiregular<T>), (vstd::copyable<T>), int);
CHECK_SUBSUMES(semiregular_default, (vstd::semiregular<T>), (vstd::default_initializable<T>), int);
CHECK_SUBSUMES(regular_semiregular, (vstd::regular<T>), (vstd::semiregular<T>), int);
CHECK_SUBSUMES(regular_equality, (vstd::regular<T>), (vstd::equality_comparable<T>), int);
CHECK_SUBSUMES(regular_movable, (vstd::regular<T>), (vstd::movable<T>), int);
CHECK_AMBIGUOUS(semiregular_equality, (vstd::semiregular<T>), (vstd::equality_comparable<T>), int);
CHECK_AMBIGUOUS(regular_ordered, (vstd::regular<T>), (vstd::totally_ordered<T>), int);

// The callable concepts.  regular_invocable, equivalence_relation and strict_weak_order add no syntactic requirement:
// they are equivalent to invocable and relation.
CHECK_SUBSUMES(predicate_invocable, (vstd::predicate<T, U>), (vstd::invocable<T, U>), bool (*)(int), int);
CHECK_SUBSUMES(predicate_regular_invocable, (vstd::predicate<T, U>), (vstd::regular_invocable<T, U>), bool (*)(int),
               int);
CHECK_SUBSUMES(relation_predicate, (vstd::relation<T, U, V>), (vstd::predicate<T, U, V>), int_relation, int, long);
CHECK_SUBSUMES(relation_predicate_swapped, (vstd::relation<T, U, V>), (vstd::predicate<T, V, U>), int_relation, int,
               long);
CHECK_SUBSUMES(order_predicate, (vstd::strict_weak_order<T, U, V>), (vstd::predicate<T, U, U>), int_relation, int,
               long);
CHECK_AMBIGUOUS(regular_invocable_invocable, (vstd::regular_invocable<T, U>), (vstd::invocable<T, U>), bool (*)(int),
                int);
CHECK_AMBIGUOUS(equivalence_relation_relation, (vstd::equivalence_relation<T, U, V>), (vstd::relation<T, U, V>),
                int_relation, int, long);
CHECK_AMBIGUOUS(order_equivalence, (vstd::strict_weak_order<T, U, V>), (vstd::equivalence_relation<T, U, V>),
                int_relation, int, long);

// An overload set of five, as a program writes it.
template <typename T>
constexpr int best(const T&)
{
    return 0;
}

template <vstd::movable T>
constexpr int best(const T&)
{
    return 1;
}

template <vstd::copyable T>
constexpr int best(const T&)
{
    return 2;
}

template <vstd::semiregular T>
constexpr int best(const T&)
{
    return 3;
}

template <vstd::regular T>
constexpr int best(const T&)
{
    return 4;
}

struct move_only
{
    move_only() = default;
    move_only(move_only&&) = default;
    move_only& operator=(move_only&&) = default;
};

struct no_default
{
    explicit no_default(int)
    {
    }
};

} // namespace

TEST(concepts_subsumption, most_constrained_overload)
{
    const int array[2] {};
    CHECK_EQ_INT(best(array), 0);
    CHECK_EQ_INT(best(move_only {}), 1);
    CHECK_EQ_INT(best(no_default {1}), 2);
    CHECK_EQ_INT(best(derived {}), 3);
    CHECK_EQ_INT(best(1), 4);
}
