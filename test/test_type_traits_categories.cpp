// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The type categories of vstd (primary, composite) and the cv, array and enumeration queries, against std's over the
// matrix of types, and against hand-written answers for the cases the standard spells out.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <type_traits>
#include <version>

namespace {

using namespace vlibcpp_test::tt;

// The primary categories.
VLIBCPP_CHECK_UNARY(all_types, is_void);
VLIBCPP_CHECK_UNARY(all_types, is_null_pointer);
VLIBCPP_CHECK_UNARY(all_types, is_integral);
VLIBCPP_CHECK_UNARY(all_types, is_floating_point);
VLIBCPP_CHECK_UNARY(all_types, is_array);
VLIBCPP_CHECK_UNARY(all_types, is_pointer);
VLIBCPP_CHECK_UNARY(all_types, is_lvalue_reference);
VLIBCPP_CHECK_UNARY(all_types, is_rvalue_reference);
VLIBCPP_CHECK_UNARY(all_types, is_member_object_pointer);
VLIBCPP_CHECK_UNARY(all_types, is_member_function_pointer);
VLIBCPP_CHECK_UNARY(all_types, is_enum);
VLIBCPP_CHECK_UNARY(all_types, is_union);
VLIBCPP_CHECK_UNARY(all_types, is_class);
VLIBCPP_CHECK_UNARY(all_types, is_function);

// The composite categories.
VLIBCPP_CHECK_UNARY(all_types, is_reference);
VLIBCPP_CHECK_UNARY(all_types, is_arithmetic);
VLIBCPP_CHECK_UNARY(all_types, is_fundamental);
VLIBCPP_CHECK_UNARY(all_types, is_object);
VLIBCPP_CHECK_UNARY(all_types, is_scalar);
VLIBCPP_CHECK_UNARY(all_types, is_compound);
VLIBCPP_CHECK_UNARY(all_types, is_member_pointer);

// The queries of cv, arrays, signedness.
VLIBCPP_CHECK_UNARY(all_types, is_const);
VLIBCPP_CHECK_UNARY(all_types, is_volatile);
VLIBCPP_CHECK_UNARY(all_types, is_bounded_array);
VLIBCPP_CHECK_UNARY(all_types, is_unbounded_array);
VLIBCPP_CHECK_UNARY(all_types, is_signed);
VLIBCPP_CHECK_UNARY(all_types, is_unsigned);

#if defined(__cpp_lib_is_scoped_enum)
VLIBCPP_CHECK_UNARY(all_types, is_scoped_enum);
#endif

// Exactly one primary category holds for every type.
VLIBCPP_CHECK_FOR_ALL(all_types,
                      (int {vstd::is_void_v<T>} + int {vstd::is_null_pointer_v<T>} + int {vstd::is_integral_v<T>} +
                       int {vstd::is_floating_point_v<T>} + int {vstd::is_array_v<T>} + int {vstd::is_pointer_v<T>} +
                       int {vstd::is_lvalue_reference_v<T>} + int {vstd::is_rvalue_reference_v<T>} +
                       int {vstd::is_member_object_pointer_v<T>} + int {vstd::is_member_function_pointer_v<T>} +
                       int {vstd::is_enum_v<T>} + int {vstd::is_union_v<T>} + int {vstd::is_class_v<T>} +
                       int {vstd::is_function_v<T>}) == 1);

// The composite categories as the standard defines them, from vstd's own primaries.
VLIBCPP_CHECK_FOR_ALL(all_types,
                      vstd::is_reference_v<T> == (vstd::is_lvalue_reference_v<T> || vstd::is_rvalue_reference_v<T>) &&
                          vstd::is_arithmetic_v<T> == (vstd::is_integral_v<T> || vstd::is_floating_point_v<T>) &&
                          vstd::is_fundamental_v<T> == (vstd::is_arithmetic_v<T> || vstd::is_void_v<T> ||
                                                        vstd::is_null_pointer_v<T>) &&
                          vstd::is_object_v<T> == (vstd::is_scalar_v<T> || vstd::is_array_v<T> || vstd::is_union_v<T> ||
                                                   vstd::is_class_v<T>) &&
                          vstd::is_scalar_v<T> == (vstd::is_arithmetic_v<T> || vstd::is_enum_v<T> ||
                                                   vstd::is_pointer_v<T> || vstd::is_member_pointer_v<T> ||
                                                   vstd::is_null_pointer_v<T>) &&
                          vstd::is_compound_v<T> == !vstd::is_fundamental_v<T> &&
                          vstd::is_member_pointer_v<T> == (vstd::is_member_object_pointer_v<T> ||
                                                           vstd::is_member_function_pointer_v<T>));

// The answers the standard spells out.
static_assert(vstd::is_void_v<const volatile void>);
static_assert(!vstd::is_void_v<void*>);
static_assert(vstd::is_null_pointer_v<const std::nullptr_t>);
static_assert(!vstd::is_null_pointer_v<void*>);
static_assert(vstd::is_integral_v<const volatile int>);
static_assert(vstd::is_integral_v<bool>);
static_assert(vstd::is_integral_v<char8_t>);
static_assert(vstd::is_integral_v<char16_t>);
static_assert(vstd::is_integral_v<char32_t>);
static_assert(vstd::is_integral_v<wchar_t>);
static_assert(!vstd::is_integral_v<int&>);
static_assert(!vstd::is_integral_v<scoped_enum>);
static_assert(!vstd::is_integral_v<unscoped_enum>);
static_assert(!vstd::is_integral_v<float>);
static_assert(vstd::is_floating_point_v<const double>);
static_assert(vstd::is_floating_point_v<long double>);
static_assert(!vstd::is_floating_point_v<int>);
static_assert(vstd::is_array_v<int[]>);
static_assert(vstd::is_array_v<const int[2][3]>);
static_assert(!vstd::is_array_v<int (*)[3]>);
static_assert(!vstd::is_array_v<int (&)[3]>);
static_assert(vstd::is_pointer_v<int* const volatile>);
static_assert(!vstd::is_pointer_v<int mem::*>);
static_assert(!vstd::is_pointer_v<std::nullptr_t>);
static_assert(vstd::is_lvalue_reference_v<int&>);
static_assert(!vstd::is_lvalue_reference_v<int&&>);
static_assert(vstd::is_rvalue_reference_v<int&&>);
static_assert(vstd::is_rvalue_reference_v<void (&&)()>);
static_assert(vstd::is_member_object_pointer_v<int mem::*>);
static_assert(vstd::is_member_object_pointer_v<int (mem::*)[2]>);
static_assert(!vstd::is_member_object_pointer_v<void (mem::*)()>);
static_assert(vstd::is_member_function_pointer_v<void (mem::*)() const volatile&& noexcept>);
static_assert(vstd::is_member_function_pointer_v<void (mem::*const)()>);
static_assert(vstd::is_member_function_pointer_v<void (mem::*)(int, ...)>);
static_assert(vstd::is_enum_v<const scoped_enum>);
static_assert(!vstd::is_enum_v<int>);
static_assert(vstd::is_union_v<volatile u_plain>);
static_assert(!vstd::is_union_v<agg>);
static_assert(vstd::is_class_v<const agg>);
static_assert(vstd::is_class_v<abstract>);
static_assert(!vstd::is_class_v<u_plain>);
static_assert(!vstd::is_class_v<scoped_enum>);
static_assert(vstd::is_function_v<void()>);
static_assert(vstd::is_function_v<void() const volatile&& noexcept>);
static_assert(vstd::is_function_v<int(int, ...)>);
static_assert(!vstd::is_function_v<void (&)()>);
static_assert(!vstd::is_function_v<void (*)()>);
static_assert(!vstd::is_function_v<const int>);

static_assert(vstd::is_object_v<int[]>);
static_assert(!vstd::is_object_v<void>);
static_assert(!vstd::is_object_v<void()>);
static_assert(!vstd::is_object_v<int&>);
static_assert(vstd::is_scalar_v<unscoped_enum>);
static_assert(!vstd::is_scalar_v<int[2]>);
static_assert(vstd::is_compound_v<int&>);
static_assert(vstd::is_compound_v<void()>);
static_assert(!vstd::is_compound_v<void>);
static_assert(!vstd::is_compound_v<std::nullptr_t>);

static_assert(vstd::is_const_v<const int>);
static_assert(vstd::is_const_v<const volatile int>);
static_assert(!vstd::is_const_v<const int*>);
static_assert(vstd::is_const_v<int* const>);
static_assert(!vstd::is_const_v<const int&>);
static_assert(vstd::is_const_v<const int[3]>);
static_assert(!vstd::is_const_v<void() const>);
static_assert(vstd::is_volatile_v<volatile int>);
static_assert(!vstd::is_volatile_v<volatile int*>);
static_assert(vstd::is_bounded_array_v<int[3]>);
static_assert(vstd::is_bounded_array_v<int[2][3]>);
static_assert(!vstd::is_bounded_array_v<int[]>);
static_assert(vstd::is_unbounded_array_v<int[]>);
static_assert(vstd::is_unbounded_array_v<int[][3]>);
static_assert(!vstd::is_unbounded_array_v<int[3]>);
static_assert(!vstd::is_bounded_array_v<int>);
static_assert(vstd::is_signed_v<int>);
static_assert(vstd::is_signed_v<double>);
static_assert(!vstd::is_signed_v<unsigned>);
static_assert(!vstd::is_signed_v<bool>);
static_assert(!vstd::is_signed_v<scoped_enum>);
static_assert(vstd::is_unsigned_v<unsigned>);
static_assert(vstd::is_unsigned_v<bool>);
static_assert(vstd::is_unsigned_v<char16_t>);
static_assert(!vstd::is_unsigned_v<int>);
static_assert(!vstd::is_unsigned_v<double>);
static_assert(!vstd::is_unsigned_v<int*>);
static_assert(vstd::is_signed_v<signed char> && vstd::is_unsigned_v<unsigned char>);

// Every standard has it in vstd.
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_scoped_enum<scoped_enum>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_scoped_enum<unscoped_enum>>);
static_assert(vstd::is_scoped_enum_v<scoped_enum>);
static_assert(vstd::is_scoped_enum_v<const scoped_bool>);
static_assert(!vstd::is_scoped_enum_v<unscoped_enum>);
static_assert(!vstd::is_scoped_enum_v<unscoped_u8>);
static_assert(!vstd::is_scoped_enum_v<int>);
static_assert(!vstd::is_scoped_enum_v<scoped_enum&>);
static_assert(!vstd::is_scoped_enum_v<void>);
static_assert(!vstd::is_scoped_enum_v<void()>);
static_assert(!vstd::is_scoped_enum_v<scoped_enum*>);
static_assert(vstd::is_scoped_enum_v<volatile scoped_u64>);

} // namespace

int main()
{
    // At run time, the traits are constants too.
    VLIBCPP_TEST(vstd::is_integral<int>::value);
    VLIBCPP_TEST(!vstd::is_integral<double>::value);
    VLIBCPP_TEST(vstd::is_integral_v<unsigned long>);
    VLIBCPP_TEST(vstd::is_class<agg> {});
    VLIBCPP_TEST(!vstd::is_class<agg*> {});
    VLIBCPP_TEST(vstd::is_function<void()>() == true);
    VLIBCPP_TEST(vstd::is_pointer<int*>::type::value);

    return vlibcpp_test::report_errors();
}
