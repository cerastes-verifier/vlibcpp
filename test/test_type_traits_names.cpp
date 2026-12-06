// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// Names every name that <vlibcpp/type_traits.hpp> provides in the current standard (each class template, its _v or _t,
// and each function), so that a name that is missing is a compile error.  The facilities that depend on the compiler
// are named under their VLIBCPP_HAS_* macros.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"

#include <cstddef>
#include <functional>
#include <type_traits>
#include <version>

// The deprecated traits and aligned_storage and aligned_union are named here on purpose.
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

namespace {

enum plain_enum
{
    plain_a
};

struct sample
{
    int m;
};

template <typename T, typename U, template <typename> typename TQual, template <typename> typename UQual>
using basic_common_reference_named = vstd::basic_common_reference<T, U, TQual, UQual>;

template <typename T>
using identity_qual = T;

// A bool trait on int: the class template, the variable template, and the type of the variable.
#define NAME_UNARY(NAME)                                                                                                    static_assert(std::is_same_v<decltype(vstd::NAME##_v<int>), const bool>);                                                static_assert(vstd::NAME<int>::value == vstd::NAME##_v<int>)

#define NAME_BINARY(NAME)                                                                                                   static_assert(std::is_same_v<decltype(vstd::NAME##_v<int, int>), const bool>);                                           static_assert(vstd::NAME<int, int>::value == vstd::NAME##_v<int, int>)

#define NAME_VALUE(NAME)                                                                                                    static_assert(std::is_same_v<decltype(vstd::NAME##_v<int>), const std::size_t>);                                         static_assert(vstd::NAME<int>::value == vstd::NAME##_v<int>)

#define NAME_TRANSFORM(NAME) static_assert(std::is_same_v<vstd::NAME##_t<int>, typename vstd::NAME<int>::type>)

// Helpers.
static_assert(vstd::integral_constant<int, 1>::value == 1);
static_assert(vstd::bool_constant<true>::value);
static_assert(vstd::true_type::value);
static_assert(!vstd::false_type::value);

NAME_UNARY(is_void);
NAME_UNARY(is_null_pointer);
NAME_UNARY(is_integral);
NAME_UNARY(is_floating_point);
NAME_UNARY(is_array);
NAME_UNARY(is_pointer);
NAME_UNARY(is_lvalue_reference);
NAME_UNARY(is_rvalue_reference);
NAME_UNARY(is_member_object_pointer);
NAME_UNARY(is_member_function_pointer);
NAME_UNARY(is_enum);
NAME_UNARY(is_union);
NAME_UNARY(is_class);
NAME_UNARY(is_function);
NAME_UNARY(is_reference);
NAME_UNARY(is_arithmetic);
NAME_UNARY(is_fundamental);
NAME_UNARY(is_object);
NAME_UNARY(is_scalar);
NAME_UNARY(is_compound);
NAME_UNARY(is_member_pointer);
NAME_UNARY(is_const);
NAME_UNARY(is_volatile);
NAME_UNARY(is_trivial);
NAME_UNARY(is_trivially_copyable);
NAME_UNARY(is_standard_layout);
NAME_UNARY(is_pod);
NAME_UNARY(is_empty);
NAME_UNARY(is_polymorphic);
NAME_UNARY(is_abstract);
NAME_UNARY(is_final);
NAME_UNARY(is_aggregate);
NAME_UNARY(is_signed);
NAME_UNARY(is_unsigned);
NAME_UNARY(is_bounded_array);
NAME_UNARY(is_unbounded_array);
NAME_UNARY(is_default_constructible);
NAME_UNARY(is_copy_constructible);
NAME_UNARY(is_move_constructible);
NAME_UNARY(is_copy_assignable);
NAME_UNARY(is_move_assignable);
NAME_UNARY(is_swappable);
NAME_UNARY(is_destructible);
NAME_UNARY(is_trivially_default_constructible);
NAME_UNARY(is_trivially_copy_constructible);
NAME_UNARY(is_trivially_move_constructible);
NAME_UNARY(is_trivially_copy_assignable);
NAME_UNARY(is_trivially_move_assignable);
NAME_UNARY(is_trivially_destructible);
NAME_UNARY(is_nothrow_default_constructible);
NAME_UNARY(is_nothrow_copy_constructible);
NAME_UNARY(is_nothrow_move_constructible);
NAME_UNARY(is_nothrow_copy_assignable);
NAME_UNARY(is_nothrow_move_assignable);
NAME_UNARY(is_nothrow_swappable);
NAME_UNARY(is_nothrow_destructible);
NAME_UNARY(has_virtual_destructor);
NAME_UNARY(has_unique_object_representations);

static_assert(std::is_same_v<decltype(vstd::is_scoped_enum_v<int>), const bool>);
static_assert(vstd::is_scoped_enum<int>::value == vstd::is_scoped_enum_v<int>);

NAME_BINARY(is_same);
NAME_BINARY(is_base_of);
NAME_BINARY(is_convertible);
NAME_BINARY(is_nothrow_convertible);
NAME_BINARY(is_assignable);
NAME_BINARY(is_trivially_assignable);
NAME_BINARY(is_nothrow_assignable);
NAME_BINARY(is_swappable_with);
NAME_BINARY(is_nothrow_swappable_with);

static_assert(std::is_same_v<decltype(vstd::is_constructible_v<int, int>), const bool>);
static_assert(vstd::is_constructible<int>::value == vstd::is_constructible_v<int>);
static_assert(std::is_same_v<decltype(vstd::is_trivially_constructible_v<int, int>), const bool>);
static_assert(vstd::is_trivially_constructible<int>::value == vstd::is_trivially_constructible_v<int>);
static_assert(std::is_same_v<decltype(vstd::is_nothrow_constructible_v<int, int>), const bool>);
static_assert(vstd::is_nothrow_constructible<int>::value == vstd::is_nothrow_constructible_v<int>);

NAME_VALUE(alignment_of);
NAME_VALUE(rank);
NAME_VALUE(extent);
static_assert(vstd::extent<int[2], 0U>::value == vstd::extent_v<int[2], 0U>);

NAME_TRANSFORM(remove_const);
NAME_TRANSFORM(remove_volatile);
NAME_TRANSFORM(remove_cv);
NAME_TRANSFORM(add_const);
NAME_TRANSFORM(add_volatile);
NAME_TRANSFORM(add_cv);
NAME_TRANSFORM(remove_reference);
NAME_TRANSFORM(add_lvalue_reference);
NAME_TRANSFORM(add_rvalue_reference);
NAME_TRANSFORM(remove_extent);
NAME_TRANSFORM(remove_all_extents);
NAME_TRANSFORM(remove_pointer);
NAME_TRANSFORM(add_pointer);
NAME_TRANSFORM(type_identity);
NAME_TRANSFORM(remove_cvref);
NAME_TRANSFORM(decay);
NAME_TRANSFORM(unwrap_reference);
NAME_TRANSFORM(unwrap_ref_decay);

// The other transformations.
static_assert(std::is_same_v<vstd::make_signed_t<unsigned>, vstd::make_signed<unsigned>::type>);
static_assert(std::is_same_v<vstd::make_unsigned_t<int>, vstd::make_unsigned<int>::type>);
static_assert(std::is_same_v<vstd::enable_if_t<true, int>, vstd::enable_if<true, int>::type>);
static_assert(std::is_same_v<vstd::conditional_t<true, int, long>, vstd::conditional<true, int, long>::type>);
static_assert(std::is_same_v<vstd::common_type_t<int, long>, vstd::common_type<int, long>::type>);
static_assert(std::is_same_v<vstd::common_reference_t<int&, int&>, vstd::common_reference<int&, int&>::type>);
static_assert(std::is_same_v<vstd::underlying_type_t<plain_enum>, vstd::underlying_type<plain_enum>::type>);
static_assert(std::is_same_v<vstd::invoke_result_t<void (*)()>, vstd::invoke_result<void (*)()>::type>);
static_assert(std::is_same_v<vstd::void_t<int>, void>);
static_assert(std::is_same_v<vstd::aligned_storage_t<4U>, vstd::aligned_storage<4U>::type>);
static_assert(std::is_same_v<vstd::aligned_storage_t<4U, 4U>, vstd::aligned_storage<4U, 4U>::type>);
static_assert(std::is_same_v<vstd::aligned_union_t<4U, int>, vstd::aligned_union<4U, int>::type>);
static_assert(vstd::aligned_union<4U, int>::alignment_value >= 1U);
static_assert(std::is_class_v<basic_common_reference_named<int, long, identity_qual, identity_qual>>);

// The relations on callables.
static_assert(vstd::is_invocable_v<void (*)()> == vstd::is_invocable<void (*)()>::value);
static_assert(vstd::is_invocable_r_v<void, void (*)()> == vstd::is_invocable_r<void, void (*)()>::value);
static_assert(vstd::is_nothrow_invocable_v<void (*)()> == vstd::is_nothrow_invocable<void (*)()>::value);
static_assert(vstd::is_nothrow_invocable_r_v<void, void (*)()> == vstd::is_nothrow_invocable_r<void, void (*)()>::value);

// The logical operations.
static_assert(vstd::conjunction_v<vstd::true_type> == vstd::conjunction<vstd::true_type>::value);
static_assert(vstd::disjunction_v<vstd::true_type> == vstd::disjunction<vstd::true_type>::value);
static_assert(vstd::negation_v<vstd::true_type> == vstd::negation<vstd::true_type>::value);

// The conditional facilities, under their macros.
#if VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE
NAME_BINARY(is_layout_compatible);
#endif

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF
NAME_BINARY(is_pointer_interconvertible_base_of);
#endif

#if VLIBCPP_HAS_IS_IMPLICIT_LIFETIME
NAME_UNARY(is_implicit_lifetime);
#endif

#if VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY
NAME_BINARY(reference_constructs_from_temporary);
NAME_BINARY(reference_converts_from_temporary);
#endif

#if VLIBCPP_HAS_IS_VIRTUAL_BASE_OF
NAME_BINARY(is_virtual_base_of);
#endif

// The functions.
constexpr bool (*is_constant_evaluated_pointer)() noexcept {&vstd::is_constant_evaluated};

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS
constexpr bool (*interconvertible_pointer)(int sample::*) noexcept {&vstd::is_pointer_interconvertible_with_class<sample, int>};
#endif

#if VLIBCPP_HAS_IS_CORRESPONDING_MEMBER
constexpr bool (*corresponding_pointer)(int sample::*, int sample::*) noexcept {
    &vstd::is_corresponding_member<sample, sample, int, int>};
#endif

} // namespace

int main()
{
    VLIBCPP_TEST(is_constant_evaluated_pointer != nullptr);
    VLIBCPP_TEST(!is_constant_evaluated_pointer());

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS
    VLIBCPP_TEST(interconvertible_pointer(&sample::m));
#endif

#if VLIBCPP_HAS_IS_CORRESPONDING_MEMBER
    VLIBCPP_TEST(corresponding_pointer(&sample::m, &sample::m));
#endif

    return vlibcpp_test::report_errors();
}
