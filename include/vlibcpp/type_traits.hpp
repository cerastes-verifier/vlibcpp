// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// <vlibcpp/type_traits.hpp>: the counterpart of <type_traits>, in namespace vstd: the traits of C++20, C++23 and C++26,
// every one of them available from C++20.  The traits are vstd's own class templates, not aliases of std's, and nothing
// here uses a std trait.
//
// How each trait is defined, for cerastes (the language L, or a compiler builtin B):
//   L: integral_constant and its aliases; the primary and composite categories except is_enum, is_union and is_class;
//      is_const, is_volatile, is_signed, is_unsigned, is_bounded_array, is_unbounded_array, is_scoped_enum;
//      alignment_of, rank, extent; is_same; the copy, move and default forms of is_constructible and is_assignable
//      (formulas over the general forms); is_swappable_with, is_swappable and their nothrow forms (the context of
//      [swappable.requirements]); is_invocable, is_invocable_r, their nothrow forms and invoke_result (INVOKE of
//      [func.require]); every transformation except underlying_type; the logical operations.
//   B: is_enum, is_union, is_class; is_trivial, is_trivially_copyable, is_standard_layout, is_pod, is_empty,
//      is_polymorphic, is_abstract, is_final, is_aggregate, has_virtual_destructor, has_unique_object_representations;
//      is_constructible, is_assignable, is_destructible and their trivially and nothrow forms; is_base_of,
//      is_convertible, is_nothrow_convertible; underlying_type; is_constant_evaluated; and, where the compiler has the
//      builtin (the VLIBCPP_HAS_* macros below), is_layout_compatible, is_pointer_interconvertible_base_of,
//      is_pointer_interconvertible_with_class, is_corresponding_member, is_implicit_lifetime,
//      reference_constructs_from_temporary, reference_converts_from_temporary, is_virtual_base_of and
//      is_within_lifetime.
// The integral types include __int128 where the compiler has it, and the floating-point types are float, double, long
// double and the extended floating-point types that C++23 declares (std::float16_t ...), not __float128 or _Float16.
// Not provided: the reflection traits, the relocation traits, result_of and is_literal_type.  constant_wrapper and cw
// are declared in <utility> by the C++26 draft, so they are not here.

#ifndef VLIBCPP_TYPE_TRAITS_HPP
#define VLIBCPP_TYPE_TRAITS_HPP

#include <vlibcpp/detail/config.hpp>
#include <vlibcpp/detail/contracts.hpp>

#include <cstddef>
#include <functional>
#include <utility>

// An implementation that predefines one of these macros (C++23) has the type, and declares it in <stdfloat>.  The macros
// decide, and not a test for the header's existence, which cerastes verify does not support.
#if defined(__STDCPP_FLOAT16_T__) || defined(__STDCPP_FLOAT32_T__) || defined(__STDCPP_FLOAT64_T__) || \
    defined(__STDCPP_FLOAT128_T__) || defined(__STDCPP_BFLOAT16_T__)
#  include <stdfloat>
#endif

// The builtins that every trait of group B needs.  A compiler without one of them cannot use this header.
#if !defined(__has_builtin)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs __has_builtin"
#endif
#if !__has_builtin(__is_enum)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_enum"
#endif
#if !__has_builtin(__is_union)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_union"
#endif
#if !__has_builtin(__is_class)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_class"
#endif
#if !__has_builtin(__is_trivial)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_trivial"
#endif
#if !__has_builtin(__is_trivially_copyable)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_trivially_copyable"
#endif
#if !__has_builtin(__is_standard_layout)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_standard_layout"
#endif
#if !__has_builtin(__is_pod)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_pod"
#endif
#if !__has_builtin(__is_empty)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_empty"
#endif
#if !__has_builtin(__is_polymorphic)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_polymorphic"
#endif
#if !__has_builtin(__is_abstract)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_abstract"
#endif
#if !__has_builtin(__is_final)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_final"
#endif
#if !__has_builtin(__is_aggregate)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_aggregate"
#endif
#if !__has_builtin(__has_virtual_destructor)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __has_virtual_destructor"
#endif
#if !__has_builtin(__has_unique_object_representations)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __has_unique_object_representations"
#endif
#if !__has_builtin(__is_constructible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_constructible"
#endif
#if !__has_builtin(__is_trivially_constructible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_trivially_constructible"
#endif
#if !__has_builtin(__is_nothrow_constructible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_nothrow_constructible"
#endif
#if !__has_builtin(__is_assignable)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_assignable"
#endif
#if !__has_builtin(__is_trivially_assignable)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_trivially_assignable"
#endif
#if !__has_builtin(__is_nothrow_assignable)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_nothrow_assignable"
#endif
#if !__has_builtin(__is_destructible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_destructible"
#endif
#if !__has_builtin(__is_trivially_destructible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_trivially_destructible"
#endif
#if !__has_builtin(__is_nothrow_destructible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_nothrow_destructible"
#endif
#if !__has_builtin(__is_base_of)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_base_of"
#endif
#if !__has_builtin(__is_convertible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_convertible"
#endif
#if !__has_builtin(__is_nothrow_convertible)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __is_nothrow_convertible"
#endif
#if !__has_builtin(__underlying_type)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __underlying_type"
#endif
#if !__has_builtin(__builtin_is_constant_evaluated)
#  error "vlibcpp: <vlibcpp/type_traits.hpp> needs the compiler builtin __builtin_is_constant_evaluated"
#endif

// The traits that only some compilers can define, each with a macro that is always defined, to 1 where the trait
// exists.  Every trait exists in every language mode from C++20, including those the standard adds in C++23
// (is_scoped_enum, is_implicit_lifetime, reference_constructs_from_temporary, reference_converts_from_temporary) and
// C++26 (is_virtual_base_of, is_within_lifetime): only the compiler's builtins decide.
#if __has_builtin(__is_layout_compatible)
#  define VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE 1
#else
#  define VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE 0
#endif

#if __has_builtin(__is_pointer_interconvertible_base_of)
#  define VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF 1
#else
#  define VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF 0
#endif

#if __has_builtin(__builtin_is_pointer_interconvertible_with_class)
#  define VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS 1
#else
#  define VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS 0
#endif

#if __has_builtin(__builtin_is_corresponding_member)
#  define VLIBCPP_HAS_IS_CORRESPONDING_MEMBER 1
#else
#  define VLIBCPP_HAS_IS_CORRESPONDING_MEMBER 0
#endif

#if __has_builtin(__builtin_is_implicit_lifetime)
#  define VLIBCPP_HAS_IS_IMPLICIT_LIFETIME 1
#else
#  define VLIBCPP_HAS_IS_IMPLICIT_LIFETIME 0
#endif

// Also used by is_invocable_r: INVOKE<R> is ill-formed if R is a reference that would bind to a temporary
// ([func.require], P2255, which libstdc++ applies in every mode), wherever the compiler has the builtins.
#if __has_builtin(__reference_constructs_from_temporary) && __has_builtin(__reference_converts_from_temporary)
#  define VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY 1
#else
#  define VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY 0
#endif

#if __has_builtin(__builtin_is_virtual_base_of)
#  define VLIBCPP_HAS_IS_VIRTUAL_BASE_OF 1
#else
#  define VLIBCPP_HAS_IS_VIRTUAL_BASE_OF 0
#endif

// EDG (cerastes's front end) has __builtin_is_within_lifetime, but its parameter is void* (a pointer to const is
// refused) and it is never a constant expression, so the trait is not defined there.
#if __has_builtin(__builtin_is_within_lifetime) && !defined(__EDG__)
#  define VLIBCPP_HAS_IS_WITHIN_LIFETIME 1
#else
#  define VLIBCPP_HAS_IS_WITHIN_LIFETIME 0
#endif

// [[deprecated]] where the standard deprecates a trait: since C++20 (is_pod), C++23 (aligned_storage, aligned_union)
// and C++26 (is_trivial).  No deprecated entity is named in this header, so these warn only in the user's code.
#define VLIBCPP_DETAIL_DEPRECATED_IN_CXX20(msg) [[deprecated(msg)]]

#if __cplusplus >= 202302L
#  define VLIBCPP_DETAIL_DEPRECATED_IN_CXX23(msg) [[deprecated(msg)]]
#else
#  define VLIBCPP_DETAIL_DEPRECATED_IN_CXX23(msg)
#endif

#if __cplusplus > 202302L
#  define VLIBCPP_DETAIL_DEPRECATED_IN_CXX26(msg) [[deprecated(msg)]]
#else
#  define VLIBCPP_DETAIL_DEPRECATED_IN_CXX26(msg)
#endif

namespace vstd {

template <typename T, T v>
struct integral_constant
{
    // Declared before the members: a contract names only the members declared before it.
    static constexpr T value {v};
    using value_type = T;
    using type = integral_constant;

    // No contract: cerastes does not let a contract name the result of a conversion function.
    constexpr operator value_type() const noexcept
    {
        return value;
    }

    constexpr value_type operator()() const noexcept
        CERASTES_ENSURES(r, detail::contract_equal<T, T>(r, value))
    {
        return value;
    }
};

template <bool B>
using bool_constant = integral_constant<bool, B>;

using true_type = bool_constant<true>;
using false_type = bool_constant<false>;

// The primitive transformations and relations that the rest is built from (all in the language).

template <typename T, typename U>
struct is_same : false_type
{
};

template <typename T>
struct is_same<T, T> : true_type
{
};

template <typename T, typename U>
inline constexpr bool is_same_v = is_same<T, U>::value;

template <typename T>
struct remove_const
{
    using type = T;
};

template <typename T>
struct remove_const<const T>
{
    using type = T;
};

template <typename T>
struct remove_volatile
{
    using type = T;
};

template <typename T>
struct remove_volatile<volatile T>
{
    using type = T;
};

template <typename T>
struct remove_cv
{
    using type = T;
};

template <typename T>
struct remove_cv<const T>
{
    using type = T;
};

template <typename T>
struct remove_cv<volatile T>
{
    using type = T;
};

template <typename T>
struct remove_cv<const volatile T>
{
    using type = T;
};

template <typename T>
using remove_const_t = typename remove_const<T>::type;

template <typename T>
using remove_volatile_t = typename remove_volatile<T>::type;

template <typename T>
using remove_cv_t = typename remove_cv<T>::type;

template <typename T>
struct add_const
{
    using type = const T;
};

template <typename T>
using add_const_t = typename add_const<T>::type;

template <typename T>
struct add_volatile
{
    using type = volatile T;
};

template <typename T>
using add_volatile_t = typename add_volatile<T>::type;

template <typename T>
struct add_cv
{
    using type = const volatile T;
};

template <typename T>
using add_cv_t = typename add_cv<T>::type;

template <typename T>
struct remove_reference
{
    using type = T;
};

template <typename T>
struct remove_reference<T&>
{
    using type = T;
};

template <typename T>
struct remove_reference<T&&>
{
    using type = T;
};

template <typename T>
using remove_reference_t = typename remove_reference<T>::type;

template <typename T>
struct remove_cvref
{
    using type = remove_cv_t<remove_reference_t<T>>;
};

template <typename T>
using remove_cvref_t = typename remove_cvref<T>::type;

template <typename...>
using void_t = void;

template <typename T>
struct type_identity
{
    using type = T;
};

template <typename T>
using type_identity_t = typename type_identity<T>::type;

template <bool B, typename T, typename F>
struct conditional
{
    using type = T;
};

template <typename T, typename F>
struct conditional<false, T, F>
{
    using type = F;
};

template <bool B, typename T, typename F>
using conditional_t = typename conditional<B, T, F>::type;

template <bool B, typename T = void>
struct enable_if
{
};

template <typename T>
struct enable_if<true, T>
{
    using type = T;
};

template <bool B, typename T = void>
using enable_if_t = typename enable_if<B, T>::type;

namespace detail {

// T& and T&& when T can be referenced (not void, not an abominable function type), else T.
template <typename T, typename = void>
struct add_lvalue_reference_impl
{
    using type = T;
};

template <typename T>
struct add_lvalue_reference_impl<T, void_t<T&>>
{
    using type = T&;
};

template <typename T, typename = void>
struct add_rvalue_reference_impl
{
    using type = T;
};

template <typename T>
struct add_rvalue_reference_impl<T, void_t<T&&>>
{
    using type = T&&;
};

} // namespace detail

template <typename T>
struct add_lvalue_reference
{
    using type = typename detail::add_lvalue_reference_impl<T>::type;
};

template <typename T>
struct add_rvalue_reference
{
    using type = typename detail::add_rvalue_reference_impl<T>::type;
};

template <typename T>
using add_lvalue_reference_t = typename add_lvalue_reference<T>::type;

template <typename T>
using add_rvalue_reference_t = typename add_rvalue_reference<T>::type;

namespace detail {

// Declared, never defined: for unevaluated operands only.  Clang warns that a volatile void result is deprecated;
// cerastes's front end defines __clang__ but is kept from the Clang pragma, as array.hpp keeps it from the GCC one.
#if defined(__clang__) && !defined(__CERASTES__)
#  pragma clang diagnostic push
#  pragma clang diagnostic ignored "-Wdeprecated-volatile"
#endif
template <typename T>
add_rvalue_reference_t<T> declval() noexcept;
#if defined(__clang__) && !defined(__CERASTES__)
#  pragma clang diagnostic pop
#endif

} // namespace detail

// Primary type categories.  The categories of the types are defined in the language, except for the enumerations,
// the unions and the classes (builtins).

template <typename T>
struct is_void : bool_constant<is_same_v<remove_cv_t<T>, void>>
{
};

template <typename T>
inline constexpr bool is_void_v = is_void<T>::value;

template <typename T>
struct is_null_pointer : bool_constant<is_same_v<remove_cv_t<T>, std::nullptr_t>>
{
};

template <typename T>
inline constexpr bool is_null_pointer_v = is_null_pointer<T>::value;

namespace detail {

template <typename T>
struct is_integral_impl : false_type
{
};

template <>
struct is_integral_impl<bool> : true_type
{
};

template <>
struct is_integral_impl<char> : true_type
{
};

template <>
struct is_integral_impl<signed char> : true_type
{
};

template <>
struct is_integral_impl<unsigned char> : true_type
{
};

template <>
struct is_integral_impl<wchar_t> : true_type
{
};

template <>
struct is_integral_impl<char16_t> : true_type
{
};

template <>
struct is_integral_impl<char32_t> : true_type
{
};

template <>
struct is_integral_impl<short> : true_type
{
};

template <>
struct is_integral_impl<unsigned short> : true_type
{
};

template <>
struct is_integral_impl<int> : true_type
{
};

template <>
struct is_integral_impl<unsigned int> : true_type
{
};

template <>
struct is_integral_impl<long> : true_type
{
};

template <>
struct is_integral_impl<unsigned long> : true_type
{
};

template <>
struct is_integral_impl<long long> : true_type
{
};

template <>
struct is_integral_impl<unsigned long long> : true_type
{
};

#if defined(__cpp_char8_t)
template <>
struct is_integral_impl<char8_t> : true_type
{
};

#endif

#if defined(__SIZEOF_INT128__)
__extension__ typedef __int128 int128_type;
__extension__ typedef unsigned __int128 uint128_type;
template <>
struct is_integral_impl<int128_type> : true_type
{
};

template <>
struct is_integral_impl<uint128_type> : true_type
{
};

#endif

template <typename T>
struct is_floating_point_impl : false_type
{
};

template <>
struct is_floating_point_impl<float> : true_type
{
};

template <>
struct is_floating_point_impl<double> : true_type
{
};

template <>
struct is_floating_point_impl<long double> : true_type
{
};

#if defined(__STDCPP_FLOAT16_T__)
template <>
struct is_floating_point_impl<std::float16_t> : true_type
{
};

#endif
#if defined(__STDCPP_FLOAT32_T__)
template <>
struct is_floating_point_impl<std::float32_t> : true_type
{
};

#endif
#if defined(__STDCPP_FLOAT64_T__)
template <>
struct is_floating_point_impl<std::float64_t> : true_type
{
};

#endif
#if defined(__STDCPP_FLOAT128_T__)
template <>
struct is_floating_point_impl<std::float128_t> : true_type
{
};

#endif
#if defined(__STDCPP_BFLOAT16_T__)
template <>
struct is_floating_point_impl<std::bfloat16_t> : true_type
{
};

#endif

} // namespace detail

template <typename T>
struct is_integral : bool_constant<detail::is_integral_impl<remove_cv_t<T>>::value>
{
};

template <typename T>
inline constexpr bool is_integral_v = is_integral<T>::value;

template <typename T>
struct is_floating_point : bool_constant<detail::is_floating_point_impl<remove_cv_t<T>>::value>
{
};

template <typename T>
inline constexpr bool is_floating_point_v = is_floating_point<T>::value;

template <typename T>
struct is_array : false_type
{
};

template <typename T>
struct is_array<T[]> : true_type
{
};

template <typename T, std::size_t N>
struct is_array<T[N]> : true_type
{
};

template <typename T>
inline constexpr bool is_array_v = is_array<T>::value;

template <typename T>
struct is_bounded_array : false_type
{
};

template <typename T, std::size_t N>
struct is_bounded_array<T[N]> : true_type
{
};

template <typename T>
inline constexpr bool is_bounded_array_v = is_bounded_array<T>::value;

template <typename T>
struct is_unbounded_array : false_type
{
};

template <typename T>
struct is_unbounded_array<T[]> : true_type
{
};

template <typename T>
inline constexpr bool is_unbounded_array_v = is_unbounded_array<T>::value;

namespace detail {

template <typename T>
struct is_pointer_impl : false_type
{
};

template <typename T>
struct is_pointer_impl<T*> : true_type
{
};

} // namespace detail

template <typename T>
struct is_pointer : bool_constant<detail::is_pointer_impl<remove_cv_t<T>>::value>
{
};

template <typename T>
inline constexpr bool is_pointer_v = is_pointer<T>::value;

template <typename T>
struct is_lvalue_reference : false_type
{
};

template <typename T>
struct is_lvalue_reference<T&> : true_type
{
};

template <typename T>
inline constexpr bool is_lvalue_reference_v = is_lvalue_reference<T>::value;

template <typename T>
struct is_rvalue_reference : false_type
{
};

template <typename T>
struct is_rvalue_reference<T&&> : true_type
{
};

template <typename T>
inline constexpr bool is_rvalue_reference_v = is_rvalue_reference<T>::value;

template <typename T>
struct is_const : false_type
{
};

template <typename T>
struct is_const<const T> : true_type
{
};

template <typename T>
inline constexpr bool is_const_v = is_const<T>::value;

template <typename T>
struct is_volatile : false_type
{
};

template <typename T>
struct is_volatile<volatile T> : true_type
{
};

template <typename T>
inline constexpr bool is_volatile_v = is_volatile<T>::value;

template <typename T>
struct is_reference : bool_constant<is_lvalue_reference_v<T> || is_rvalue_reference_v<T>>
{
};

template <typename T>
inline constexpr bool is_reference_v = is_reference<T>::value;

template <typename T>
struct is_function : bool_constant<!is_const_v<const T> && !is_reference_v<T>>
{
};

template <typename T>
inline constexpr bool is_function_v = is_function<T>::value;

namespace detail {

template <typename T>
struct is_member_pointer_impl : false_type
{
};

template <typename T, typename U>
struct is_member_pointer_impl<T U::*> : true_type
{
};

template <typename T>
struct is_member_function_pointer_impl : false_type
{
};

template <typename T, typename U>
struct is_member_function_pointer_impl<T U::*> : bool_constant<is_function_v<T>>
{
};

} // namespace detail

template <typename T>
struct is_member_pointer : bool_constant<detail::is_member_pointer_impl<remove_cv_t<T>>::value>
{
};

template <typename T>
inline constexpr bool is_member_pointer_v = is_member_pointer<T>::value;

template <typename T>
struct is_member_function_pointer : bool_constant<detail::is_member_function_pointer_impl<remove_cv_t<T>>::value>
{
};

template <typename T>
inline constexpr bool is_member_function_pointer_v = is_member_function_pointer<T>::value;

template <typename T>
struct is_member_object_pointer : bool_constant<is_member_pointer_v<T> && !is_member_function_pointer_v<T>>
{
};

template <typename T>
inline constexpr bool is_member_object_pointer_v = is_member_object_pointer<T>::value;

template <typename T>
struct is_enum : bool_constant<__is_enum(T)>
{
};

template <typename T>
inline constexpr bool is_enum_v = is_enum<T>::value;

template <typename T>
struct is_union : bool_constant<__is_union(T)>
{
};

template <typename T>
inline constexpr bool is_union_v = is_union<T>::value;

template <typename T>
struct is_class : bool_constant<__is_class(T)>
{
};

template <typename T>
inline constexpr bool is_class_v = is_class<T>::value;

template <typename T>
struct is_arithmetic : bool_constant<is_integral_v<T> || is_floating_point_v<T>>
{
};

template <typename T>
inline constexpr bool is_arithmetic_v = is_arithmetic<T>::value;

template <typename T>
struct is_fundamental : bool_constant<is_arithmetic_v<T> || is_void_v<T> || is_null_pointer_v<T>>
{
};

template <typename T>
inline constexpr bool is_fundamental_v = is_fundamental<T>::value;

template <typename T>
struct is_scalar : bool_constant<is_arithmetic_v<T> || is_enum_v<T> || is_pointer_v<T> || is_member_pointer_v<T> ||
                                 is_null_pointer_v<T>>
{
};

template <typename T>
inline constexpr bool is_scalar_v = is_scalar<T>::value;

template <typename T>
struct is_object : bool_constant<!is_function_v<T> && !is_reference_v<T> && !is_void_v<T>>
{
};

template <typename T>
inline constexpr bool is_object_v = is_object<T>::value;

template <typename T>
struct is_compound : bool_constant<!is_fundamental_v<T>>
{
};

template <typename T>
inline constexpr bool is_compound_v = is_compound<T>::value;

// Type properties.  is_signed and is_unsigned are the standard's formulas, over the arithmetic types; the properties
// of a class definition, and constructibility, assignability and destructibility, are builtins; the copy, move and
// default forms are formulas over the general ones.

namespace detail {

template <typename T, bool = is_arithmetic_v<T>>
struct is_signed_impl : false_type
{
};

template <typename T>
struct is_signed_impl<T, true> : bool_constant<static_cast<T>(-1) < static_cast<T>(0)>
{
};

template <typename T, bool = is_arithmetic_v<T>>
struct is_unsigned_impl : false_type
{
};

template <typename T>
struct is_unsigned_impl<T, true> : bool_constant<static_cast<T>(0) < static_cast<T>(-1)>
{
};

} // namespace detail

template <typename T>
struct is_signed : bool_constant<detail::is_signed_impl<T>::value>
{
};

template <typename T>
inline constexpr bool is_signed_v = is_signed<T>::value;

template <typename T>
struct is_unsigned : bool_constant<detail::is_unsigned_impl<T>::value>
{
};

template <typename T>
inline constexpr bool is_unsigned_v = is_unsigned<T>::value;

template <typename T>
struct VLIBCPP_DETAIL_DEPRECATED_IN_CXX26("vstd::is_trivial is deprecated in C++26") is_trivial
    : bool_constant<__is_trivial(T)>
{
};

template <typename T>
VLIBCPP_DETAIL_DEPRECATED_IN_CXX26("vstd::is_trivial_v is deprecated in C++26")
inline constexpr bool is_trivial_v = __is_trivial(T);

template <typename T>
struct VLIBCPP_DETAIL_DEPRECATED_IN_CXX20("vstd::is_pod is deprecated in C++20") is_pod : bool_constant<__is_pod(T)>
{
};

template <typename T>
VLIBCPP_DETAIL_DEPRECATED_IN_CXX20("vstd::is_pod_v is deprecated in C++20")
inline constexpr bool is_pod_v = __is_pod(T);

template <typename T>
struct is_trivially_copyable : bool_constant<__is_trivially_copyable(T)>
{
};

template <typename T>
inline constexpr bool is_trivially_copyable_v = is_trivially_copyable<T>::value;

template <typename T>
struct is_standard_layout : bool_constant<__is_standard_layout(T)>
{
};

template <typename T>
inline constexpr bool is_standard_layout_v = is_standard_layout<T>::value;

template <typename T>
struct has_unique_object_representations : bool_constant<__has_unique_object_representations(T)>
{
};

template <typename T>
inline constexpr bool has_unique_object_representations_v = has_unique_object_representations<T>::value;

template <typename T>
struct is_empty : bool_constant<__is_empty(T)>
{
};

template <typename T>
inline constexpr bool is_empty_v = is_empty<T>::value;

template <typename T>
struct is_polymorphic : bool_constant<__is_polymorphic(T)>
{
};

template <typename T>
inline constexpr bool is_polymorphic_v = is_polymorphic<T>::value;

template <typename T>
struct is_abstract : bool_constant<__is_abstract(T)>
{
};

template <typename T>
inline constexpr bool is_abstract_v = is_abstract<T>::value;

template <typename T>
struct is_final : bool_constant<__is_final(T)>
{
};

template <typename T>
inline constexpr bool is_final_v = is_final<T>::value;

template <typename T>
struct is_aggregate : bool_constant<__is_aggregate(T)>
{
};

template <typename T>
inline constexpr bool is_aggregate_v = is_aggregate<T>::value;

template <typename T>
struct has_virtual_destructor : bool_constant<__has_virtual_destructor(T)>
{
};

template <typename T>
inline constexpr bool has_virtual_destructor_v = has_virtual_destructor<T>::value;

template <typename T, typename... Args>
struct is_constructible : bool_constant<__is_constructible(T, Args...)>
{
};

template <typename T, typename... Args>
inline constexpr bool is_constructible_v = is_constructible<T, Args...>::value;

template <typename T, typename... Args>
struct is_trivially_constructible : bool_constant<__is_trivially_constructible(T, Args...)>
{
};

template <typename T, typename... Args>
inline constexpr bool is_trivially_constructible_v = is_trivially_constructible<T, Args...>::value;

template <typename T, typename... Args>
struct is_nothrow_constructible : bool_constant<__is_nothrow_constructible(T, Args...)>
{
};

template <typename T, typename... Args>
inline constexpr bool is_nothrow_constructible_v = is_nothrow_constructible<T, Args...>::value;

template <typename T, typename U>
struct is_assignable : bool_constant<__is_assignable(T, U)>
{
};

template <typename T, typename U>
inline constexpr bool is_assignable_v = is_assignable<T, U>::value;

template <typename T, typename U>
struct is_trivially_assignable : bool_constant<__is_trivially_assignable(T, U)>
{
};

template <typename T, typename U>
inline constexpr bool is_trivially_assignable_v = is_trivially_assignable<T, U>::value;

template <typename T, typename U>
struct is_nothrow_assignable : bool_constant<__is_nothrow_assignable(T, U)>
{
};

template <typename T, typename U>
inline constexpr bool is_nothrow_assignable_v = is_nothrow_assignable<T, U>::value;

template <typename T>
struct is_destructible : bool_constant<__is_destructible(T)>
{
};

template <typename T>
inline constexpr bool is_destructible_v = is_destructible<T>::value;

template <typename T>
struct is_trivially_destructible : bool_constant<__is_trivially_destructible(T)>
{
};

template <typename T>
inline constexpr bool is_trivially_destructible_v = is_trivially_destructible<T>::value;

template <typename T>
struct is_nothrow_destructible : bool_constant<__is_nothrow_destructible(T)>
{
};

template <typename T>
inline constexpr bool is_nothrow_destructible_v = is_nothrow_destructible<T>::value;

template <typename T>
struct is_default_constructible : bool_constant<is_constructible_v<T>>
{
};

template <typename T>
inline constexpr bool is_default_constructible_v = is_default_constructible<T>::value;

template <typename T>
struct is_copy_constructible : bool_constant<is_constructible_v<T, add_lvalue_reference_t<const T>>>
{
};

template <typename T>
inline constexpr bool is_copy_constructible_v = is_copy_constructible<T>::value;

template <typename T>
struct is_move_constructible : bool_constant<is_constructible_v<T, add_rvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_move_constructible_v = is_move_constructible<T>::value;

template <typename T>
struct is_trivially_default_constructible : bool_constant<is_trivially_constructible_v<T>>
{
};

template <typename T>
inline constexpr bool is_trivially_default_constructible_v = is_trivially_default_constructible<T>::value;

template <typename T>
struct is_trivially_copy_constructible : bool_constant<is_trivially_constructible_v<T, add_lvalue_reference_t<const T>>>
{
};

template <typename T>
inline constexpr bool is_trivially_copy_constructible_v = is_trivially_copy_constructible<T>::value;

template <typename T>
struct is_trivially_move_constructible : bool_constant<is_trivially_constructible_v<T, add_rvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_trivially_move_constructible_v = is_trivially_move_constructible<T>::value;

template <typename T>
struct is_nothrow_default_constructible : bool_constant<is_nothrow_constructible_v<T>>
{
};

template <typename T>
inline constexpr bool is_nothrow_default_constructible_v = is_nothrow_default_constructible<T>::value;

template <typename T>
struct is_nothrow_copy_constructible : bool_constant<is_nothrow_constructible_v<T, add_lvalue_reference_t<const T>>>
{
};

template <typename T>
inline constexpr bool is_nothrow_copy_constructible_v = is_nothrow_copy_constructible<T>::value;

template <typename T>
struct is_nothrow_move_constructible : bool_constant<is_nothrow_constructible_v<T, add_rvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_nothrow_move_constructible_v = is_nothrow_move_constructible<T>::value;

template <typename T>
struct is_copy_assignable : bool_constant<is_assignable_v<add_lvalue_reference_t<T>, add_lvalue_reference_t<const T>>>
{
};

template <typename T>
inline constexpr bool is_copy_assignable_v = is_copy_assignable<T>::value;

template <typename T>
struct is_move_assignable : bool_constant<is_assignable_v<add_lvalue_reference_t<T>, add_rvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_move_assignable_v = is_move_assignable<T>::value;

template <typename T>
struct is_trivially_copy_assignable
    : bool_constant<is_trivially_assignable_v<add_lvalue_reference_t<T>, add_lvalue_reference_t<const T>>>
{
};

template <typename T>
inline constexpr bool is_trivially_copy_assignable_v = is_trivially_copy_assignable<T>::value;

template <typename T>
struct is_trivially_move_assignable
    : bool_constant<is_trivially_assignable_v<add_lvalue_reference_t<T>, add_rvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_trivially_move_assignable_v = is_trivially_move_assignable<T>::value;

template <typename T>
struct is_nothrow_copy_assignable
    : bool_constant<is_nothrow_assignable_v<add_lvalue_reference_t<T>, add_lvalue_reference_t<const T>>>
{
};

template <typename T>
inline constexpr bool is_nothrow_copy_assignable_v = is_nothrow_copy_assignable<T>::value;

template <typename T>
struct is_nothrow_move_assignable
    : bool_constant<is_nothrow_assignable_v<add_lvalue_reference_t<T>, add_rvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_nothrow_move_assignable_v = is_nothrow_move_assignable<T>::value;

namespace detail {
namespace swap_context {

// The context of [swappable.requirements]: an unqualified swap with std::swap visible.  This namespace declares no
// other swap, so a swap in vstd (the one of vstd::array) is found by argument-dependent lookup only.
using std::swap;

template <typename T, typename U>
auto call(int) noexcept(noexcept(swap(declval<T>(), declval<U>())))
    -> decltype(static_cast<void>(swap(declval<T>(), declval<U>())));

} // namespace swap_context

template <typename T, typename U, typename = void>
struct is_swappable_with_impl : false_type
{
    static constexpr bool nothrow = false;
};

template <typename T, typename U>
struct is_swappable_with_impl<T, U,
                              void_t<decltype(swap_context::call<T, U>(0)), decltype(swap_context::call<U, T>(0))>>
    : true_type
{
    static constexpr bool nothrow = noexcept(swap_context::call<T, U>(0)) && noexcept(swap_context::call<U, T>(0));
};

} // namespace detail

template <typename T, typename U>
struct is_swappable_with : bool_constant<detail::is_swappable_with_impl<T, U>::value>
{
};

template <typename T, typename U>
inline constexpr bool is_swappable_with_v = is_swappable_with<T, U>::value;

template <typename T>
struct is_swappable : bool_constant<is_swappable_with_v<add_lvalue_reference_t<T>, add_lvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_swappable_v = is_swappable<T>::value;

template <typename T, typename U>
struct is_nothrow_swappable_with : bool_constant<detail::is_swappable_with_impl<T, U>::nothrow>
{
};

template <typename T, typename U>
inline constexpr bool is_nothrow_swappable_with_v = is_nothrow_swappable_with<T, U>::value;

template <typename T>
struct is_nothrow_swappable
    : bool_constant<is_nothrow_swappable_with_v<add_lvalue_reference_t<T>, add_lvalue_reference_t<T>>>
{
};

template <typename T>
inline constexpr bool is_nothrow_swappable_v = is_nothrow_swappable<T>::value;

#if VLIBCPP_HAS_IS_IMPLICIT_LIFETIME
template <typename T>
struct is_implicit_lifetime : bool_constant<__builtin_is_implicit_lifetime(T)>
{
};

template <typename T>
inline constexpr bool is_implicit_lifetime_v = is_implicit_lifetime<T>::value;

#endif

#if VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY
template <typename T, typename U>
struct reference_constructs_from_temporary : bool_constant<__reference_constructs_from_temporary(T, U)>
{
};

template <typename T, typename U>
inline constexpr bool reference_constructs_from_temporary_v = reference_constructs_from_temporary<T, U>::value;

template <typename T, typename U>
struct reference_converts_from_temporary : bool_constant<__reference_converts_from_temporary(T, U)>
{
};

template <typename T, typename U>
inline constexpr bool reference_converts_from_temporary_v = reference_converts_from_temporary<T, U>::value;

#endif

template <typename T>
struct alignment_of : integral_constant<std::size_t, alignof(T)>
{
};

template <typename T>
inline constexpr std::size_t alignment_of_v = alignment_of<T>::value;

template <typename T>
struct rank : integral_constant<std::size_t, 0U>
{
};

template <typename T>
struct rank<T[]> : integral_constant<std::size_t, rank<T>::value + 1U>
{
};

template <typename T, std::size_t N>
struct rank<T[N]> : integral_constant<std::size_t, rank<T>::value + 1U>
{
};

template <typename T>
inline constexpr std::size_t rank_v = rank<T>::value;

template <typename T, unsigned I = 0U>
struct extent : integral_constant<std::size_t, 0U>
{
};

template <typename T>
struct extent<T[], 0U> : integral_constant<std::size_t, 0U>
{
};

template <typename T, unsigned I>
struct extent<T[], I> : extent<T, I - 1U>
{
};

template <typename T, std::size_t N>
struct extent<T[N], 0U> : integral_constant<std::size_t, N>
{
};

template <typename T, std::size_t N, unsigned I>
struct extent<T[N], I> : extent<T, I - 1U>
{
};

template <typename T, unsigned I = 0U>
inline constexpr std::size_t extent_v = extent<T, I>::value;

namespace detail {

template <typename T, bool = is_enum_v<T>>
struct is_scoped_enum_impl : false_type
{
};

template <typename T>
struct is_scoped_enum_impl<T, true> : bool_constant<!__is_convertible(T, __underlying_type(T))>
{
};

} // namespace detail

template <typename T>
struct is_scoped_enum : bool_constant<detail::is_scoped_enum_impl<T>::value>
{
};

template <typename T>
inline constexpr bool is_scoped_enum_v = is_scoped_enum<T>::value;

template <typename Base, typename Derived>
struct is_base_of : bool_constant<__is_base_of(Base, Derived)>
{
};

template <typename Base, typename Derived>
inline constexpr bool is_base_of_v = is_base_of<Base, Derived>::value;

template <typename From, typename To>
struct is_convertible : bool_constant<__is_convertible(From, To)>
{
};

template <typename From, typename To>
inline constexpr bool is_convertible_v = is_convertible<From, To>::value;

template <typename From, typename To>
struct is_nothrow_convertible : bool_constant<__is_nothrow_convertible(From, To)>
{
};

template <typename From, typename To>
inline constexpr bool is_nothrow_convertible_v = is_nothrow_convertible<From, To>::value;

#if VLIBCPP_HAS_IS_VIRTUAL_BASE_OF
template <typename Base, typename Derived>
struct is_virtual_base_of : bool_constant<__builtin_is_virtual_base_of(Base, Derived)>
{
};

template <typename Base, typename Derived>
inline constexpr bool is_virtual_base_of_v = is_virtual_base_of<Base, Derived>::value;

#endif

#if VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE
template <typename T, typename U>
struct is_layout_compatible : bool_constant<__is_layout_compatible(T, U)>
{
};

template <typename T, typename U>
inline constexpr bool is_layout_compatible_v = is_layout_compatible<T, U>::value;

#endif

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF
template <typename Base, typename Derived>
struct is_pointer_interconvertible_base_of : bool_constant<__is_pointer_interconvertible_base_of(Base, Derived)>
{
};

template <typename Base, typename Derived>
inline constexpr bool is_pointer_interconvertible_base_of_v = is_pointer_interconvertible_base_of<Base, Derived>::value;

#endif

// Invocation: INVOKE of [func.require] (language).  invoke_kind says which of the seven forms the arguments select:
// 0 f(args...), 1 (t1.*f)(args...), 2 (t1.get().*f)(args...), 3 ((*t1).*f)(args...), and 4, 5, 6 the same three for a
// pointer to a data member.
namespace detail {

template <typename T>
struct is_reference_wrapper : false_type
{
};

template <typename T>
struct is_reference_wrapper<std::reference_wrapper<T>> : true_type
{
};

template <int K>
struct invoke_tag
{
};

template <typename F, typename... Args>
inline constexpr int invoke_kind = 0;

template <typename M, typename C, typename T1, typename... Rest>
inline constexpr int invoke_kind<M C::*, T1, Rest...> =
    (is_function_v<M> ? 0 : 3) +
    (__is_base_of(C, remove_reference_t<T1>) ? 1 : is_reference_wrapper<remove_cvref_t<T1>>::value ? 2 : 3);

template <typename F, typename... A>
auto invoke_call(invoke_tag<0>, F&& f, A&&... a) noexcept(noexcept(static_cast<F&&>(f)(static_cast<A&&>(a)...)))
    -> decltype(static_cast<F&&>(f)(static_cast<A&&>(a)...));

template <typename F, typename T1, typename... A>
auto invoke_call(invoke_tag<1>, F&& f, T1&& t1, A&&... a)
    noexcept(noexcept((static_cast<T1&&>(t1).*f)(static_cast<A&&>(a)...)))
    -> decltype((static_cast<T1&&>(t1).*f)(static_cast<A&&>(a)...));

template <typename F, typename T1, typename... A>
auto invoke_call(invoke_tag<2>, F&& f, T1&& t1, A&&... a)
    noexcept(noexcept((t1.get().*f)(static_cast<A&&>(a)...)))
    -> decltype((t1.get().*f)(static_cast<A&&>(a)...));

template <typename F, typename T1, typename... A>
auto invoke_call(invoke_tag<3>, F&& f, T1&& t1, A&&... a)
    noexcept(noexcept(((*t1).*f)(static_cast<A&&>(a)...)))
    -> decltype(((*t1).*f)(static_cast<A&&>(a)...));

template <typename F, typename T1>
auto invoke_call(invoke_tag<4>, F&& f, T1&& t1) noexcept(noexcept(static_cast<T1&&>(t1).*f))
    -> decltype(static_cast<T1&&>(t1).*f);

template <typename F, typename T1>
auto invoke_call(invoke_tag<5>, F&& f, T1&& t1) noexcept(noexcept(t1.get().*f)) -> decltype(t1.get().*f);

template <typename F, typename T1>
auto invoke_call(invoke_tag<6>, F&& f, T1&& t1) noexcept(noexcept((*t1).*f)) -> decltype((*t1).*f);

template <typename Void, typename F, typename... A>
struct invoke_impl
{
    static constexpr bool valid = false;
    static constexpr bool nothrow = false;
};

template <typename F, typename... A>
struct invoke_impl<void_t<decltype(detail::invoke_call(invoke_tag<invoke_kind<remove_cvref_t<F>, A...>> {},
                                                        declval<F>(), declval<A>()...))>,
                   F, A...>
{
    using type = decltype(detail::invoke_call(invoke_tag<invoke_kind<remove_cvref_t<F>, A...>> {}, declval<F>(),
                                             declval<A>()...));
    static constexpr bool valid = true;
    static constexpr bool nothrow = noexcept(detail::invoke_call(invoke_tag<invoke_kind<remove_cvref_t<F>, A...>> {},
                                                                 declval<F>(), declval<A>()...));
};

template <typename F, typename... A>
using invoke_info = invoke_impl<void, F, A...>;

template <typename Void, typename F, typename... A>
struct invoke_result_impl
{
};

template <typename F, typename... A>
struct invoke_result_impl<void_t<typename invoke_info<F, A...>::type>, F, A...>
{
    using type = typename invoke_info<F, A...>::type;
};

// INVOKE<R>: the result converts to R implicitly (any result when R is cv void), and a reference R does not bind to
// a temporary ([func.require], P2255).
template <typename R, typename T>
inline constexpr bool invoke_r_convertible =
    is_void_v<R> ||
#if VLIBCPP_HAS_REFERENCE_FROM_TEMPORARY
    (__is_convertible(T, R) && !__reference_converts_from_temporary(R, T));
#else
    __is_convertible(T, R);
#endif

template <typename R, typename T>
inline constexpr bool invoke_r_nothrow_convertible = is_void_v<R> || __is_nothrow_convertible(T, R);

template <typename R, typename Void, typename F, typename... A>
struct invoke_r_impl : false_type
{
    static constexpr bool nothrow = false;
};

template <typename R, typename F, typename... A>
struct invoke_r_impl<R, void_t<typename invoke_info<F, A...>::type>, F, A...>
    : bool_constant<invoke_r_convertible<R, typename invoke_info<F, A...>::type>>
{
    static constexpr bool nothrow = invoke_r_convertible<R, typename invoke_info<F, A...>::type> &&
                                    invoke_info<F, A...>::nothrow &&
                                    invoke_r_nothrow_convertible<R, typename invoke_info<F, A...>::type>;
};

} // namespace detail

template <typename F, typename... ArgTypes>
struct invoke_result : detail::invoke_result_impl<void, F, ArgTypes...>
{
};

template <typename F, typename... ArgTypes>
using invoke_result_t = typename invoke_result<F, ArgTypes...>::type;

template <typename Fn, typename... ArgTypes>
struct is_invocable : bool_constant<detail::invoke_info<Fn, ArgTypes...>::valid>
{
};

template <typename Fn, typename... ArgTypes>
inline constexpr bool is_invocable_v = is_invocable<Fn, ArgTypes...>::value;

template <typename R, typename Fn, typename... ArgTypes>
struct is_invocable_r : bool_constant<detail::invoke_r_impl<R, void, Fn, ArgTypes...>::value>
{
};

template <typename R, typename Fn, typename... ArgTypes>
inline constexpr bool is_invocable_r_v = is_invocable_r<R, Fn, ArgTypes...>::value;

template <typename Fn, typename... ArgTypes>
struct is_nothrow_invocable : bool_constant<detail::invoke_info<Fn, ArgTypes...>::nothrow>
{
};

template <typename Fn, typename... ArgTypes>
inline constexpr bool is_nothrow_invocable_v = is_nothrow_invocable<Fn, ArgTypes...>::value;

template <typename R, typename Fn, typename... ArgTypes>
struct is_nothrow_invocable_r : bool_constant<detail::invoke_r_impl<R, void, Fn, ArgTypes...>::nothrow>
{
};

template <typename R, typename Fn, typename... ArgTypes>
inline constexpr bool is_nothrow_invocable_r_v = is_nothrow_invocable_r<R, Fn, ArgTypes...>::value;

// Transformations of pointers, extents and cv-qualifiers (language), and underlying_type (builtin).

template <typename T>
struct remove_extent
{
    using type = T;
};

template <typename T>
struct remove_extent<T[]>
{
    using type = T;
};

template <typename T, std::size_t N>
struct remove_extent<T[N]>
{
    using type = T;
};

template <typename T>
struct remove_all_extents
{
    using type = T;
};

template <typename T>
struct remove_all_extents<T[]>
{
    using type = typename remove_all_extents<T>::type;
};

template <typename T, std::size_t N>
struct remove_all_extents<T[N]>
{
    using type = typename remove_all_extents<T>::type;
};

template <typename T>
struct remove_pointer
{
    using type = T;
};

template <typename T>
struct remove_pointer<T*>
{
    using type = T;
};

template <typename T>
struct remove_pointer<T* const>
{
    using type = T;
};

template <typename T>
struct remove_pointer<T* volatile>
{
    using type = T;
};

template <typename T>
struct remove_pointer<T* const volatile>
{
    using type = T;
};

template <typename T>
using remove_extent_t = typename remove_extent<T>::type;

template <typename T>
using remove_all_extents_t = typename remove_all_extents<T>::type;

template <typename T>
using remove_pointer_t = typename remove_pointer<T>::type;

namespace detail {

template <typename T, typename = void>
struct add_pointer_impl
{
    using type = T;
};

template <typename T>
struct add_pointer_impl<T, void_t<remove_reference_t<T>*>>
{
    using type = remove_reference_t<T>*;
};

} // namespace detail

template <typename T>
struct add_pointer
{
    using type = typename detail::add_pointer_impl<T>::type;
};

template <typename T>
using add_pointer_t = typename add_pointer<T>::type;

namespace detail {

template <typename T>
struct decay_impl
{
    using U = remove_reference_t<T>;
    using type = conditional_t<is_array_v<U>, add_pointer_t<remove_extent_t<U>>,
                               conditional_t<is_function_v<U>, add_pointer_t<U>, remove_cv_t<U>>>;
};

} // namespace detail

template <typename T>
struct decay
{
    using type = typename detail::decay_impl<T>::type;
};

template <typename T>
using decay_t = typename decay<T>::type;

namespace detail {

template <typename T, bool = __is_enum(T)>
struct underlying_type_impl
{
};

template <typename T>
struct underlying_type_impl<T, true>
{
    using type = __underlying_type(T);
};

} // namespace detail

template <typename T>
struct underlying_type : detail::underlying_type_impl<T>
{
};

template <typename T>
using underlying_type_t = typename underlying_type<T>::type;

// make_signed and make_unsigned: the integer types map to their counterparts; any other integral type or enumeration
// maps to the standard integer type of the smallest rank that has its size.  The cv-qualifiers are kept.
namespace detail {

template <typename From, typename To>
using copy_const_t = conditional_t<is_const_v<From>, add_const_t<To>, To>;

template <typename From, typename To>
using copy_cv_t = conditional_t<is_volatile_v<From>, add_volatile_t<copy_const_t<From, To>>, copy_const_t<From, To>>;

template <typename T>
inline constexpr bool is_integral_or_enum = is_integral_v<T> || is_enum_v<T>;

template <typename T>
using select_signed_by_size =
    conditional_t<sizeof(T) == sizeof(signed char), signed char,
    conditional_t<sizeof(T) == sizeof(short), short,
    conditional_t<sizeof(T) == sizeof(int), int,
    conditional_t<sizeof(T) == sizeof(long), long,
    conditional_t<sizeof(T) == sizeof(long long), long long,
#if defined(__SIZEOF_INT128__)
    conditional_t<sizeof(T) == sizeof(int128_type), int128_type, void>
#else
    void
#endif
    >>>>>;

template <typename T>
using select_unsigned_by_size =
    conditional_t<sizeof(T) == sizeof(unsigned char), unsigned char,
    conditional_t<sizeof(T) == sizeof(unsigned short), unsigned short,
    conditional_t<sizeof(T) == sizeof(unsigned int), unsigned int,
    conditional_t<sizeof(T) == sizeof(unsigned long), unsigned long,
    conditional_t<sizeof(T) == sizeof(unsigned long long), unsigned long long,
#if defined(__SIZEOF_INT128__)
    conditional_t<sizeof(T) == sizeof(uint128_type), uint128_type, void>
#else
    void
#endif
    >>>>>;

template <typename T>
struct make_signed_base
{
    using type = select_signed_by_size<T>;
};

template <typename T>
struct make_unsigned_base
{
    using type = select_unsigned_by_size<T>;
};

template <>
struct make_signed_base<signed char>
{
    using type = signed char;
};

template <>
struct make_signed_base<unsigned char>
{
    using type = signed char;
};

template <>
struct make_unsigned_base<signed char>
{
    using type = unsigned char;
};

template <>
struct make_unsigned_base<unsigned char>
{
    using type = unsigned char;
};

template <>
struct make_signed_base<short>
{
    using type = short;
};

template <>
struct make_signed_base<unsigned short>
{
    using type = short;
};

template <>
struct make_unsigned_base<short>
{
    using type = unsigned short;
};

template <>
struct make_unsigned_base<unsigned short>
{
    using type = unsigned short;
};

template <>
struct make_signed_base<int>
{
    using type = int;
};

template <>
struct make_signed_base<unsigned int>
{
    using type = int;
};

template <>
struct make_unsigned_base<int>
{
    using type = unsigned int;
};

template <>
struct make_unsigned_base<unsigned int>
{
    using type = unsigned int;
};

template <>
struct make_signed_base<long>
{
    using type = long;
};

template <>
struct make_signed_base<unsigned long>
{
    using type = long;
};

template <>
struct make_unsigned_base<long>
{
    using type = unsigned long;
};

template <>
struct make_unsigned_base<unsigned long>
{
    using type = unsigned long;
};

template <>
struct make_signed_base<long long>
{
    using type = long long;
};

template <>
struct make_signed_base<unsigned long long>
{
    using type = long long;
};

template <>
struct make_unsigned_base<long long>
{
    using type = unsigned long long;
};

template <>
struct make_unsigned_base<unsigned long long>
{
    using type = unsigned long long;
};

#if defined(__SIZEOF_INT128__)
template <>
struct make_signed_base<int128_type>
{
    using type = int128_type;
};

template <>
struct make_signed_base<uint128_type>
{
    using type = int128_type;
};

template <>
struct make_unsigned_base<int128_type>
{
    using type = uint128_type;
};

template <>
struct make_unsigned_base<uint128_type>
{
    using type = uint128_type;
};

#endif

template <typename T, bool = is_integral_or_enum<T> && !is_same_v<remove_cv_t<T>, bool>>
struct make_signed_impl
{
};

template <typename T>
struct make_signed_impl<T, true>
{
    using type = copy_cv_t<T, typename make_signed_base<remove_cv_t<T>>::type>;
};

template <typename T, bool = is_integral_or_enum<T> && !is_same_v<remove_cv_t<T>, bool>>
struct make_unsigned_impl
{
};

template <typename T>
struct make_unsigned_impl<T, true>
{
    using type = copy_cv_t<T, typename make_unsigned_base<remove_cv_t<T>>::type>;
};

} // namespace detail

template <typename T>
struct make_signed : detail::make_signed_impl<T>
{
    static_assert(detail::is_integral_or_enum<T> && !is_same_v<remove_cv_t<T>, bool>,
                  "vstd::make_signed: the type is not an integral or enumeration type other than bool");
};

template <typename T>
using make_signed_t = typename make_signed<T>::type;

template <typename T>
struct make_unsigned : detail::make_unsigned_impl<T>
{
    static_assert(detail::is_integral_or_enum<T> && !is_same_v<remove_cv_t<T>, bool>,
                  "vstd::make_unsigned: the type is not an integral or enumeration type other than bool");
};

template <typename T>
using make_unsigned_t = typename make_unsigned<T>::type;

// common_type, basic_common_reference and common_reference ([meta.trans.other], in the language).  They see only
// vstd's specializations of common_type and basic_common_reference.

template <typename... T>
struct common_type
{
};

template <typename... T>
using common_type_t = typename common_type<T...>::type;

namespace detail {

// decltype(false ? declval<T>() : declval<U>()), and COND-RES(X, Y) for references.  These conditional expressions
// are the ones the standard defines common_type with, whatever their operands, so the warnings they raise for some
// operands are not reported (as a system header's are not): an enumeration with a floating-point type (deprecated in
// C++20; GCC also reports an enumeration with another type under -Wextra), and a volatile-qualified result (Clang).
// The cerastes front end emulates Clang but rejects the GCC pragma, so it does not see these (as in array.hpp).
#if (defined(__GNUC__) || defined(__clang__)) && !defined(__CERASTES__)
#  pragma GCC diagnostic push
#  pragma GCC diagnostic ignored "-Wextra"
#  pragma GCC diagnostic ignored "-Wdeprecated-enum-float-conversion"
#  if defined(__clang__)
#    pragma GCC diagnostic ignored "-Wdeprecated-volatile"
#  else
#    pragma GCC diagnostic ignored "-Wvolatile"
#  endif
#endif

template <typename T, typename U>
using cond_obj_t = decltype(false ? declval<T>() : declval<U>());

template <typename X, typename Y>
using cond_res_t = decltype(false ? declval<X (&)()>()() : declval<Y (&)()>()());

#if (defined(__GNUC__) || defined(__clang__)) && !defined(__CERASTES__)
#  pragma GCC diagnostic pop
#endif

template <typename T>
using cref_t = add_lvalue_reference_t<const remove_reference_t<T>>;

template <typename D1, typename D2, typename = void>
struct common_type_cref
{
};

template <typename D1, typename D2>
struct common_type_cref<D1, D2, void_t<cond_res_t<cref_t<D1>, cref_t<D2>>>>
{
    using type = remove_cvref_t<cond_res_t<cref_t<D1>, cref_t<D2>>>;
};

template <typename D1, typename D2, typename = void>
struct common_type_cond : common_type_cref<D1, D2>
{
};

template <typename D1, typename D2>
struct common_type_cond<D1, D2, void_t<cond_obj_t<D1, D2>>>
{
    using type = typename decay<cond_obj_t<D1, D2>>::type;
};

// If a type is not its own decay, the common type is that of the decayed types; otherwise the conditional operator.
template <typename T1, typename T2, typename D1, typename D2>
struct common_type_two : common_type<D1, D2>
{
};

template <typename T1, typename T2>
struct common_type_two<T1, T2, T1, T2> : common_type_cond<T1, T2>
{
};

} // namespace detail

template <typename T>
struct common_type<T> : common_type<T, T>
{
};

template <typename T1, typename T2>
struct common_type<T1, T2> : detail::common_type_two<T1, T2, typename decay<T1>::type, typename decay<T2>::type>
{
};

namespace detail {

template <typename Void, typename T1, typename T2, typename... R>
struct common_type_many
{
};

template <typename T1, typename T2, typename... R>
struct common_type_many<void_t<common_type_t<T1, T2>>, T1, T2, R...> : common_type<common_type_t<T1, T2>, R...>
{
};

} // namespace detail

template <typename T1, typename T2, typename R1, typename... R>
struct common_type<T1, T2, R1, R...> : detail::common_type_many<void, T1, T2, R1, R...>
{
};

// XREF(A): the alias template that gives its argument A's cv-qualifiers and reference.
namespace detail {

template <typename A>
struct xref
{
    template <typename U>
    using apply = copy_cv_t<A, U>;
};

template <typename A>
struct xref<A&>
{
    template <typename U>
    using apply = copy_cv_t<A, U>&;
};

template <typename A>
struct xref<A&&>
{
    template <typename U>
    using apply = copy_cv_t<A, U>&&;
};

} // namespace detail

template <typename T, typename U, template <typename> typename TQual, template <typename> typename UQual>
struct basic_common_reference
{
};

namespace detail {

// COMMON-REF(A, B) for reference types A and B: no member type where it is ill-formed.
template <typename A, typename B>
struct common_ref
{
};

template <typename A, typename B>
using common_ref_t = typename common_ref<A, B>::type;

// Both lvalue references: COND-RES(COPYCV(X, Y)&, COPYCV(Y, X)&), if it is a reference type.
template <typename X, typename Y, typename = void>
struct common_ref_lvalues
{
};

template <typename X, typename Y>
struct common_ref_lvalues<X, Y, enable_if_t<is_reference_v<cond_res_t<copy_cv_t<X, Y>&, copy_cv_t<Y, X>&>>>>
{
    using type = cond_res_t<copy_cv_t<X, Y>&, copy_cv_t<Y, X>&>;
};

template <typename X, typename Y>
struct common_ref<X&, Y&> : common_ref_lvalues<X, Y>
{
};

// Both rvalue references: C = remove_reference_t<COMMON-REF(X&, Y&)>&&, if both convert to it.
template <typename X, typename Y, typename = void>
struct common_ref_rvalues
{
};

template <typename X, typename Y>
struct common_ref_rvalues<X, Y,
                          enable_if_t<__is_convertible(X&&, remove_reference_t<common_ref_t<X&, Y&>>&&) &&
                                      __is_convertible(Y&&, remove_reference_t<common_ref_t<X&, Y&>>&&)>>
{
    using type = remove_reference_t<common_ref_t<X&, Y&>>&&;
};

template <typename X, typename Y>
struct common_ref<X&&, Y&&> : common_ref_rvalues<X, Y>
{
};

// An rvalue reference and an lvalue reference: D = COMMON-REF(const X&, Y&), if the rvalue reference converts to it.
template <typename X, typename Y, typename = void>
struct common_ref_mixed
{
};

template <typename X, typename Y>
struct common_ref_mixed<X, Y, enable_if_t<__is_convertible(X&&, common_ref_t<const X&, Y&>)>>
{
    using type = common_ref_t<const X&, Y&>;
};

template <typename X, typename Y>
struct common_ref<X&&, Y&> : common_ref_mixed<X, Y>
{
};

template <typename X, typename Y>
struct common_ref<X&, Y&&> : common_ref<Y&&, X&>
{
};

// common_reference of two types, in the order of the standard's cases (the cases are tried from the last, so each falls
// back to the one before).
template <typename T1, typename T2, typename = void>
struct common_reference_type
{
};

template <typename T1, typename T2>
struct common_reference_type<T1, T2, void_t<typename common_type<T1, T2>::type>>
{
    using type = typename common_type<T1, T2>::type;
};

template <typename T1, typename T2, typename = void>
struct common_reference_cond : common_reference_type<T1, T2>
{
};

template <typename T1, typename T2>
struct common_reference_cond<T1, T2, void_t<cond_res_t<T1, T2>>>
{
    using type = cond_res_t<T1, T2>;
};

template <typename T1, typename T2, typename = void>
struct common_reference_basic : common_reference_cond<T1, T2>
{
};

template <typename T1, typename T2>
struct common_reference_basic<T1, T2,
                              void_t<typename basic_common_reference<remove_cvref_t<T1>, remove_cvref_t<T2>,
                                                                     xref<T1>::template apply,
                                                                     xref<T2>::template apply>::type>>
{
    using type = typename basic_common_reference<remove_cvref_t<T1>, remove_cvref_t<T2>, xref<T1>::template apply,
                                                 xref<T2>::template apply>::type;
};

template <typename T1, typename T2, typename = void>
struct common_reference_two : common_reference_basic<T1, T2>
{
};

// COMMON-REF(T1, T2) only where pointers convert too (P2655): not where a conversion function gives the reference, so
// that a specialization of basic_common_reference decides there.
template <typename T1, typename T2>
struct common_reference_two<T1, T2,
                             enable_if_t<is_reference_v<T1> && is_reference_v<T2> &&
                                         is_reference_v<common_ref_t<T1, T2>> &&
                                         is_convertible_v<add_pointer_t<T1>, add_pointer_t<common_ref_t<T1, T2>>> &&
                                         is_convertible_v<add_pointer_t<T2>, add_pointer_t<common_ref_t<T1, T2>>>>>
{
    using type = common_ref_t<T1, T2>;
};

template <typename Void, typename T1, typename T2, typename... R>
struct common_reference_many
{
};

} // namespace detail

template <typename... T>
struct common_reference
{
};

template <typename T>
struct common_reference<T>
{
    using type = T;
};

template <typename T1, typename T2>
struct common_reference<T1, T2> : detail::common_reference_two<T1, T2>
{
};

namespace detail {

template <typename T1, typename T2, typename... R>
struct common_reference_many<void_t<typename common_reference<T1, T2>::type>, T1, T2, R...>
    : common_reference<typename common_reference<T1, T2>::type, R...>
{
};

} // namespace detail

template <typename T1, typename T2, typename R1, typename... R>
struct common_reference<T1, T2, R1, R...> : detail::common_reference_many<void, T1, T2, R1, R...>
{
};

template <typename... T>
using common_reference_t = typename common_reference<T...>::type;

template <typename T>
struct unwrap_reference
{
    using type = T;
};

template <typename T>
struct unwrap_reference<std::reference_wrapper<T>>
{
    using type = T&;
};

template <typename T>
using unwrap_reference_t = typename unwrap_reference<T>::type;

template <typename T>
struct unwrap_ref_decay : unwrap_reference<decay_t<T>>
{
};

template <typename T>
using unwrap_ref_decay_t = typename unwrap_ref_decay<T>::type;

// aligned_storage and aligned_union.  The default alignment of aligned_storage<Len> is the largest alignment of a
// fundamental type whose size is at most Len, at most that of std::max_align_t (vlibcpp's choice: the standard says
// "the most stringent alignment requirement for any C++ object type whose size is no greater than Len").
namespace detail {

template <typename T>
constexpr std::size_t alignment_if_fits(std::size_t len) noexcept
{
    return sizeof(T) <= len ? alignof(T) : 1U;
}

constexpr std::size_t max_of(std::size_t a, std::size_t b) noexcept
{
    return a < b ? b : a;
}

constexpr std::size_t default_alignment(std::size_t len) noexcept
{
    std::size_t r {max_of(alignment_if_fits<short>(len), alignment_if_fits<int>(len))};
    r = max_of(r, alignment_if_fits<long>(len));
    r = max_of(r, alignment_if_fits<long long>(len));
    r = max_of(r, alignment_if_fits<float>(len));
    r = max_of(r, alignment_if_fits<double>(len));
    r = max_of(r, alignment_if_fits<long double>(len));
    r = max_of(r, alignment_if_fits<void*>(len));
    r = max_of(r, alignment_if_fits<wchar_t>(len));
#if defined(__SIZEOF_INT128__)
    r = max_of(r, alignment_if_fits<int128_type>(len));
#endif
    return r < alignof(std::max_align_t) ? r : alignof(std::max_align_t);
}

template <std::size_t Len, std::size_t Align>
struct aligned_storage_impl
{
    struct type
    {
        alignas(Align) unsigned char data[Len];
    };
};

template <typename... T>
constexpr std::size_t max_alignment() noexcept
{
    std::size_t r {1U};
    ((r = max_of(r, alignof(T))), ...);
    return r;
}

template <typename... T>
constexpr std::size_t max_size() noexcept
{
    std::size_t r {1U};
    ((r = max_of(r, sizeof(T))), ...);
    return r;
}

template <std::size_t Len, typename... Types>
struct aligned_union_impl
{
    static constexpr std::size_t alignment_value = max_alignment<Types...>();

    struct type
    {
        alignas(alignment_value) unsigned char storage[max_of(Len, max_size<Types...>())];
    };
};

} // namespace detail

template <std::size_t Len, std::size_t Align = detail::default_alignment(Len)>
struct VLIBCPP_DETAIL_DEPRECATED_IN_CXX23("vstd::aligned_storage is deprecated in C++23") aligned_storage
{
    using type = typename detail::aligned_storage_impl<Len, Align>::type;
};

template <std::size_t Len, std::size_t Align = detail::default_alignment(Len)>
using aligned_storage_t VLIBCPP_DETAIL_DEPRECATED_IN_CXX23("vstd::aligned_storage_t is deprecated in C++23") =
    typename detail::aligned_storage_impl<Len, Align>::type;

template <std::size_t Len, typename... Types>
struct VLIBCPP_DETAIL_DEPRECATED_IN_CXX23("vstd::aligned_union is deprecated in C++23") aligned_union
    : detail::aligned_union_impl<Len, Types...>
{
    static_assert(sizeof...(Types) > 0U, "vstd::aligned_union: Types is empty");
};

template <std::size_t Len, typename... Types>
using aligned_union_t VLIBCPP_DETAIL_DEPRECATED_IN_CXX23("vstd::aligned_union_t is deprecated in C++23") =
    typename detail::aligned_union_impl<Len, Types...>::type;

// The logical operations short-circuit: a template argument after the one that decides is not instantiated.
template <typename... B>
struct conjunction : true_type
{
};

template <typename B1>
struct conjunction<B1> : B1
{
};

template <typename B1, typename... Bn>
struct conjunction<B1, Bn...> : conditional_t<static_cast<bool>(B1::value), conjunction<Bn...>, B1>
{
};

template <typename... B>
struct disjunction : false_type
{
};

template <typename B1>
struct disjunction<B1> : B1
{
};

template <typename B1, typename... Bn>
struct disjunction<B1, Bn...> : conditional_t<static_cast<bool>(B1::value), B1, disjunction<Bn...>>
{
};

template <typename B>
struct negation : bool_constant<!static_cast<bool>(B::value)>
{
};

template <typename... B>
inline constexpr bool conjunction_v = conjunction<B...>::value;

template <typename... B>
inline constexpr bool disjunction_v = disjunction<B...>::value;

template <typename B>
inline constexpr bool negation_v = negation<B>::value;

// Its result depends on the context of the evaluation (true in a constant evaluation, false at run time), which a
// contract cannot name (ensures(r, !r) would be false in a constant evaluation), so it carries no contract.
constexpr bool is_constant_evaluated() noexcept
{
    return __builtin_is_constant_evaluated();
}

#if VLIBCPP_HAS_IS_WITHIN_LIFETIME
// Evaluated only at compile time, where cerastes does not look: no contract.
template <typename T>
consteval bool is_within_lifetime(const T* p) noexcept
{
    return __builtin_is_within_lifetime(p);
}
#endif

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS
template <typename S, typename M>
constexpr bool is_pointer_interconvertible_with_class(M S::*m) noexcept
    CERASTES_ENSURES(r, !r || (is_standard_layout_v<S> && is_object_v<M> && m != nullptr))
{
    return __builtin_is_pointer_interconvertible_with_class(m);
}
#endif

#if VLIBCPP_HAS_IS_CORRESPONDING_MEMBER
template <typename S1, typename S2, typename M1, typename M2>
constexpr bool is_corresponding_member(M1 S1::*m1, M2 S2::*m2) noexcept
    CERASTES_ENSURES(r, !r || (is_standard_layout_v<S1> && is_standard_layout_v<S2> && is_object_v<M1> &&
                               is_object_v<M2> && m1 != nullptr && m2 != nullptr))
{
    return __builtin_is_corresponding_member(m1, m2);
}
#endif

} // namespace vstd

#undef VLIBCPP_DETAIL_DEPRECATED_IN_CXX20
#undef VLIBCPP_DETAIL_DEPRECATED_IN_CXX23
#undef VLIBCPP_DETAIL_DEPRECATED_IN_CXX26

#endif // VLIBCPP_TYPE_TRAITS_HPP
