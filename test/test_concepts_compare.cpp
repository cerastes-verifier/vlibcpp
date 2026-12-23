// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The comparison concepts: against std's over the matrix of types, and against hand-written answers.  Where the two
// standard libraries disagree, which is P2404 (the common reference of a move-only type; libstdc++ 16 applies it in
// every standard, libc++ 21 in none), the answers are vlibcpp's choice: it applies in every standard.

#include <vlibcpp/concepts.hpp>
#include "check.hpp"
#include "type_traits_types.hpp"

#include <compare>
#include <concepts>
#include <cstddef>
#include <memory>
#include <string>
#include <string_view>

namespace concepts_compare {

struct only_equal
{
    bool operator==(const only_equal&) const;
};

struct ordered
{
    int x;

    auto operator<=>(const ordered&) const = default;
};

// <=> alone gives <, >, <= and >=, but not ==.
struct only_spaceship
{
    std::strong_ordering operator<=>(const only_spaceship&) const;
};

struct no_less_equal
{
    bool operator==(const no_less_equal&) const;
    bool operator<(const no_less_equal&) const;
    bool operator>(const no_less_equal&) const;
    bool operator<=(const no_less_equal&) const = delete;
    bool operator>=(const no_less_equal&) const;
};

struct deleted_not_equal
{
    bool operator==(const deleted_not_equal&) const;
    bool operator!=(const deleted_not_equal&) const = delete;
};

// The operands of the concepts are const.
struct non_const_equal
{
    bool operator==(non_const_equal&);
};

struct equal_returns_void
{
    void operator==(const equal_returns_void&) const;
    void operator!=(const equal_returns_void&) const;
};

// Results of a comparison that are, and that are not, boolean-testable.
struct implicit_bool
{
    operator bool() const;
};

struct explicit_bool
{
    explicit operator bool() const;
};

struct bool_without_not
{
    operator bool() const;
    void operator!() const;
};

template <typename B>
struct equal_returns
{
    B operator==(const equal_returns&) const;
    B operator!=(const equal_returns&) const;
};

template <typename B>
struct order_returns
{
    bool operator==(const order_returns&) const;
    B operator<(const order_returns&) const;
    B operator>(const order_returns&) const;
    B operator<=(const order_returns&) const;
    B operator>=(const order_returns&) const;
};

// Compares with int in both directions, but shares no common reference with it.
struct unrelated
{
    bool operator==(const unrelated&) const;
    bool operator==(int) const;
};

// Compares with int, which converts to it.
struct from_int
{
    from_int(int);

    bool operator==(const from_int&) const;
    std::strong_ordering operator<=>(const from_int&) const;
};

// Shares a common reference with int, and is not compared with it: the conversion is explicit in one direction, and
// == is a member that takes no int.
struct to_int_equal
{
    operator int() const;

    bool operator==(const to_int_equal&) const;
    bool operator==(int) const = delete;
};

// Only == with int, not the order.
struct from_int_equal
{
    from_int_equal(int);

    bool operator==(const from_int_equal&) const;
};

// Move-only, with comparisons with int, which converts to it.  The common reference is move_only_key itself, to which a
// const move_only_key& does not convert.
struct move_only_key
{
    move_only_key(int);
    move_only_key(move_only_key&&);
    move_only_key& operator=(move_only_key&&);

    bool operator==(const move_only_key&) const;
    std::strong_ordering operator<=>(const move_only_key&) const;
    bool operator==(int) const;
    std::strong_ordering operator<=>(int) const;
};

// The common reference with int is a third type, which only an rvalue of rvalue_key converts to.
struct rvalue_key
{
    rvalue_key(rvalue_key&&);

    bool operator==(const rvalue_key&) const;
    bool operator==(int) const;
};

struct rvalue_common
{
    rvalue_common(rvalue_key&&);
    rvalue_common(int);

    bool operator==(const rvalue_common&) const;
};

// The same, except that no value of lvalue_key converts to the common reference: only a non-const lvalue does.
struct lvalue_key
{
    lvalue_key(const lvalue_key&);

    bool operator==(const lvalue_key&) const;
    bool operator==(int) const;
};

struct lvalue_common
{
    lvalue_common(lvalue_key&);
    lvalue_common(int);

    bool operator==(const lvalue_common&) const;
};

// The common reference with int cannot be compared.
struct key_of_opaque
{
    bool operator==(const key_of_opaque&) const;
    bool operator==(int) const;
};

struct opaque_common
{
    opaque_common(const key_of_opaque&);
    opaque_common(int);
};

// The common reference with int has no order.
struct key_of_unordered
{
    bool operator==(const key_of_unordered&) const;
    std::strong_ordering operator<=>(const key_of_unordered&) const;
    bool operator==(int) const;
    std::strong_ordering operator<=>(int) const;
};

struct unordered_common
{
    unordered_common(const key_of_unordered&);
    unordered_common(int);

    bool operator==(const unordered_common&) const;
};

// The common reference with int is not that of int with it, though either would do.
struct asymmetric_key
{
    bool operator==(const asymmetric_key&) const;
    bool operator==(int) const;
};

struct asymmetric_common_a
{
    asymmetric_common_a(const asymmetric_key&);
    asymmetric_common_a(int);

    bool operator==(const asymmetric_common_a&) const;
};

struct asymmetric_common_b
{
    asymmetric_common_b(const asymmetric_key&);
    asymmetric_common_b(int);

    bool operator==(const asymmetric_common_b&) const;
};

// Compares with itself and with int, which converts to it, in every way except the one numbered Missing, whose operator
// returns void.
template <int Missing>
struct all_but
{
    all_but(int);

    bool operator==(const all_but&) const;
    std::strong_ordering operator<=>(const all_but&) const;

#define COMPARES_UNLESS_MISSING(NUMBER, OP, LEFT, RIGHT)                                      \
    friend vstd::conditional_t<Missing == (NUMBER), void, bool> operator OP(LEFT, RIGHT)      \
    {                                                                                         \
        return vstd::conditional_t<Missing == (NUMBER), void, bool>(1);                       \
    }                                                                                         \
    static_assert(true)

    COMPARES_UNLESS_MISSING(0, <, const all_but&, const int&);
    COMPARES_UNLESS_MISSING(1, >, const all_but&, const int&);
    COMPARES_UNLESS_MISSING(2, <=, const all_but&, const int&);
    COMPARES_UNLESS_MISSING(3, >=, const all_but&, const int&);
    COMPARES_UNLESS_MISSING(4, <, const int&, const all_but&);
    COMPARES_UNLESS_MISSING(5, >, const int&, const all_but&);
    COMPARES_UNLESS_MISSING(6, <=, const int&, const all_but&);
    COMPARES_UNLESS_MISSING(7, >=, const int&, const all_but&);
    COMPARES_UNLESS_MISSING(8, ==, const all_but&, const int&);
    COMPARES_UNLESS_MISSING(9, !=, const all_but&, const int&);
    COMPARES_UNLESS_MISSING(10, ==, const int&, const all_but&);
    COMPARES_UNLESS_MISSING(11, !=, const int&, const all_but&);
};

} // namespace concepts_compare

#define COMMON_TYPE_WITH_INT(KEY, COMMON)                                                \
    template <>                                                                          \
    struct vstd::common_type<concepts_compare::KEY, int>                                 \
    {                                                                                    \
        using type = concepts_compare::COMMON;                                           \
    };                                                                                   \
    template <>                                                                          \
    struct vstd::common_type<int, concepts_compare::KEY>                                 \
    {                                                                                    \
        using type = concepts_compare::COMMON;                                           \
    }

COMMON_TYPE_WITH_INT(rvalue_key, rvalue_common);
COMMON_TYPE_WITH_INT(lvalue_key, lvalue_common);
COMMON_TYPE_WITH_INT(key_of_opaque, opaque_common);
COMMON_TYPE_WITH_INT(key_of_unordered, unordered_common);

template <>
struct vstd::common_type<concepts_compare::asymmetric_key, int>
{
    using type = concepts_compare::asymmetric_common_a;
};

template <>
struct vstd::common_type<int, concepts_compare::asymmetric_key>
{
    using type = concepts_compare::asymmetric_common_b;
};

namespace {

using namespace vlibcpp_test::tt;
using namespace concepts_compare;

// Against std's.  The pairs leave out the one that P2404 decides, std::unique_ptr<int> with std::nullptr_t.
#if defined(__EDG__)
// Fewer pairs under cerastes's front end, which evaluates the products slowly.
using concept_pairs = list<void, std::nullptr_t, int, const int, double, int&, int&&, int*, scoped_enum, int[3], agg,
                           concrete, pub_d, to_int, implicit_int, move_only>;
#else
using concept_pairs = pair_types;
#endif

VLIBCPP_CHECK_FOR_ALL(all_types, vstd::equality_comparable<T> == std::equality_comparable<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::totally_ordered<T> == std::totally_ordered<T>);

template <typename T, typename U>
inline constexpr bool p2404_pair = (vstd::same_as<T, std::unique_ptr<int>> && vstd::same_as<U, std::nullptr_t>) ||
                                   (vstd::same_as<U, std::unique_ptr<int>> && vstd::same_as<T, std::nullptr_t>);

// In a requires-expression of a template, cerastes's front end refuses the static_cast of an array to a reference to a
// pointer (const int (&)[3] to const int* const&), so there an array is never comparable with a pointer or nullptr.
#if defined(__EDG__)
template <typename T, typename U>
inline constexpr bool skipped_pair = p2404_pair<T, U> || vstd::is_array_v<T> || vstd::is_array_v<U>;
#else
template <typename T, typename U>
inline constexpr bool skipped_pair = p2404_pair<T, U>;
#endif

VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs,
                            skipped_pair<T, U> ||
                                vstd::equality_comparable_with<T, U> == std::equality_comparable_with<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs,
                            skipped_pair<T, U> ||
                                vstd::totally_ordered_with<T, U> == std::totally_ordered_with<T, U>);

// equality_comparable
static_assert(vstd::equality_comparable<int>);
static_assert(vstd::equality_comparable<const int&>);
static_assert(vstd::equality_comparable<double>);
static_assert(vstd::equality_comparable<int*>);
static_assert(vstd::equality_comparable<std::nullptr_t>);
static_assert(vstd::equality_comparable<scoped_enum>);
static_assert(vstd::equality_comparable<int mem::*>);
static_assert(vstd::equality_comparable<fn_void>);
static_assert(vstd::equality_comparable<std::string>);
static_assert(vstd::equality_comparable<only_equal>);
static_assert(!vstd::equality_comparable<void>);
static_assert(!vstd::equality_comparable<agg>);
static_assert(!vstd::equality_comparable<u_plain>);
static_assert(!vstd::equality_comparable<only_spaceship>);
static_assert(!vstd::equality_comparable<deleted_not_equal>);
static_assert(!vstd::equality_comparable<non_const_equal>);
static_assert(!vstd::equality_comparable<equal_returns_void>);

// C++26 has no comparison of two arrays.  Clang 21 still accepts it there.
#if __cplusplus <= 202302L
static_assert(vstd::equality_comparable<int[3]>);
static_assert(vstd::totally_ordered<int[3]>);
#  if !defined(__EDG__) // skipped for the reason at skipped_pair
static_assert(vstd::equality_comparable_with<const char*, const char (&)[4]>);
static_assert(vstd::totally_ordered_with<const int*, int[3]>);
#  endif
#elif defined(__GNUC__) && !defined(__clang__) && !defined(__EDG__)
static_assert(!vstd::equality_comparable<int[3]>);
static_assert(!vstd::totally_ordered<int[3]>);
#endif

// The result is boolean-testable: it converts to bool implicitly, and so does its negation.
static_assert(vstd::equality_comparable<equal_returns<bool>>);
static_assert(vstd::equality_comparable<equal_returns<int>>);
static_assert(vstd::equality_comparable<equal_returns<implicit_bool>>);
static_assert(!vstd::equality_comparable<equal_returns<explicit_bool>>);
static_assert(!vstd::equality_comparable<equal_returns<bool_without_not>>);
static_assert(vstd::totally_ordered<order_returns<bool>>);
static_assert(vstd::totally_ordered<order_returns<implicit_bool>>);
static_assert(!vstd::totally_ordered<order_returns<explicit_bool>>);
static_assert(!vstd::totally_ordered<order_returns<bool_without_not>>);
static_assert(!vstd::totally_ordered<order_returns<void>>);

// totally_ordered
static_assert(vstd::totally_ordered<int>);
static_assert(vstd::totally_ordered<const double&>); // syntactically: a NaN is not ordered
static_assert(vstd::totally_ordered<int*>);
static_assert(vstd::totally_ordered<scoped_enum>);
static_assert(vstd::totally_ordered<std::string>);
static_assert(vstd::totally_ordered<ordered>);
static_assert(!vstd::totally_ordered<void>);
static_assert(!vstd::totally_ordered<agg>);
static_assert(!vstd::totally_ordered<only_equal>);
static_assert(!vstd::totally_ordered<only_spaceship>);
static_assert(!vstd::totally_ordered<no_less_equal>);
static_assert(vstd::equality_comparable<no_less_equal>);
static_assert(!vstd::totally_ordered<int mem::*>);
#if !defined(__EDG__) // cerastes's front end accepts < on two std::nullptr_t
static_assert(!vstd::totally_ordered<std::nullptr_t>);
#endif

// equality_comparable_with
static_assert(vstd::equality_comparable_with<int, int>);
static_assert(vstd::equality_comparable_with<int, long>);
static_assert(vstd::equality_comparable_with<const int&, double>);
static_assert(vstd::equality_comparable_with<int*, std::nullptr_t>);
static_assert(vstd::equality_comparable_with<int*, const void*>);
static_assert(vstd::equality_comparable_with<pub_d*, base_a*>);
static_assert(vstd::equality_comparable_with<std::string, const char*>);
static_assert(vstd::equality_comparable_with<std::string, std::string_view>);
static_assert(vstd::equality_comparable_with<from_int, int>);
static_assert(vstd::equality_comparable_with<int, from_int>);
static_assert(!vstd::equality_comparable_with<int, void>);
static_assert(!vstd::equality_comparable_with<int, int*>);
static_assert(!vstd::equality_comparable_with<int, scoped_enum>);
static_assert(!vstd::equality_comparable_with<int, agg>);
static_assert(!vstd::equality_comparable_with<implicit_int, int>); // implicit_int has no ==
static_assert(!vstd::equality_comparable_with<unrelated, int>);
static_assert(vstd::detail::weakly_equality_comparable_with<unrelated, int>);
static_assert(vstd::common_reference_with<const to_int_equal&, const int&>);
static_assert(!vstd::equality_comparable_with<to_int_equal, int>);
static_assert(!vstd::equality_comparable_with<key_of_opaque, int>);
static_assert(vstd::common_reference_with<const key_of_opaque&, const int&>);

static_assert(vstd::detail::weakly_equality_comparable_with<asymmetric_key, int>);
static_assert(!vstd::equality_comparable_with<asymmetric_key, int>);
static_assert(!vstd::equality_comparable_with<int, asymmetric_key>);

// Each of the four comparisons == and !=, and of the eight <, >, <= and >=, of two types is required.
template <int Missing, bool Equality, bool Order>
inline constexpr bool all_but_answers = vstd::equality_comparable_with<all_but<Missing>, int> == Equality &&
                                        vstd::equality_comparable_with<int, all_but<Missing>> == Equality &&
                                        vstd::totally_ordered_with<all_but<Missing>, int> == Order &&
                                        vstd::totally_ordered_with<int, all_but<Missing>> == Order;

static_assert(all_but_answers<-1, true, true>);
static_assert(all_but_answers<0, true, false>);
static_assert(all_but_answers<1, true, false>);
static_assert(all_but_answers<2, true, false>);
static_assert(all_but_answers<3, true, false>);
static_assert(all_but_answers<4, true, false>);
static_assert(all_but_answers<5, true, false>);
static_assert(all_but_answers<6, true, false>);
static_assert(all_but_answers<7, true, false>);
static_assert(all_but_answers<8, false, false>);
static_assert(all_but_answers<9, false, false>);
static_assert(all_but_answers<10, false, false>);
static_assert(all_but_answers<11, false, false>);

// totally_ordered_with
static_assert(vstd::totally_ordered_with<int, int>);
static_assert(vstd::totally_ordered_with<int, double>);
static_assert(vstd::totally_ordered_with<int*, const void*>);
static_assert(vstd::totally_ordered_with<std::string, const char*>);
static_assert(vstd::totally_ordered_with<from_int, int>);
static_assert(vstd::totally_ordered_with<int, const from_int&>);
static_assert(vstd::equality_comparable_with<from_int_equal, int>);
static_assert(!vstd::totally_ordered_with<from_int_equal, int>);
static_assert(!vstd::totally_ordered_with<int, void>);
static_assert(!vstd::totally_ordered_with<int, int*>);
static_assert(!vstd::totally_ordered_with<unrelated, int>);
static_assert(vstd::equality_comparable_with<key_of_unordered, int>);
static_assert(vstd::detail::partially_ordered_with<key_of_unordered, int>);
static_assert(!vstd::totally_ordered_with<key_of_unordered, int>); // the common reference has no order
#if !defined(__EDG__) // cerastes's front end accepts < on two std::nullptr_t
static_assert(!vstd::totally_ordered_with<int*, std::nullptr_t>);
#endif

// P2404: it is enough that an rvalue of each type converts to the common reference.
static_assert(vstd::equality_comparable_with<std::unique_ptr<int>, std::nullptr_t>);
static_assert(vstd::equality_comparable_with<std::nullptr_t, std::unique_ptr<int>>);
static_assert(vstd::equality_comparable_with<const std::unique_ptr<int>&, std::nullptr_t>);
static_assert(!vstd::common_reference_with<const std::unique_ptr<int>&, const std::nullptr_t&>);
static_assert(vstd::equality_comparable_with<move_only_key, int>);
static_assert(vstd::equality_comparable_with<int, move_only_key>);
static_assert(vstd::totally_ordered_with<move_only_key, int>);
static_assert(vstd::totally_ordered_with<int, move_only_key>);
static_assert(!vstd::common_reference_with<const move_only_key&, const int&>);
static_assert(vstd::equality_comparable_with<rvalue_key, int>);
static_assert(vstd::equality_comparable_with<int, rvalue_key>);
static_assert(!vstd::convertible_to<const rvalue_key&, rvalue_common>);
static_assert(!vstd::equality_comparable_with<lvalue_key, int>);
static_assert(!vstd::equality_comparable_with<int, lvalue_key>);
static_assert(vstd::detail::weakly_equality_comparable_with<lvalue_key, int>);
static_assert(vstd::is_same_v<vstd::common_reference_t<const lvalue_key&, const int&>, lvalue_common>);
static_assert(!vstd::equality_comparable_with<std::unique_ptr<int>, int*>); // no == between them

// Comparisons constrained with the concepts.
template <typename T, vstd::equality_comparable_with<T> U>
constexpr bool same_value(const T& t, const U& u)
{
    return t == u;
}

template <vstd::totally_ordered T>
constexpr const T& larger(const T& a, const T& b)
{
    return a < b ? b : a;
}

static_assert(same_value(1, 1L));
static_assert(larger(1, 2) == 2);

} // namespace

TEST(concepts_compare, constrained_functions)
{
    CHECK(same_value(std::unique_ptr<int> {}, nullptr));
    CHECK(!same_value(std::make_unique<int>(1), nullptr));
    CHECK(same_value(std::string {"a"}, static_cast<const char*>("a")));
    CHECK_EQ_INT(larger(ordered {1}, ordered {3}).x, 3);
}
