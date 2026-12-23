// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The language-related concepts, except the swappable ones (test_concepts_swap.cpp): against std's over the matrix of
// types, where both standard libraries agree with the draft, and against hand-written answers.  The answers that differ
// from std's on purpose are literals only: the types that share a common type or a common reference through a
// specialization of vstd's traits, or of std's.

#include <vlibcpp/concepts.hpp>
#include "check.hpp"
#include "type_traits_types.hpp"

#include <chrono>
#include <concepts>
#include <cstddef>
#include <memory>
#include <ratio>
#include <string>
#include <type_traits>
#include <version>

#if __cplusplus >= 202302L && __has_include(<stdfloat>)
#  include <stdfloat>
#endif

namespace concepts_language {

// Copy-initialization from source converts with source's conversion function; direct-initialization selects the deleted
// explicit constructor.
struct target;

struct source
{
    operator target() const;
};

struct target
{
    target() = default;
    explicit target(source) = delete;
};

// Constructible from an rvalue of its own type, but only explicitly.
struct explicit_move
{
    explicit explicit_move(explicit_move&&);
};

struct explicit_copy
{
    explicit_copy(explicit_copy&&);
    explicit explicit_copy(const explicit_copy&);
};

struct copy_from_non_const
{
    copy_from_non_const(copy_from_non_const&);
    copy_from_non_const(copy_from_non_const&&);
};

struct no_copy_from_lvalue
{
    no_copy_from_lvalue(no_copy_from_lvalue&) = delete;
    no_copy_from_lvalue(const no_copy_from_lvalue&);
    no_copy_from_lvalue(no_copy_from_lvalue&&);
};

struct explicit_from_const_lvalue
{
    explicit_from_const_lvalue(explicit_from_const_lvalue&);
    explicit explicit_from_const_lvalue(const explicit_from_const_lvalue&);
    explicit_from_const_lvalue(explicit_from_const_lvalue&&);
    explicit_from_const_lvalue(const explicit_from_const_lvalue&&);
};

struct no_copy_from_const_rvalue
{
    no_copy_from_const_rvalue(const no_copy_from_const_rvalue&);
    no_copy_from_const_rvalue(no_copy_from_const_rvalue&&);
    no_copy_from_const_rvalue(const no_copy_from_const_rvalue&&) = delete;
};

struct explicit_default
{
    explicit explicit_default() = default;
};

// "T t;" is well-formed and "T {}" is not: the member would be copy-initialized from {}.
struct explicit_default_member
{
    explicit_default m;
};

struct user_default
{
    user_default();

    int x;
};

struct private_default
{
private:
    private_default();
};

struct deleted_new
{
    void* operator new(std::size_t) = delete;
};

struct assign_returns_void
{
    void operator=(int);
};

struct assign_returns_value
{
    assign_returns_value operator=(const assign_returns_value&);
};

struct assign_returns_const
{
    const assign_returns_const& operator=(const assign_returns_const&);
};

// Assignable from int, with which it shares no common reference.
struct assign_unrelated
{
    assign_unrelated& operator=(int);
};

struct const_assignable
{
    const const_assignable& operator=(const const_assignable&) const;
};

// Pairs of unrelated types, and the type both convert to: named by a specialization of vstd's traits for the first pair
// and of std's for the second.
struct vstd_left
{
};

struct vstd_right
{
};

struct vstd_common
{
    vstd_common(vstd_left);
    vstd_common(vstd_right);
};

struct std_left
{
};

struct std_right
{
};

struct std_common
{
    std_common(std_left);
    std_common(std_right);
};

// The common reference is named, but only one of the two types converts to it.
struct half_left
{
};

struct half_right
{
};

struct half_common
{
    half_common(half_left);
};

// common_reference is not symmetric.
struct one_way_left
{
};

struct one_way_right
{
};

struct one_way_common_a
{
    one_way_common_a(one_way_left);
    one_way_common_a(one_way_right);
};

struct one_way_common_b
{
    one_way_common_b(one_way_left);
    one_way_common_b(one_way_right);
};

// Their common reference is int, but their common type depends on the order: int, or long.
struct asymmetric_left
{
    operator int() const;
};

struct asymmetric_right
{
    operator int() const;
};

// Their common reference is int, and both convert to their common type, which has no common reference with int.
struct island_left
{
    operator int() const;
};

struct island_right
{
    operator int() const;
};

struct island
{
    explicit island(island_left);
    explicit island(island_right);
};

} // namespace concepts_language

namespace vstd {

template <>
struct common_type<concepts_language::vstd_left, concepts_language::vstd_right>
{
    using type = concepts_language::vstd_common;
};

template <>
struct common_type<concepts_language::vstd_right, concepts_language::vstd_left>
{
    using type = concepts_language::vstd_common;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::half_left, concepts_language::half_right, TQual, UQual>
{
    using type = concepts_language::half_common;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::half_right, concepts_language::half_left, TQual, UQual>
{
    using type = concepts_language::half_common;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::one_way_left, concepts_language::one_way_right, TQual, UQual>
{
    using type = concepts_language::one_way_common_a;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::one_way_right, concepts_language::one_way_left, TQual, UQual>
{
    using type = concepts_language::one_way_common_b;
};

template <>
struct common_type<concepts_language::asymmetric_left, concepts_language::asymmetric_right>
{
    using type = int;
};

template <>
struct common_type<concepts_language::asymmetric_right, concepts_language::asymmetric_left>
{
    using type = long;
};

template <>
struct common_type<concepts_language::island_left, concepts_language::island_right>
{
    using type = concepts_language::island;
};

template <>
struct common_type<concepts_language::island_right, concepts_language::island_left>
{
    using type = concepts_language::island;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::asymmetric_left, concepts_language::asymmetric_right, TQual, UQual>
{
    using type = int;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::asymmetric_right, concepts_language::asymmetric_left, TQual, UQual>
{
    using type = int;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::island_left, concepts_language::island_right, TQual, UQual>
{
    using type = int;
};

template <template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference<concepts_language::island_right, concepts_language::island_left, TQual, UQual>
{
    using type = int;
};

} // namespace vstd

template <>
struct std::common_type<concepts_language::std_left, concepts_language::std_right>
{
    using type = concepts_language::std_common;
};

template <>
struct std::common_type<concepts_language::std_right, concepts_language::std_left>
{
    using type = concepts_language::std_common;
};

namespace {

using namespace vlibcpp_test::tt;
using namespace concepts_language;

// Against std's.
#if defined(__EDG__)
// Fewer pairs under cerastes's front end, which evaluates the products slowly.
using concept_pairs = list<void, std::nullptr_t, int, const int, double, int&, int&&, int*, scoped_enum, int[3], agg,
                           concrete, pub_d, to_int, implicit_int, move_only>;
#else
using concept_pairs = pair_types;
#endif

VLIBCPP_CHECK_FOR_ALL(all_types, vstd::integral<T> == std::integral<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::signed_integral<T> == std::signed_integral<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::unsigned_integral<T> == std::unsigned_integral<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::floating_point<T> == std::floating_point<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::destructible<T> == std::destructible<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::default_initializable<T> == std::default_initializable<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::move_constructible<T> == std::move_constructible<T>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::copy_constructible<T> == std::copy_constructible<T>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs, vstd::same_as<T, U> == std::same_as<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs, vstd::derived_from<T, U> == std::derived_from<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs, vstd::convertible_to<T, U> == std::convertible_to<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs,
                            vstd::common_reference_with<T, U> == std::common_reference_with<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs, vstd::common_with<T, U> == std::common_with<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs, vstd::assignable_from<T, U> == std::assignable_from<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(concept_pairs, concept_pairs,
                            vstd::constructible_from<T, U> == std::constructible_from<T, U>);

// same_as
static_assert(vstd::same_as<int, int>);
static_assert(vstd::same_as<void, void>);
static_assert(vstd::same_as<int[], int[]>);
static_assert(!vstd::same_as<int, const int>);
static_assert(!vstd::same_as<int, int&>);
static_assert(!vstd::same_as<int, long>);
static_assert(!vstd::same_as<char, signed char>);

// derived_from: publicly and unambiguously derived, or the same class, ignoring cv.
static_assert(vstd::derived_from<pub_d, base_a>);
static_assert(vstd::derived_from<deep, base_a>);
static_assert(vstd::derived_from<diamond, base_a>);
static_assert(vstd::derived_from<base_a, base_a>);
static_assert(vstd::derived_from<const pub_d, volatile base_a>);
static_assert(!vstd::derived_from<base_a, pub_d>);
static_assert(!vstd::derived_from<priv_d, base_a>);
static_assert(!vstd::derived_from<prot_d, base_a>);
static_assert(!vstd::derived_from<ambiguous, base_a>);
static_assert(!vstd::derived_from<int, int>);
static_assert(!vstd::derived_from<u_plain, u_plain>);
static_assert(!vstd::derived_from<pub_d&, base_a&>);
static_assert(!vstd::derived_from<pub_d*, base_a*>);

// convertible_to: both implicitly and explicitly.
static_assert(vstd::convertible_to<int, long>);
static_assert(vstd::convertible_to<double, int>);
static_assert(vstd::convertible_to<void, void>);
static_assert(vstd::convertible_to<pub_d*, base_a*>);
static_assert(vstd::convertible_to<int[3], int*>);
static_assert(vstd::convertible_to<fn_void, fn_void*>);
static_assert(vstd::convertible_to<int, implicit_int>);
static_assert(vstd::convertible_to<to_int, int>);
static_assert(vstd::convertible_to<move_only, move_only>);
static_assert(vstd::convertible_to<int&, const int&>);
static_assert(!vstd::convertible_to<int, explicit_int>);
static_assert(!vstd::convertible_to<priv_d*, base_a*>);
static_assert(!vstd::convertible_to<move_only&, move_only>);
static_assert(!vstd::convertible_to<const int*, int*>);
static_assert(!vstd::convertible_to<int, void>);
static_assert(!vstd::convertible_to<int, int&>);
static_assert(!vstd::convertible_to<int[3], int[3]>);
static_assert(!vstd::convertible_to<scoped_enum, int>);
static_assert(vstd::is_convertible_v<source, target>);
static_assert(!vstd::convertible_to<source, target>);

// common_reference_with
static_assert(vstd::common_reference_with<int&, const int&>);
static_assert(vstd::common_reference_with<int, long>);
static_assert(vstd::common_reference_with<pub_d&, base_a&>);
static_assert(vstd::common_reference_with<const pub_d&, base_a&>);
static_assert(vstd::common_reference_with<void, void>);
static_assert(vstd::common_reference_with<std::string, const char*>);
static_assert(!vstd::common_reference_with<int, void>);
static_assert(!vstd::common_reference_with<int, int*>);
static_assert(!vstd::common_reference_with<int, scoped_enum>);
static_assert(!vstd::common_reference_with<priv_d&, base_a&>);
static_assert(!vstd::common_reference_with<half_left, half_right>);     // half_right does not convert
static_assert(!vstd::common_reference_with<half_right, half_left>);
static_assert(vstd::is_same_v<vstd::common_reference_t<half_left, half_right>, half_common>);
static_assert(!vstd::common_reference_with<one_way_left, one_way_right>); // two different common references
static_assert(!vstd::common_reference_with<one_way_right, one_way_left>);
static_assert(vstd::convertible_to<one_way_left, vstd::common_reference_t<one_way_left, one_way_right>>);
static_assert(vstd::convertible_to<one_way_right, vstd::common_reference_t<one_way_left, one_way_right>>);

// common_with
static_assert(vstd::common_with<int, long>);
static_assert(vstd::common_with<int, double>);
static_assert(vstd::common_with<int*, std::nullptr_t>);
static_assert(vstd::common_with<pub_d*, base_a*>);
static_assert(vstd::common_with<std::string, const char*>);
static_assert(vstd::common_with<void, void>);
static_assert(!vstd::common_with<int, void>);
static_assert(!vstd::common_with<int, int*>);
static_assert(!vstd::common_with<scoped_enum, int>);
static_assert(!vstd::common_with<empty, agg>);
static_assert(!vstd::common_with<asymmetric_left, asymmetric_right>); // the common type depends on the order
static_assert(vstd::common_reference_with<const asymmetric_left&, const asymmetric_right&>);
static_assert(!vstd::common_with<island_left, island_right>); // the common type and reference have none in common
static_assert(vstd::common_reference_with<const island_left&, const island_right&>);

// vstd's concepts see vstd's specializations of common_type and basic_common_reference, and not std's; and std's
// concepts the other way round.
static_assert(vstd::common_with<vstd_left, vstd_right>);
static_assert(vstd::common_with<vstd_right, vstd_left>);
static_assert(vstd::common_reference_with<vstd_left, vstd_right>);
static_assert(!std::common_with<vstd_left, vstd_right>);
static_assert(!std::common_reference_with<vstd_left, vstd_right>);
static_assert(std::common_with<std_left, std_right>);
static_assert(std::common_reference_with<std_left, std_right>);
static_assert(!vstd::common_with<std_left, std_right>);
static_assert(!vstd::common_reference_with<std_left, std_right>);

// So two durations of which neither converts to the other share a common type only in std.
using halves = std::chrono::duration<long, std::ratio<1, 2>>;
using thirds = std::chrono::duration<long, std::ratio<1, 3>>;
static_assert(std::common_with<halves, thirds>);
static_assert(!vstd::common_with<halves, thirds>);
static_assert(vstd::common_with<std::chrono::seconds, std::chrono::milliseconds>); // seconds convert to milliseconds

// The arithmetic concepts.  bool and the character types are integral; so is __int128, in every mode.
static_assert(vstd::integral<bool>);
static_assert(vstd::integral<char>);
static_assert(vstd::integral<char8_t>);
static_assert(vstd::integral<wchar_t>);
static_assert(vstd::integral<int>);
static_assert(vstd::integral<const volatile unsigned long long>);
static_assert(vstd::integral<int128_type>);
static_assert(vstd::integral<uint128_type>);
static_assert(!vstd::integral<double>);
static_assert(!vstd::integral<int&>);
static_assert(!vstd::integral<int*>);
static_assert(!vstd::integral<unscoped_enum>);
static_assert(!vstd::integral<scoped_enum>);
static_assert(!vstd::integral<to_int>);
static_assert(!vstd::integral<std::nullptr_t>);
static_assert(!vstd::integral<void>);
static_assert(vstd::signed_integral<int>);
static_assert(vstd::signed_integral<signed char>);
static_assert(vstd::signed_integral<const long>);
static_assert(vstd::signed_integral<int128_type>);
static_assert(vstd::signed_integral<char> == vstd::is_signed_v<char>);
static_assert(!vstd::signed_integral<unsigned>);
static_assert(!vstd::signed_integral<bool>);
static_assert(!vstd::signed_integral<double>); // signed, but not integral
static_assert(vstd::unsigned_integral<unsigned>);
static_assert(vstd::unsigned_integral<bool>);
static_assert(vstd::unsigned_integral<char8_t>);
static_assert(vstd::unsigned_integral<uint128_type>);
static_assert(vstd::unsigned_integral<char> != vstd::signed_integral<char>);
static_assert(!vstd::unsigned_integral<int>);
static_assert(!vstd::unsigned_integral<double>);
static_assert(!vstd::unsigned_integral<unsigned&>);
static_assert(vstd::floating_point<float>);
static_assert(vstd::floating_point<const double>);
static_assert(vstd::floating_point<long double>);
static_assert(!vstd::floating_point<int>);
static_assert(!vstd::floating_point<double&>);
static_assert(!vstd::floating_point<with_float>);

// vlibcpp's choice of the floating-point types: C++23's, and not the compiler's others.
#if defined(__SIZEOF_FLOAT128__)
__extension__ typedef __float128 float128_gnu;
static_assert(!vstd::floating_point<float128_gnu>);
#endif

#if defined(__STDCPP_FLOAT16_T__)
static_assert(vstd::floating_point<std::float16_t>);
#elif defined(__FLT16_MAX__)
static_assert(!vstd::floating_point<_Float16>);
#endif

// assignable_from: the left operand is an lvalue, = returns it, and the types share a common reference.
static_assert(vstd::assignable_from<int&, int>);
static_assert(vstd::assignable_from<int&, int&>);
static_assert(vstd::assignable_from<int&, const long&>);
static_assert(vstd::assignable_from<int*&, std::nullptr_t>);
static_assert(vstd::assignable_from<std::string&, const char*>);
static_assert(vstd::assignable_from<move_only&, move_only>);
static_assert(vstd::assignable_from<const const_assignable&, const_assignable>);
static_assert(!vstd::assignable_from<int, int>);
static_assert(!vstd::assignable_from<int&&, int>);
static_assert(!vstd::assignable_from<const int&, int>);
static_assert(!vstd::assignable_from<int*&, const int*>);
static_assert(!vstd::assignable_from<int*&, int>);
static_assert(!vstd::assignable_from<move_only&, move_only&>);
static_assert(!vstd::assignable_from<scoped_enum&, int>);
static_assert(!vstd::assignable_from<int (&)[3], int (&)[3]>);
static_assert(!vstd::assignable_from<assign_returns_void&, int>);
static_assert(!vstd::assignable_from<assign_returns_value&, assign_returns_value>);
static_assert(!vstd::assignable_from<assign_returns_value, assign_returns_value>); // = returns the type, not an lvalue
static_assert(!vstd::assignable_from<assign_returns_const&, assign_returns_const>);
static_assert(vstd::is_assignable_v<assign_unrelated&, int>);
static_assert(!vstd::assignable_from<assign_unrelated&, int>);

// destructible: the destructor does not throw.
static_assert(vstd::destructible<int>);
static_assert(vstd::destructible<int&>);
static_assert(vstd::destructible<int[3]>);
static_assert(vstd::destructible<std::string>);
static_assert(vstd::destructible<abstract_vdtor>);
static_assert(!vstd::destructible<void>);
static_assert(!vstd::destructible<int[]>);
static_assert(!vstd::destructible<fn_void>);
static_assert(!vstd::destructible<del_dtor>);
static_assert(!vstd::destructible<priv_dtor>);
static_assert(vstd::is_destructible_v<throwing>);
static_assert(!vstd::destructible<throwing>);

// constructible_from, explicitly too.
static_assert(vstd::constructible_from<int>);
static_assert(vstd::constructible_from<int, double>);
static_assert(vstd::constructible_from<explicit_int, int>);
static_assert(vstd::constructible_from<int&, int&>);
static_assert(vstd::constructible_from<const int&, int>);
static_assert(vstd::constructible_from<std::string, std::size_t, char>);
static_assert(vstd::constructible_from<std::string, const char*, std::size_t>);
static_assert(!vstd::constructible_from<explicit_int>);
static_assert(!vstd::constructible_from<int, int*>);
static_assert(!vstd::constructible_from<int, int, int>);
static_assert(!vstd::constructible_from<int&>);
static_assert(!vstd::constructible_from<int&, int>);
static_assert(!vstd::constructible_from<void>);
static_assert(!vstd::constructible_from<abstract>);
static_assert(vstd::is_constructible_v<int[3]> && vstd::constructible_from<int[3]>);
static_assert(!vstd::constructible_from<int[]>);
static_assert(!vstd::constructible_from<throwing>); // constructible, but not destructible
// cerastes's front end answers false, though it accepts agg(1, 2.0).
#if defined(__cpp_aggregate_paren_init) && !defined(__EDG__)
static_assert(vstd::constructible_from<agg, int, double>);
#endif

// default_initializable: T(), T {} and "T t;".
static_assert(vstd::default_initializable<int>);
static_assert(vstd::default_initializable<int*>);
static_assert(vstd::default_initializable<int[3]>);
static_assert(vstd::default_initializable<agg>);
static_assert(vstd::default_initializable<std::string>);
static_assert(vstd::default_initializable<explicit_default>);
static_assert(vstd::default_initializable<const user_default>);
static_assert(vstd::default_initializable<deleted_new>); // ::new does not use the class's
static_assert(!vstd::default_initializable<void>);
static_assert(!vstd::default_initializable<int&>);
static_assert(!vstd::default_initializable<int[]>);
static_assert(!vstd::default_initializable<explicit_int>);
static_assert(!vstd::default_initializable<del_default>);
static_assert(!vstd::default_initializable<private_default>);
static_assert(!vstd::default_initializable<abstract>);
static_assert(!vstd::default_initializable<throwing>);
static_assert(vstd::constructible_from<const int>); // const int() and const int {}, but not "const int i;"
static_assert(!vstd::default_initializable<const int>);
static_assert(!vstd::default_initializable<const int[3]>);
static_assert(!vstd::default_initializable<const agg>);
static_assert(vstd::constructible_from<explicit_default_member>);
static_assert(!vstd::default_initializable<explicit_default_member>);

// move_constructible: of objects and references.
static_assert(vstd::move_constructible<int>);
static_assert(vstd::move_constructible<const int>);
static_assert(vstd::move_constructible<int&>);
static_assert(vstd::move_constructible<int&&>);
static_assert(vstd::move_constructible<move_only>);
static_assert(vstd::move_constructible<std::unique_ptr<int>>);
static_assert(!vstd::move_constructible<const move_only>);
static_assert(!vstd::move_constructible<void>);
static_assert(!vstd::move_constructible<int[3]>);
static_assert(!vstd::move_constructible<fn_void>);
static_assert(!vstd::move_constructible<del_copy>);
static_assert(!vstd::move_constructible<abstract>);
static_assert(!vstd::move_constructible<throwing>);
static_assert(vstd::constructible_from<explicit_move, explicit_move>);
static_assert(!vstd::move_constructible<explicit_move>);

// copy_constructible: from lvalues, const lvalues and const rvalues.
static_assert(vstd::copy_constructible<int>);
static_assert(vstd::copy_constructible<const int>);
static_assert(vstd::copy_constructible<int&>);
static_assert(vstd::copy_constructible<std::string>);
static_assert(vstd::copy_constructible<nothrow_special>);
static_assert(!vstd::copy_constructible<int&&>);
static_assert(!vstd::copy_constructible<move_only>);
static_assert(!vstd::copy_constructible<int[3]>);
static_assert(!vstd::copy_constructible<void>);
static_assert(vstd::move_constructible<explicit_copy>);
static_assert(!vstd::copy_constructible<explicit_copy>);
static_assert(vstd::move_constructible<copy_from_non_const>);
static_assert(!vstd::copy_constructible<copy_from_non_const>);
static_assert(vstd::is_copy_constructible_v<no_copy_from_lvalue> && vstd::move_constructible<no_copy_from_lvalue>);
static_assert(!vstd::copy_constructible<no_copy_from_lvalue>);
static_assert(vstd::is_copy_constructible_v<explicit_from_const_lvalue>);
static_assert(vstd::move_constructible<explicit_from_const_lvalue>);
static_assert(!vstd::copy_constructible<explicit_from_const_lvalue>);
static_assert(vstd::is_copy_constructible_v<no_copy_from_const_rvalue>);
static_assert(vstd::move_constructible<no_copy_from_const_rvalue>);
static_assert(!vstd::copy_constructible<no_copy_from_const_rvalue>);

// A function that only a concept selects.
template <vstd::integral T>
constexpr int kind(T)
{
    return 1;
}

template <vstd::floating_point T>
constexpr int kind(T)
{
    return 2;
}

template <vstd::convertible_to<const char*> T>
constexpr int kind(T)
{
    return 3;
}

constexpr int kind(...)
{
    return 0;
}

} // namespace

TEST(concepts_language, select_an_overload)
{
    CHECK_EQ_INT(kind(1), 1);
    CHECK_EQ_INT(kind('a'), 1);
    CHECK_EQ_INT(kind(1.5), 2);
    CHECK_EQ_INT(kind("text"), 3);
    CHECK_EQ_INT(kind(scoped_enum::a), 0);
}
