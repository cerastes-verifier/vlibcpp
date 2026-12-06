// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// What vstd chooses itself where it differs from the standard libraries, or where they differ from each other: the
// extended floating-point types (only the ones the standard names, through the __STDCPP_*_T__ macros of C++23),
// __int128 (an integer type whenever the compiler has it), the traits that std cannot tell apart from vstd's (the
// types are vstd's own), the conditional facilities and their macros, aligned_storage's default alignment, and
// is_invocable_r with a reference result that binds to a temporary.  These checks do not compare with std.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <type_traits>
#include <version>

#if __cplusplus >= 202302L && __has_include(<stdfloat>)
#  include <stdfloat>
#endif

// The deprecated aligned_storage is used here on purpose.
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

namespace {

using namespace vlibcpp_test::tt;

// The macros are always defined, to 0 or 1.
static_assert(VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE == 0 || VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE == 1);
static_assert(VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF == 0 ||
              VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF == 1);
static_assert(VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS == 0 ||
              VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS == 1);
static_assert(VLIBCPP_HAS_IS_CORRESPONDING_MEMBER == 0 || VLIBCPP_HAS_IS_CORRESPONDING_MEMBER == 1);
static_assert(VLIBCPP_HAS_IS_IMPLICIT_LIFETIME == 0 || VLIBCPP_HAS_IS_IMPLICIT_LIFETIME == 1);
static_assert(VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY == 0 || VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY == 1);
static_assert(VLIBCPP_HAS_IS_VIRTUAL_BASE_OF == 0 || VLIBCPP_HAS_IS_VIRTUAL_BASE_OF == 1);
static_assert(VLIBCPP_HAS_IS_WITHIN_LIFETIME == 0 || VLIBCPP_HAS_IS_WITHIN_LIFETIME == 1);

// The compilers of the CI on Linux, GCC 16 and Clang 21: what each has.  The values are the same in every standard.
// Another version (a compiler update, Apple Clang) skips these.  (Not under cerastes's front end, which defines
// __GNUC__ too but has its own builtins.)
#if defined(__GNUC__) && __GNUC__ == 16 && !defined(__clang__) && !defined(__EDG__)
static_assert(VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE == 1);
static_assert(VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF == 1);
static_assert(VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS == 1);
static_assert(VLIBCPP_HAS_IS_CORRESPONDING_MEMBER == 1);
static_assert(VLIBCPP_HAS_IS_IMPLICIT_LIFETIME == 1);
static_assert(VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY == 1);
static_assert(VLIBCPP_HAS_IS_VIRTUAL_BASE_OF == 1);
static_assert(VLIBCPP_HAS_IS_WITHIN_LIFETIME == 0);
#endif

#if defined(__clang__) && __clang_major__ == 21 && !defined(__apple_build_version__) && !defined(__EDG__)
static_assert(VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE == 1);
static_assert(VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF == 1);
static_assert(VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS == 0);
static_assert(VLIBCPP_HAS_IS_CORRESPONDING_MEMBER == 0);
static_assert(VLIBCPP_HAS_IS_IMPLICIT_LIFETIME == 1);
static_assert(VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY == 1);
static_assert(VLIBCPP_HAS_IS_VIRTUAL_BASE_OF == 1);
static_assert(VLIBCPP_HAS_IS_WITHIN_LIFETIME == 1);
#endif

// __int128 is an integer type wherever the compiler has it, also in strict mode.
#if defined(__SIZEOF_INT128__)
static_assert(vstd::is_integral_v<int128_type>);
static_assert(vstd::is_integral_v<uint128_type>);
static_assert(vstd::is_integral_v<const volatile int128_type>);
static_assert(vstd::is_arithmetic_v<int128_type>);
static_assert(vstd::is_fundamental_v<uint128_type>);
static_assert(vstd::is_scalar_v<int128_type>);
static_assert(vstd::is_signed_v<int128_type>);
static_assert(!vstd::is_unsigned_v<int128_type>);
static_assert(vstd::is_unsigned_v<uint128_type>);
static_assert(!vstd::is_signed_v<uint128_type>);
static_assert(!vstd::is_floating_point_v<int128_type>);
static_assert(std::is_same_v<vstd::make_signed_t<uint128_type>, int128_type>);
static_assert(std::is_same_v<vstd::make_unsigned_t<int128_type>, uint128_type>);
static_assert(std::is_same_v<vstd::make_signed_t<const uint128_type>, const int128_type>);
static_assert(std::is_same_v<vstd::make_unsigned_t<uint128_type>, uint128_type>);
static_assert(vstd::is_trivially_copyable_v<int128_type>);
static_assert(!std::is_same_v<int128_type, long long>);
static_assert(vstd::alignment_of_v<int128_type> == alignof(int128_type));
#endif

// __float128 is not a floating-point type of the standard.
#if defined(__SIZEOF_FLOAT128__)
__extension__ typedef __float128 float128_gnu;

static_assert(!vstd::is_floating_point_v<float128_gnu>);
static_assert(!vstd::is_arithmetic_v<float128_gnu>);
static_assert(!vstd::is_fundamental_v<float128_gnu>);
static_assert(!vstd::is_scalar_v<float128_gnu>);
static_assert(!vstd::is_integral_v<float128_gnu>);
static_assert(!vstd::is_signed_v<float128_gnu>);
static_assert(!vstd::is_unsigned_v<float128_gnu>);
static_assert(!vstd::is_floating_point_v<const volatile float128_gnu>);
#endif

// _Float16, when the standard does not name it (std::float16_t exists only in C++23 and later where the compiler
// defines __STDCPP_FLOAT16_T__).
#if defined(__FLT16_MAX__) && !defined(__STDCPP_FLOAT16_T__)
static_assert(!vstd::is_floating_point_v<_Float16>);
static_assert(!vstd::is_arithmetic_v<_Float16>);
static_assert(!vstd::is_fundamental_v<_Float16>);
static_assert(!vstd::is_scalar_v<_Float16>);
static_assert(!vstd::is_signed_v<_Float16>);
#endif

// _Float32x and _Float64x are never the standard's types.
#if defined(__FLT32X_MAX__) && !defined(__clang__)
static_assert(!vstd::is_floating_point_v<_Float32x>);
static_assert(!vstd::is_arithmetic_v<_Float32x>);
#endif

#if defined(__FLT64X_MAX__) && !defined(__clang__)
static_assert(!vstd::is_floating_point_v<_Float64x>);
static_assert(!vstd::is_arithmetic_v<_Float64x>);
#endif

// The extended floating-point types of C++23, each under its macro.
#if defined(__STDCPP_FLOAT16_T__)
static_assert(vstd::is_floating_point_v<std::float16_t>);
static_assert(vstd::is_floating_point_v<const std::float16_t>);
static_assert(vstd::is_arithmetic_v<std::float16_t>);
static_assert(vstd::is_fundamental_v<std::float16_t>);
static_assert(vstd::is_scalar_v<std::float16_t>);
static_assert(vstd::is_signed_v<std::float16_t>);
static_assert(!vstd::is_unsigned_v<std::float16_t>);
static_assert(!vstd::is_integral_v<std::float16_t>);
static_assert(!std::is_same_v<std::float16_t, float>);
#endif

#if defined(__STDCPP_FLOAT32_T__)
static_assert(vstd::is_floating_point_v<std::float32_t>);
static_assert(vstd::is_arithmetic_v<std::float32_t>);
static_assert(vstd::is_signed_v<std::float32_t>);
static_assert(vstd::is_floating_point_v<volatile std::float32_t>);
#endif

#if defined(__STDCPP_FLOAT64_T__)
static_assert(vstd::is_floating_point_v<std::float64_t>);
static_assert(vstd::is_arithmetic_v<std::float64_t>);
static_assert(vstd::is_signed_v<std::float64_t>);
#endif

#if defined(__STDCPP_FLOAT128_T__)
static_assert(vstd::is_floating_point_v<std::float128_t>);
static_assert(vstd::is_arithmetic_v<std::float128_t>);
static_assert(vstd::is_signed_v<std::float128_t>);
static_assert(!std::is_same_v<std::float128_t, long double>);
#endif

#if defined(__STDCPP_BFLOAT16_T__)
static_assert(vstd::is_floating_point_v<std::bfloat16_t>);
static_assert(vstd::is_arithmetic_v<std::bfloat16_t>);
static_assert(vstd::is_signed_v<std::bfloat16_t>);
#endif

// The standard types are vstd's own classes.
static_assert(!std::is_same_v<vstd::true_type, std::true_type>);
static_assert(!std::is_same_v<vstd::is_integral<int>, std::is_integral<int>>);
static_assert(!std::is_same_v<vstd::is_integral<int>::type, std::true_type>);
static_assert(!std::is_same_v<vstd::remove_const<const int>, std::remove_const<const int>>);
static_assert(!std::is_base_of_v<std::true_type, vstd::is_integral<int>>);
static_assert(!std::is_base_of_v<std::false_type, vstd::is_integral<double>>);
static_assert(!std::is_base_of_v<std::integral_constant<std::size_t, 2U>, vstd::rank<int[1][2]>>);
static_assert(!std::is_base_of_v<std::true_type, vstd::conjunction<>>);
static_assert(!std::is_same_v<vstd::negation<vstd::true_type>::type, std::false_type>);

// aligned_storage's default alignment is the largest alignment of a fundamental type that fits, at most that of
// max_align_t; vlibcpp's choice, which the standard leaves to the implementation within "the most stringent alignment
// requirement of any C++ object type whose size is at most Len".
static_assert(alignof(vstd::aligned_storage_t<1U>) == 1U);
static_assert(alignof(vstd::aligned_storage_t<2U>) == alignof(short));
static_assert(alignof(vstd::aligned_storage_t<sizeof(int)>) >= alignof(int));
static_assert(alignof(vstd::aligned_storage_t<sizeof(double)>) >= alignof(double));
static_assert(alignof(vstd::aligned_storage_t<1000U>) <= alignof(std::max_align_t));
static_assert(alignof(vstd::aligned_storage_t<1000U>) >= alignof(double));
static_assert(alignof(vstd::aligned_storage_t<sizeof(long long)>) >= alignof(long long));

// is_invocable_r applies the rule of the C++23 [meta.rel]: false for a reference result that would bind a temporary
// (P2255R2), in every standard.
static_assert(!vstd::is_invocable_r_v<const int&, int (*)(int), int>);
static_assert(!vstd::is_invocable_r_v<int&&, int (*)(int), int>);
static_assert(!vstd::is_invocable_r_v<const long&, int (*)(int), int>);
static_assert(!vstd::is_nothrow_invocable_r_v<const int&, int (*)(int) noexcept, int>);
static_assert(vstd::is_invocable_r_v<const int&, const int& (*)(int), int>);
static_assert(vstd::is_invocable_r_v<int&&, int&& (*)(int), int>);
static_assert(vstd::is_invocable_r_v<int, int (*)(int), int>);

#if VLIBCPP_HAS_IS_IMPLICIT_LIFETIME
static_assert(vstd::is_implicit_lifetime_v<int>);
static_assert(vstd::is_implicit_lifetime_v<const int>);
static_assert(vstd::is_implicit_lifetime_v<int[3]>);
static_assert(vstd::is_implicit_lifetime_v<int[]>);
static_assert(vstd::is_implicit_lifetime_v<agg>);
static_assert(vstd::is_implicit_lifetime_v<void*>);
static_assert(vstd::is_implicit_lifetime_v<unscoped_enum>);
static_assert(vstd::is_implicit_lifetime_v<empty>);
static_assert(vstd::is_implicit_lifetime_v<std::nullptr_t>);
static_assert(vstd::is_implicit_lifetime_v<int mem::*>);
static_assert(!vstd::is_implicit_lifetime_v<void>);
static_assert(!vstd::is_implicit_lifetime_v<int&>);
static_assert(!vstd::is_implicit_lifetime_v<void()>);
static_assert(!vstd::is_implicit_lifetime_v<poly>);
static_assert(!vstd::is_implicit_lifetime_v<not_trivially_copyable>);
static_assert(!vstd::is_implicit_lifetime_v<throwing>);
static_assert(vstd::is_implicit_lifetime_v<del_dtor>); // an aggregate whose destructor is not user-provided
static_assert(!vstd::is_implicit_lifetime_v<priv_dtor>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_implicit_lifetime<int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_implicit_lifetime<void>>);
#  if defined(__cpp_lib_is_implicit_lifetime)
VLIBCPP_CHECK_UNARY(all_types, is_implicit_lifetime);
#  endif
#endif

#if VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY
static_assert(vstd::reference_constructs_from_temporary_v<const int&, int>);
static_assert(vstd::reference_constructs_from_temporary_v<int&&, int>);
static_assert(vstd::reference_constructs_from_temporary_v<const int&, long>);
static_assert(!vstd::reference_constructs_from_temporary_v<int&, int>);
static_assert(!vstd::reference_constructs_from_temporary_v<const int&, int&>);
static_assert(!vstd::reference_constructs_from_temporary_v<const int&, const int&>);
static_assert(!vstd::reference_constructs_from_temporary_v<int, int>);
static_assert(!vstd::reference_constructs_from_temporary_v<int&&, int&&>);
static_assert(vstd::reference_converts_from_temporary_v<const int&, int>);
static_assert(vstd::reference_converts_from_temporary_v<int&&, int>);
static_assert(vstd::reference_converts_from_temporary_v<const int&, long>);
static_assert(!vstd::reference_converts_from_temporary_v<int&, int>);
static_assert(!vstd::reference_converts_from_temporary_v<const int&, int&>);
static_assert(!vstd::reference_converts_from_temporary_v<int, int>);
static_assert(!vstd::reference_converts_from_temporary_v<const int&, const int&>);
static_assert(vstd::reference_constructs_from_temporary_v<const std::string&, const char*>);
static_assert(vstd::reference_converts_from_temporary_v<const std::string&, const char*>);
static_assert(!vstd::reference_constructs_from_temporary_v<const explicit_int&, int>);
static_assert(!vstd::reference_converts_from_temporary_v<const explicit_int&, int>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::reference_constructs_from_temporary<const int&, int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::reference_converts_from_temporary<int&, int>>);
#  if defined(__cpp_lib_reference_from_temporary)
VLIBCPP_CHECK_BINARY(pair_types, pair_types, reference_constructs_from_temporary);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, reference_converts_from_temporary);
#  endif
#endif

} // namespace

int main()
{
    // is_within_lifetime and the C++23 names exist exactly when their macros say so: here, the macros' values are
    // checks.
    VLIBCPP_TEST(VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE == 0 || VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE == 1);
    VLIBCPP_TEST(vstd::is_integral<int>::value);

    return vlibcpp_test::report_errors();
}
