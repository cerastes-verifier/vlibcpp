// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The type transformations of vstd, against std's over the matrix of types, and against hand-written answers: cv and
// reference, pointer and extent, sign, decay, enable_if, conditional, underlying_type, void_t, type_identity,
// unwrap_reference, unwrap_ref_decay, aligned_storage and aligned_union.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <functional>
#include <type_traits>
#include <version>

// aligned_storage and aligned_union are deprecated in C++23: both are used here on purpose.
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

namespace {

using namespace vlibcpp_test::tt;

VLIBCPP_CHECK_TRANSFORM(all_types, remove_const);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_volatile);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_cv);
VLIBCPP_CHECK_TRANSFORM(all_types, add_const);
VLIBCPP_CHECK_TRANSFORM(all_types, add_volatile);
VLIBCPP_CHECK_TRANSFORM(all_types, add_cv);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_reference);
VLIBCPP_CHECK_TRANSFORM(all_types, add_lvalue_reference);
VLIBCPP_CHECK_TRANSFORM(all_types, add_rvalue_reference);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_extent);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_all_extents);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_pointer);
VLIBCPP_CHECK_TRANSFORM(all_types, add_pointer);
VLIBCPP_CHECK_TRANSFORM(all_types, type_identity);
VLIBCPP_CHECK_TRANSFORM(all_types, remove_cvref);
VLIBCPP_CHECK_TRANSFORM(all_types, decay);

// make_signed and make_unsigned: integral and enumeration types other than bool.
using sign_base_types = cat<list<char, signed char, unsigned char, wchar_t, char8_t, char16_t, char32_t, short,
                                 unsigned short, int, unsigned, long, unsigned long, long long, unsigned long long,
                                 int128_type, uint128_type>,
                            list<unscoped_enum, scoped_enum, unscoped_u8, scoped_s8, unscoped_i16, scoped_u16,
                                 scoped_u32, scoped_i64, scoped_u64, scoped_char, unscoped_wchar, scoped_char8,
                                 unscoped_negative, unscoped_big, unscoped_empty, scoped_empty>>;
using sign_types = with_cv<sign_base_types>;

VLIBCPP_CHECK_TRANSFORM(sign_types, make_signed);
VLIBCPP_CHECK_TRANSFORM(sign_types, make_unsigned);
VLIBCPP_CHECK_FOR_ALL(sign_types, vstd::is_signed_v<vstd::make_signed_t<T>> &&
                                      vstd::is_unsigned_v<vstd::make_unsigned_t<T>> &&
                                      sizeof(vstd::make_signed_t<T>) == sizeof(T) &&
                                      sizeof(vstd::make_unsigned_t<T>) == sizeof(T) &&
                                      vstd::is_const_v<vstd::make_signed_t<T>> == vstd::is_const_v<T> &&
                                      vstd::is_volatile_v<vstd::make_unsigned_t<T>> == vstd::is_volatile_v<T>);

static_assert(std::is_same_v<vstd::make_signed_t<unsigned char>, signed char>);
static_assert(std::is_same_v<vstd::make_signed_t<char>, signed char>);
static_assert(std::is_same_v<vstd::make_signed_t<signed char>, signed char>);
static_assert(std::is_same_v<vstd::make_signed_t<unsigned short>, short>);
static_assert(std::is_same_v<vstd::make_signed_t<unsigned>, int>);
static_assert(std::is_same_v<vstd::make_signed_t<unsigned long>, long>);
static_assert(std::is_same_v<vstd::make_signed_t<unsigned long long>, long long>);
static_assert(std::is_same_v<vstd::make_signed_t<const volatile unsigned>, const volatile int>);
static_assert(std::is_same_v<vstd::make_unsigned_t<signed char>, unsigned char>);
static_assert(std::is_same_v<vstd::make_unsigned_t<char>, unsigned char>);
static_assert(std::is_same_v<vstd::make_unsigned_t<short>, unsigned short>);
static_assert(std::is_same_v<vstd::make_unsigned_t<int>, unsigned>);
static_assert(std::is_same_v<vstd::make_unsigned_t<long>, unsigned long>);
static_assert(std::is_same_v<vstd::make_unsigned_t<long long>, unsigned long long>);
static_assert(std::is_same_v<vstd::make_unsigned_t<const int>, const unsigned>);
static_assert(std::is_same_v<vstd::make_unsigned_t<volatile long>, volatile unsigned long>);

// remove/add hand-written answers.
static_assert(std::is_same_v<vstd::remove_const_t<const int*>, const int*>);
static_assert(std::is_same_v<vstd::remove_const_t<int* const>, int*>);
static_assert(std::is_same_v<vstd::remove_const_t<const int[3]>, int[3]>);
static_assert(std::is_same_v<vstd::remove_cv_t<const volatile int>, int>);
static_assert(std::is_same_v<vstd::remove_cv_t<const int&>, const int&>);
static_assert(std::is_same_v<vstd::add_cv_t<int>, const volatile int>);
static_assert(std::is_same_v<vstd::add_const_t<int&>, int&>);
static_assert(std::is_same_v<vstd::add_const_t<void()>, void()>);
static_assert(std::is_same_v<vstd::add_const_t<void>, const void>);
static_assert(std::is_same_v<vstd::remove_reference_t<int&&>, int>);
static_assert(std::is_same_v<vstd::remove_reference_t<void (&)()>, void()>);
static_assert(std::is_same_v<vstd::add_lvalue_reference_t<void>, void>);
static_assert(std::is_same_v<vstd::add_lvalue_reference_t<int&&>, int&>);
static_assert(std::is_same_v<vstd::add_rvalue_reference_t<int&>, int&>);
static_assert(std::is_same_v<vstd::add_rvalue_reference_t<int>, int&&>);
static_assert(std::is_same_v<vstd::add_rvalue_reference_t<void() const>, void() const>);
static_assert(std::is_same_v<vstd::add_lvalue_reference_t<void()>, void (&)()>);
static_assert(std::is_same_v<vstd::remove_extent_t<int[2][3]>, int[3]>);
static_assert(std::is_same_v<vstd::remove_extent_t<int[]>, int>);
static_assert(std::is_same_v<vstd::remove_extent_t<int>, int>);
static_assert(std::is_same_v<vstd::remove_all_extents_t<int[2][3][4]>, int>);
static_assert(std::is_same_v<vstd::remove_all_extents_t<const int[][3]>, const int>);
static_assert(std::is_same_v<vstd::remove_pointer_t<int* const volatile>, int>);
static_assert(std::is_same_v<vstd::remove_pointer_t<int**>, int*>);
static_assert(std::is_same_v<vstd::remove_pointer_t<int mem::*>, int mem::*>);
static_assert(std::is_same_v<vstd::add_pointer_t<int&>, int*>);
static_assert(std::is_same_v<vstd::add_pointer_t<int&&>, int*>);
static_assert(std::is_same_v<vstd::add_pointer_t<void>, void*>);
static_assert(std::is_same_v<vstd::add_pointer_t<void() const>, void() const>);
static_assert(std::is_same_v<vstd::add_pointer_t<void()>, void (*)()>);
static_assert(std::is_same_v<vstd::add_pointer_t<void (&)()>, void (*)()>);
static_assert(std::is_same_v<vstd::remove_cvref_t<const volatile int&>, int>);
static_assert(std::is_same_v<vstd::remove_cvref_t<const int (&)[3]>, int[3]>);
static_assert(std::is_same_v<vstd::type_identity_t<int&>, int&>);
static_assert(std::is_same_v<vstd::type_identity<const void>::type, const void>);
static_assert(std::is_same_v<vstd::decay_t<const int&>, int>);
static_assert(std::is_same_v<vstd::decay_t<int[3]>, int*>);
static_assert(std::is_same_v<vstd::decay_t<const int[3]>, const int*>);
static_assert(std::is_same_v<vstd::decay_t<int[]>, int*>);
static_assert(std::is_same_v<vstd::decay_t<int (&)[2][3]>, int (*)[3]>);
static_assert(std::is_same_v<vstd::decay_t<void()>, void (*)()>);
static_assert(std::is_same_v<vstd::decay_t<void (&)()>, void (*)()>);
static_assert(std::is_same_v<vstd::decay_t<void() const>, void() const>);
static_assert(std::is_same_v<vstd::decay_t<const volatile void>, void>);
static_assert(std::is_same_v<vstd::decay_t<int&&>, int>);
static_assert(std::is_same_v<vstd::decay_t<int* const>, int*>);

// enable_if
static_assert(std::is_same_v<vstd::enable_if_t<true>, void>);
static_assert(std::is_same_v<vstd::enable_if_t<true, int>, int>);
static_assert(std::is_same_v<vstd::enable_if<true, long>::type, long>);

template <typename T, typename = void>
struct has_type : vstd::false_type
{
};

template <typename T>
struct has_type<T, vstd::void_t<typename T::type>> : vstd::true_type
{
};

static_assert(!has_type<vstd::enable_if<false>>::value);
static_assert(!has_type<vstd::enable_if<false, int>>::value);
static_assert(has_type<vstd::enable_if<true>>::value);
static_assert(has_type<vstd::enable_if<true, int>>::value);

// enable_if as a SFINAE condition of overloads.
template <typename T>
constexpr vstd::enable_if_t<vstd::is_integral_v<T>, int> which(T)
{
    return 1;
}

template <typename T>
constexpr vstd::enable_if_t<vstd::is_floating_point_v<T>, int> which(T)
{
    return 2;
}

static_assert(which(1) == 1);
static_assert(which(1.0f) == 2);

// conditional
static_assert(std::is_same_v<vstd::conditional_t<true, int, long>, int>);
static_assert(std::is_same_v<vstd::conditional_t<false, int, long>, long>);
static_assert(std::is_same_v<vstd::conditional<true, void, int>::type, void>);
static_assert(std::is_same_v<vstd::conditional_t<false, int, void()>, void()>);
static_assert(std::is_same_v<vstd::conditional_t<(sizeof(int) > 1), int&, int*>, int&>);
// The unused branch need not be valid as an object: an abstract class and an incomplete type are both fine.
struct incomplete;
static_assert(std::is_same_v<vstd::conditional_t<false, incomplete, int>, int>);
static_assert(std::is_same_v<vstd::conditional_t<true, abstract, int>, abstract>);

// void_t
static_assert(std::is_same_v<vstd::void_t<>, void>);
static_assert(std::is_same_v<vstd::void_t<int, double, abstract, void(), int&>, void>);
static_assert(has_type<vstd::enable_if<true>>::value);
static_assert(!has_type<int>::value);
static_assert(has_type<vstd::type_identity<int>>::value);

// underlying_type
VLIBCPP_CHECK_FOR_ALL(enum_types, std::is_same_v<vstd::underlying_type_t<T>, std::underlying_type_t<T>> &&
                                      std::is_same_v<typename vstd::underlying_type<T>::type,
                                                     typename std::underlying_type<T>::type>);
VLIBCPP_CHECK_FOR_ALL(with_cv<enum_types>, std::is_same_v<vstd::underlying_type_t<T>, std::underlying_type_t<T>>);
static_assert(std::is_same_v<vstd::underlying_type_t<scoped_enum>, int>);
static_assert(std::is_same_v<vstd::underlying_type_t<unscoped_u8>, unsigned char>);
static_assert(std::is_same_v<vstd::underlying_type_t<scoped_u64>, unsigned long long>);
static_assert(std::is_same_v<vstd::underlying_type_t<scoped_bool>, bool>);
static_assert(std::is_same_v<vstd::underlying_type_t<unscoped_wchar>, wchar_t>);
static_assert(std::is_same_v<vstd::underlying_type_t<scoped_char8>, char8_t>);

// SFINAE-friendly: no member type for a type that is not an enumeration.
template <typename T>
concept has_underlying_type = requires { typename vstd::underlying_type<T>::type; };

static_assert(has_underlying_type<unscoped_enum>);
static_assert(has_underlying_type<const scoped_enum>);
static_assert(!has_underlying_type<int>);
static_assert(!has_underlying_type<void>);
static_assert(!has_underlying_type<agg>);
static_assert(!has_underlying_type<int&>);
static_assert(!has_underlying_type<u_plain>);
static_assert(!has_underlying_type<void()>);
static_assert(!has_underlying_type<int[3]>);
static_assert(!has_underlying_type<scoped_enum&>);
static_assert(!has_underlying_type<std::nullptr_t>);
VLIBCPP_CHECK_FOR_ALL(all_types, has_underlying_type<T> == (vstd::is_enum_v<T>));

// unwrap_reference and unwrap_ref_decay
static_assert(std::is_same_v<vstd::unwrap_reference_t<int>, int>);
static_assert(std::is_same_v<vstd::unwrap_reference_t<int&>, int&>);
static_assert(std::is_same_v<vstd::unwrap_reference_t<const int>, const int>);
static_assert(std::is_same_v<vstd::unwrap_reference_t<std::reference_wrapper<int>>, int&>);
static_assert(std::is_same_v<vstd::unwrap_reference_t<std::reference_wrapper<const int>>, const int&>);
static_assert(std::is_same_v<vstd::unwrap_reference_t<const std::reference_wrapper<int>>, const std::reference_wrapper<int>>);
static_assert(std::is_same_v<vstd::unwrap_reference_t<std::reference_wrapper<int>&>, std::reference_wrapper<int>&>);
static_assert(std::is_same_v<vstd::unwrap_reference<std::reference_wrapper<int>>::type, int&>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<int>, int>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<const int&>, int>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<int[3]>, int*>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<void()>, void (*)()>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<std::reference_wrapper<int>>, int&>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<const std::reference_wrapper<int>&>, int&>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay_t<std::reference_wrapper<const int>>, const int&>);
static_assert(std::is_same_v<vstd::unwrap_ref_decay<std::reference_wrapper<int>&&>::type, int&>);

// aligned_storage
template <std::size_t Len>
constexpr std::size_t expected_default_alignment()
{
    // The most stringent alignment of the fundamental types no bigger than Len, at most that of max_align_t. They are
    // the header's: wchar_t and __int128 too (int128_type is long long where the compiler has no __int128). Without
    // __int128 this failed for every Len >= 16 on macOS arm64 with GCC, where long double has only double's alignment.
    std::size_t a {1U};
    const auto consider = [&a](std::size_t size, std::size_t alignment)
    {
        if (size <= Len && alignment > a && alignment <= alignof(std::max_align_t))
        {
            a = alignment;
        }
    };

    consider(sizeof(short), alignof(short));
    consider(sizeof(int), alignof(int));
    consider(sizeof(long), alignof(long));
    consider(sizeof(long long), alignof(long long));
    consider(sizeof(float), alignof(float));
    consider(sizeof(double), alignof(double));
    consider(sizeof(long double), alignof(long double));
    consider(sizeof(void*), alignof(void*));
    consider(sizeof(wchar_t), alignof(wchar_t));
    consider(sizeof(int128_type), alignof(int128_type));
    return a;
}

template <std::size_t Len>
constexpr bool aligned_storage_default_ok()
{
    using storage = vstd::aligned_storage_t<Len>;

    return sizeof(storage) >= Len && alignof(storage) == vstd::alignment_of_v<storage> &&
           alignof(storage) == expected_default_alignment<Len>() && vstd::is_trivial_v<storage> &&
           vstd::is_standard_layout_v<storage> && std::is_same_v<storage, typename vstd::aligned_storage<Len>::type>;
}

template <std::size_t Len, std::size_t Align>
constexpr bool aligned_storage_ok()
{
    using storage = vstd::aligned_storage_t<Len, Align>;

    return sizeof(storage) >= Len && alignof(storage) == Align && vstd::is_trivial_v<storage> &&
           vstd::is_standard_layout_v<storage> &&
           std::is_same_v<storage, typename vstd::aligned_storage<Len, Align>::type>;
}

static_assert(aligned_storage_default_ok<1U>());
static_assert(aligned_storage_default_ok<2U>());
static_assert(aligned_storage_default_ok<3U>());
static_assert(aligned_storage_default_ok<4U>());
static_assert(aligned_storage_default_ok<7U>());
static_assert(aligned_storage_default_ok<8U>());
static_assert(aligned_storage_default_ok<16U>());
static_assert(aligned_storage_default_ok<24U>());
static_assert(aligned_storage_default_ok<64U>());
static_assert(aligned_storage_default_ok<1000U>());
static_assert(aligned_storage_ok<1U, 1U>());
static_assert(aligned_storage_ok<3U, 1U>());
static_assert(aligned_storage_ok<4U, 4U>());
static_assert(aligned_storage_ok<5U, 2U>());
static_assert(aligned_storage_ok<8U, 8U>());
static_assert(aligned_storage_ok<10U, 4U>());
static_assert(aligned_storage_ok<16U, alignof(std::max_align_t)>());
static_assert(aligned_storage_ok<100U, alignof(double)>());
static_assert(aligned_storage_ok<1U, alignof(long double)>());

// aligned_union
template <std::size_t Len, typename... Ts>
constexpr bool aligned_union_ok()
{
    using u = vstd::aligned_union_t<Len, Ts...>;
    std::size_t max_size {Len};
    std::size_t max_align {1U};

    ((max_size = sizeof(Ts) > max_size ? sizeof(Ts) : max_size,
      max_align = alignof(Ts) > max_align ? alignof(Ts) : max_align),
     ...);

    return sizeof(u) >= max_size && alignof(u) == max_align && vstd::aligned_union<Len, Ts...>::alignment_value == max_align &&
           std::is_same_v<u, typename vstd::aligned_union<Len, Ts...>::type> && vstd::is_trivial_v<u> &&
           vstd::is_standard_layout_v<u>;
}

static_assert(aligned_union_ok<1U, char>());
static_assert(aligned_union_ok<0U, int>());
static_assert(aligned_union_ok<0U, char, short, int, double>());
static_assert(aligned_union_ok<20U, char, short>());
static_assert(aligned_union_ok<1U, agg, standard_layout, long double>());
static_assert(aligned_union_ok<3U, unscoped_enum, void*, char[17]>());
static_assert(std::is_same_v<decltype(vstd::aligned_union<4U, char>::alignment_value), const std::size_t>);

} // namespace

int main()
{
    // aligned_storage and aligned_union give usable storage.
    vstd::aligned_storage_t<sizeof(double), alignof(double)> storage;
    const auto address = reinterpret_cast<std::uintptr_t>(&storage);
    VLIBCPP_TEST_EQ(address % alignof(double), 0U);
    VLIBCPP_TEST(sizeof(storage) >= sizeof(double));

    vstd::aligned_union_t<0U, char, long long> u;
    VLIBCPP_TEST_EQ(reinterpret_cast<std::uintptr_t>(&u) % alignof(long long), 0U);

    VLIBCPP_TEST(which(3) == 1);
    VLIBCPP_TEST(which(3.0) == 2);

    return vlibcpp_test::report_errors();
}
