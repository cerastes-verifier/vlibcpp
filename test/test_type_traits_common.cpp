// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// vstd::common_type, vstd::common_reference and vstd::basic_common_reference: against std's over pairs and triples of
// the matrix of types (std's answers are the oracle only where std has no specialization of its own), against
// hand-written answers, for SFINAE-friendliness, and for the user specializations that vstd honours.  vstd does not see
// std's specializations of std::common_type, which the last section shows.

#include <vlibcpp/type_traits.hpp>
#include "check.hpp"
#include "type_traits_types.hpp"

#include <chrono>
#include <cstddef>
#include <ratio>
#include <type_traits>
#include <version>

namespace vlibcpp_test_user {

// Two classes with no relation: vstd's common_type of them is specialized by the user.
struct money
{
    int cents;
};

struct euro
{
    int cents;
};

// A class that converts to a common type through the conditional operator only one way.
struct to_money
{
    operator money() const
    {
        return money {1};
    }
};

// Two boxes with a user's basic_common_reference.
struct box_m
{
};

struct box_f
{
};

struct box_common
{
    box_common(const box_m&)
    {
    }

    box_common(const box_f&)
    {
    }
};

// Converts to int& by a conversion function, so int& is a reference both convert to, but int* and ref_like* do not
// convert to a common pointer.
struct ref_like
{
    int* p;

    operator int&() const
    {
        return *p;
    }
};

// The same, without a specialization of basic_common_reference.
struct ref_like_plain
{
    int* p;

    operator int&() const
    {
        return *p;
    }
};

} // namespace vlibcpp_test_user

namespace vstd {

template <>
struct common_type<vlibcpp_test_user::money, vlibcpp_test_user::euro>
{
    using type = double;
};

template <>
struct common_type<vlibcpp_test_user::euro, vlibcpp_test_user::money>
{
    using type = long;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<vlibcpp_test_user::box_m, vlibcpp_test_user::box_f, TQual, UQual>
{
    using type = vlibcpp_test_user::box_common;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<vlibcpp_test_user::box_f, vlibcpp_test_user::box_m, TQual, UQual>
{
    using type = vlibcpp_test_user::box_common;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<vlibcpp_test_user::ref_like, int, TQual, UQual>
{
    using type = long;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<int, vlibcpp_test_user::ref_like, TQual, UQual>
{
    using type = long;
};

} // namespace vstd

namespace {

using namespace vlibcpp_test::tt;
using namespace vlibcpp_test_user;

template <template <typename...> typename C, typename... Ts>
concept has_type_member = requires { typename C<Ts...>::type; };

// vstd::common_type<Ts...> and std::common_type<Ts...> both have no member type, or both have the same one.
template <typename... Ts>
constexpr bool common_type_agrees()
{
    constexpr bool v {has_type_member<vstd::common_type, Ts...>};
    constexpr bool s {has_type_member<std::common_type, Ts...>};

    if constexpr (v && s)
    {
        return std::is_same_v<typename vstd::common_type<Ts...>::type, typename std::common_type<Ts...>::type>;
    }
    else
    {
        return v == s;
    }
}

template <typename... Ts>
constexpr bool common_reference_agrees()
{
    constexpr bool v {has_type_member<vstd::common_reference, Ts...>};
    constexpr bool s {has_type_member<std::common_reference, Ts...>};

    if constexpr (v && s)
    {
        return std::is_same_v<typename vstd::common_reference<Ts...>::type, typename std::common_reference<Ts...>::type>;
    }
    else
    {
        return v == s;
    }
}

// The three-argument matrix: a short list.
using triple_types = list<void, int, const int, int&, const int&, int&&, long, char, double, int*, void*, unscoped_enum,
                          base_a, pub_d, const pub_d&, int[3], void (*)(), std::nullptr_t, move_only>;

VLIBCPP_CHECK_FOR_ALL(pair_types, common_type_agrees<T>() && common_reference_agrees<T>());
// A function type with cv or ref qualifiers has no common type (no function returns it); libc++ 21 answers the
// pointer to it, which is no type at all.
template <typename T>
constexpr bool qualified_function {vstd::is_function_v<T> && std::is_same_v<std::add_pointer_t<T>, T>};

VLIBCPP_CHECK_FOR_ALL(all_types, qualified_function<T> ? !has_type_member<vstd::common_type, T>
                                                       : common_type_agrees<T>() && common_reference_agrees<T>());
VLIBCPP_CHECK_FOR_ALL_PAIRS(pair_types, pair_types, common_type_agrees<T, U>());
VLIBCPP_CHECK_FOR_ALL_PAIRS(pair_types, pair_types, common_reference_agrees<T, U>());
#if !defined(__EDG__) // too slow for cerastes's front end
VLIBCPP_CHECK_FOR_ALL_TRIPLES(triple_types, triple_types, triple_types, common_type_agrees<T, U, V>());
#endif
#if !defined(__EDG__) // too slow for cerastes's front end
VLIBCPP_CHECK_FOR_ALL_TRIPLES(triple_types, triple_types, triple_types, common_reference_agrees<T, U, V>());
#endif
static_assert(common_type_agrees<>());
static_assert(common_reference_agrees<>());
static_assert(common_type_agrees<int, long, double, char>());
static_assert(common_reference_agrees<int&, const int&, volatile int&, int&&>());

// common_type: hand-written answers.
static_assert(!has_type_member<vstd::common_type>);
static_assert(!has_type_member<vstd::common_reference>);
static_assert(std::is_same_v<vstd::common_type_t<int>, int>);
static_assert(std::is_same_v<vstd::common_type_t<const int&>, int>);
static_assert(std::is_same_v<vstd::common_type_t<int[3]>, int*>);
static_assert(std::is_same_v<vstd::common_type_t<void>, void>);
static_assert(std::is_same_v<vstd::common_type_t<const void>, void>);
static_assert(std::is_same_v<vstd::common_type_t<int, long>, long>);
static_assert(std::is_same_v<vstd::common_type_t<int, double>, double>);
static_assert(std::is_same_v<vstd::common_type_t<const int, volatile int>, int>);
static_assert(std::is_same_v<vstd::common_type_t<int&, long&>, long>);
static_assert(std::is_same_v<vstd::common_type_t<char, unsigned char>, int>);
static_assert(std::is_same_v<vstd::common_type_t<bool, bool>, bool>);
static_assert(std::is_same_v<vstd::common_type_t<int*, void*>, void*>);
static_assert(std::is_same_v<vstd::common_type_t<int*, std::nullptr_t>, int*>);
static_assert(std::is_same_v<vstd::common_type_t<pub_d, base_a>, base_a>);
static_assert(std::is_same_v<vstd::common_type_t<base_a, pub_d>, base_a>);
static_assert(std::is_same_v<vstd::common_type_t<pub_d&, const base_a&>, base_a>);
static_assert(std::is_same_v<vstd::common_type_t<int[3], int*>, int*>);
static_assert(std::is_same_v<vstd::common_type_t<void(), void (*)()>, void (*)()>);
static_assert(std::is_same_v<vstd::common_type_t<void, const void>, void>);
static_assert(std::is_same_v<vstd::common_type_t<void, void>, void>);
static_assert(std::is_same_v<vstd::common_type_t<move_only, move_only>, move_only>);
static_assert(std::is_same_v<vstd::common_type_t<int, long, double>, double>);
static_assert(std::is_same_v<vstd::common_type_t<char, short, int, long, long long>, long long>);
static_assert(std::is_same_v<vstd::common_type_t<float, int, char>, float>);
static_assert(std::is_same_v<vstd::common_type<int, long>::type, long>);
static_assert(std::is_same_v<vstd::common_type_t<unscoped_enum, int>, int>);
static_assert(!has_type_member<vstd::common_type, int, void>);
static_assert(!has_type_member<vstd::common_type, void, int>);
static_assert(!has_type_member<vstd::common_type, int, agg>);
static_assert(!has_type_member<vstd::common_type, agg, int>);
static_assert(!has_type_member<vstd::common_type, agg, empty>);
static_assert(!has_type_member<vstd::common_type, int, std::nullptr_t>);
static_assert(!has_type_member<vstd::common_type, scoped_enum, int>);
static_assert(!has_type_member<vstd::common_type, int, long, void>);
static_assert(!has_type_member<vstd::common_type, int, void, long>);
static_assert(!has_type_member<vstd::common_type, int*, long*>);
static_assert(!has_type_member<vstd::common_type, abstract, int>);
static_assert(has_type_member<vstd::common_type, int, int, int, int, int, int>);

// SFINAE-friendly use.
template <typename T, typename U, typename = void>
struct has_common : vstd::false_type
{
};

template <typename T, typename U>
struct has_common<T, U, vstd::void_t<vstd::common_type_t<T, U>>> : vstd::true_type
{
};

static_assert(has_common<int, long>::value);
static_assert(!has_common<int, agg>::value);

// common_type with the user's specializations (vstd's, not std's).
static_assert(std::is_same_v<vstd::common_type_t<money, euro>, double>);
static_assert(std::is_same_v<vstd::common_type_t<euro, money>, long>);
static_assert(std::is_same_v<vstd::common_type_t<const money, volatile euro&>, double>);
static_assert(std::is_same_v<vstd::common_type_t<money&, const euro&>, double>);
static_assert(std::is_same_v<vstd::common_type_t<money, euro, double>, double>);
static_assert(std::is_same_v<vstd::common_type_t<euro, money, long>, long>);
static_assert(!has_type_member<std::common_type, money, euro>);
static_assert(std::is_same_v<vstd::common_type_t<money, to_money>, money>);
static_assert(std::is_same_v<vstd::common_type_t<to_money, money>, money>);

// vstd does not see std's specializations.  std::common_type of two durations with periods 1/2 and 1/3 is the duration
// with period 1/6; neither converts to the other implicitly, so the conditional expression has no type.
using half_seconds = std::chrono::duration<int, std::ratio<1, 2>>;
using third_seconds = std::chrono::duration<int, std::ratio<1, 3>>;
static_assert(has_type_member<std::common_type, half_seconds, third_seconds>);
static_assert(!has_type_member<vstd::common_type, half_seconds, third_seconds>);
// Where the conditional expression has a type, both agree.
static_assert(std::is_same_v<vstd::common_type_t<std::chrono::seconds, std::chrono::milliseconds>,
                             std::common_type_t<std::chrono::seconds, std::chrono::milliseconds>>);

// common_reference: hand-written answers.
static_assert(std::is_same_v<vstd::common_reference_t<int>, int>);
static_assert(std::is_same_v<vstd::common_reference_t<int&>, int&>);
static_assert(std::is_same_v<vstd::common_reference_t<void>, void>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, int&>, int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, const int&>, const int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, int&&>, const int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&&, int&&>, int&&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&&, const int&>, const int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int, int>, int>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, long&>, long>);
static_assert(std::is_same_v<vstd::common_reference_t<int&&, long&&>, long>);
static_assert(std::is_same_v<vstd::common_reference_t<const volatile int&, int&>, const volatile int&>);
static_assert(std::is_same_v<vstd::common_reference_t<base_a&, pub_d&>, base_a&>);
static_assert(std::is_same_v<vstd::common_reference_t<pub_d&, const base_a&>, const base_a&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, const int&, volatile int&>, const volatile int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, int&, int&>, int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&&, int&&, int&&>, int&&>);
static_assert(std::is_same_v<vstd::common_reference_t<void, void>, void>);
static_assert(std::is_same_v<vstd::common_reference_t<const void, void>, void>);
static_assert(std::is_same_v<vstd::common_reference<int&, const int&>::type, const int&>);
static_assert(!has_type_member<vstd::common_reference, int, void>);
static_assert(!has_type_member<vstd::common_reference, int&, agg&>);
static_assert(!has_type_member<vstd::common_reference, int&, int, agg>);

// The user's basic_common_reference is used, whatever the references.
static_assert(std::is_same_v<vstd::common_reference_t<box_m&, box_f&>, box_common>);
static_assert(std::is_same_v<vstd::common_reference_t<box_f&, box_m&>, box_common>);
static_assert(std::is_same_v<vstd::common_reference_t<const box_m&, box_f&&>, box_common>);
static_assert(std::is_same_v<vstd::common_reference_t<box_m, box_f>, box_common>);
static_assert(std::is_same_v<vstd::common_reference_t<box_m&, box_f&, box_f&>, box_common>);

// P2655: a conversion function to a reference does not take precedence over basic_common_reference, and is still used
// where there is no specialization.
static_assert(std::is_same_v<vstd::common_reference_t<ref_like&, int&>, long>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, const ref_like&>, long>);
static_assert(std::is_same_v<vstd::common_reference_t<ref_like_plain&, int&>, int&>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, ref_like_plain&>, int&>);

// basic_common_reference is the customization point: the primary template has no member type.

// The qualifier templates of basic_common_reference and common_reference of a cv-qualified type with itself.
template <typename T>
using same_t = T;

template <typename T, typename U>
concept basic_has_type = requires { typename vstd::basic_common_reference<T, U, same_t, same_t>::type; };

static_assert(!basic_has_type<int, long>);
static_assert(!basic_has_type<agg, empty>);
static_assert(basic_has_type<box_m, box_f>);
static_assert(basic_has_type<box_f, box_m>);
static_assert(!basic_has_type<box_m, box_m>);

} // namespace

TEST(type_traits_common, run_time)
{
    CHECK((std::is_same_v<vstd::common_type<int, double>::type, double>));
    CHECK((std::is_same_v<vstd::common_reference<int&, const int&>::type, const int&>));

    // The common type is what the conditional operator gives.
    const int i {3};
    const double d {1.5};
    CHECK((std::is_same_v<decltype(true ? i : d), vstd::common_type_t<int, double>>));
}
