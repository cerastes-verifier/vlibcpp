// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The relations between types: is_same, is_base_of, is_convertible, is_nothrow_convertible and, where the compiler has
// the builtin, is_virtual_base_of, is_layout_compatible and is_pointer_interconvertible_base_of; against std's over
// pairs of the matrix of types, and against hand-written answers where std lacks the trait (libc++ 21).

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <type_traits>
#include <version>

namespace {

using namespace vlibcpp_test::tt;

// The classes, unions and some other types, for is_base_of (which needs complete types).
#if defined(__EDG__)
// Fewer under cerastes's front end, which evaluates the products slowly.
using base_types = list<empty, poly, abstract, concrete, base_a, pub_d, priv_d, prot_d, left_a, right_a, ambiguous, vleft,
                        diamond, deep, u_plain, int, void, agg&>;
using convertible_class_types = base_types;
#else
using base_types = cat<class_types, union_types, list<int, void, const agg, volatile pub_d, agg&, agg*, int[2]>>;
using convertible_class_types = class_types;
#endif

VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_same);
VLIBCPP_CHECK_BINARY(base_types, base_types, is_base_of);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_convertible);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_nothrow_convertible);
VLIBCPP_CHECK_BINARY(convertible_class_types, pair_types, is_convertible);
VLIBCPP_CHECK_BINARY(pair_types, convertible_class_types, is_convertible);
VLIBCPP_CHECK_BINARY(convertible_class_types, convertible_class_types, is_nothrow_convertible);

// Every type is the same as itself, and as itself only.
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::is_same_v<T, T> && !vstd::is_same_v<T, long double*>);

// is_same
static_assert(vstd::is_same_v<int, int>);
static_assert(!vstd::is_same_v<int, const int>);
static_assert(!vstd::is_same_v<int, unsigned>);
static_assert(!vstd::is_same_v<int, int&>);
static_assert(!vstd::is_same_v<signed char, char>);
static_assert(!vstd::is_same_v<char, unsigned char>);
static_assert(!vstd::is_same_v<long, long long>);
static_assert(vstd::is_same_v<void, void>);
static_assert(!vstd::is_same_v<void, const void>);
static_assert(vstd::is_same_v<int[], int[]>);
static_assert(!vstd::is_same_v<int[], int[3]>);
static_assert(vstd::is_same_v<void() noexcept, void() noexcept>);
static_assert(!vstd::is_same_v<void() noexcept, void()>);
static_assert(vstd::is_same_v<std::size_t, decltype(sizeof 0)>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_same<int, int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_same<int, long>>);

// is_base_of
static_assert(vstd::is_base_of_v<base_a, pub_d>);
static_assert(vstd::is_base_of_v<base_a, priv_d>);
static_assert(vstd::is_base_of_v<base_a, prot_d>);
static_assert(vstd::is_base_of_v<base_a, deep>);
static_assert(vstd::is_base_of_v<pub_d, deep>);
static_assert(vstd::is_base_of_v<base_a, ambiguous>);
static_assert(vstd::is_base_of_v<base_a, diamond>);
static_assert(vstd::is_base_of_v<const base_a, volatile pub_d>);
static_assert(vstd::is_base_of_v<base_a, base_a>);
static_assert(vstd::is_base_of_v<agg, const agg>);
static_assert(!vstd::is_base_of_v<pub_d, base_a>);
static_assert(!vstd::is_base_of_v<left_a, right_a>);
static_assert(!vstd::is_base_of_v<base_a, agg>);
static_assert(!vstd::is_base_of_v<int, int>);
static_assert(!vstd::is_base_of_v<base_a*, pub_d*>);
static_assert(!vstd::is_base_of_v<base_a&, pub_d&>);
static_assert(!vstd::is_base_of_v<u_plain, u_plain>);
static_assert(!vstd::is_base_of_v<base_a, u_plain>);
static_assert(vstd::is_base_of_v<abstract, concrete>);

// is_convertible and is_nothrow_convertible
static_assert(vstd::is_convertible_v<int, long>);
static_assert(vstd::is_convertible_v<int, double>);
static_assert(vstd::is_convertible_v<double, int>);
static_assert(vstd::is_convertible_v<void, void>);
static_assert(vstd::is_convertible_v<const void, void>);
static_assert(!vstd::is_convertible_v<void, int>);
static_assert(!vstd::is_convertible_v<int, void>);
static_assert(vstd::is_convertible_v<int*, const int*>);
static_assert(!vstd::is_convertible_v<const int*, int*>);
static_assert(vstd::is_convertible_v<int*, void*>);
static_assert(!vstd::is_convertible_v<void*, int*>);
static_assert(vstd::is_convertible_v<std::nullptr_t, int*>);
static_assert(!vstd::is_convertible_v<int, int*>);
static_assert(vstd::is_convertible_v<pub_d*, base_a*>);
static_assert(!vstd::is_convertible_v<priv_d*, base_a*>);
static_assert(!vstd::is_convertible_v<ambiguous*, base_a*>);
static_assert(vstd::is_convertible_v<pub_d, base_a>);
static_assert(vstd::is_convertible_v<pub_d&, base_a&>);
static_assert(!vstd::is_convertible_v<base_a&, pub_d&>);
static_assert(vstd::is_convertible_v<int[3], int*>);
static_assert(!vstd::is_convertible_v<int[3], int[3]>);
static_assert(vstd::is_convertible_v<int (&)[3], int*>);
static_assert(vstd::is_convertible_v<void(), void (*)()>);
static_assert(vstd::is_convertible_v<void (&)(), void (*)()>);
static_assert(!vstd::is_convertible_v<void(), void()>);
static_assert(vstd::is_convertible_v<int, implicit_int>);
static_assert(!vstd::is_convertible_v<int, explicit_int>);
static_assert(vstd::is_convertible_v<to_int, int>);
static_assert(vstd::is_convertible_v<to_int, long>);
static_assert(!vstd::is_convertible_v<int, to_int>);
static_assert(vstd::is_convertible_v<int, const int&>);
static_assert(!vstd::is_convertible_v<int, int&>);
static_assert(vstd::is_convertible_v<int&, int&>);
static_assert(vstd::is_convertible_v<int, int&&>);
static_assert(!vstd::is_convertible_v<int&, int&&>);
static_assert(!vstd::is_convertible_v<abstract, abstract>);
static_assert(!vstd::is_convertible_v<del_copy, del_copy>);
static_assert(vstd::is_convertible_v<move_only, move_only>);
static_assert(!vstd::is_convertible_v<move_only&, move_only>);
static_assert(vstd::is_convertible_v<unscoped_enum, int>);
static_assert(!vstd::is_convertible_v<scoped_enum, int>);
static_assert(!vstd::is_convertible_v<int, unscoped_enum>);
static_assert(vstd::is_convertible_v<const char (&)[4], const char*>);
static_assert(vstd::is_convertible_v<const char*, std::string>);
static_assert(vstd::is_nothrow_convertible_v<int, long>);
static_assert(vstd::is_nothrow_convertible_v<void, void>);
static_assert(vstd::is_nothrow_convertible_v<const void, const void>);
static_assert(!vstd::is_nothrow_convertible_v<void, int>);
static_assert(vstd::is_nothrow_convertible_v<to_int_nothrow, int>);
static_assert(!vstd::is_nothrow_convertible_v<to_int, int>);
static_assert(vstd::is_nothrow_convertible_v<int, nothrow_from_int>);
static_assert(vstd::is_convertible_v<int, nothrow_from_int>);
static_assert(!vstd::is_nothrow_convertible_v<int, implicit_int>);
static_assert(vstd::is_nothrow_convertible_v<pub_d*, base_a*>);
#if !defined(__EDG__) // cerastes's front end answers true: its __is_nothrow_convertible ignores the throwing move constructor
static_assert(!vstd::is_nothrow_convertible_v<throwing, throwing>);
#endif
static_assert(vstd::is_nothrow_convertible_v<nothrow_special, nothrow_special>);
static_assert(!vstd::is_nothrow_convertible_v<ambiguous*, base_a*>);

#if VLIBCPP_HAS_IS_VIRTUAL_BASE_OF
static_assert(vstd::is_virtual_base_of_v<base_a, vleft>);
static_assert(vstd::is_virtual_base_of_v<base_a, vright>);
static_assert(vstd::is_virtual_base_of_v<base_a, diamond>);
static_assert(!vstd::is_virtual_base_of_v<vleft, diamond>);
static_assert(vstd::is_virtual_base_of_v<const base_a, volatile diamond>);
static_assert(!vstd::is_virtual_base_of_v<base_a, pub_d>);
static_assert(!vstd::is_virtual_base_of_v<base_a, base_a>);
static_assert(!vstd::is_virtual_base_of_v<vleft, vleft>);
static_assert(!vstd::is_virtual_base_of_v<vleft, base_a>);
static_assert(!vstd::is_virtual_base_of_v<int, int>);
static_assert(!vstd::is_virtual_base_of_v<base_a, ambiguous>);
static_assert(!vstd::is_virtual_base_of_v<base_a*, vleft*>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_virtual_base_of<base_a, vleft>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_virtual_base_of<base_a, pub_d>>);
#  if defined(__cpp_lib_is_virtual_base_of)
VLIBCPP_CHECK_BINARY(base_types, base_types, is_virtual_base_of);
#  endif
#endif

#if VLIBCPP_HAS_IS_LAYOUT_COMPATIBLE
struct lc_a
{
    int x;
    double y;
};

struct lc_b
{
    int p;
    double q;
};

struct lc_c
{
    double y;
    int x;
};

enum class lc_enum_int : int
{
    a
};

enum lc_plain_enum : int
{
    lc_pa
};

static_assert(vstd::is_layout_compatible_v<int, int>);
static_assert(vstd::is_layout_compatible_v<int, const int>);
static_assert(vstd::is_layout_compatible_v<volatile int, const int>);
static_assert(!vstd::is_layout_compatible_v<int, unsigned>);
static_assert(!vstd::is_layout_compatible_v<int, long>);
static_assert(!vstd::is_layout_compatible_v<char, signed char>);
static_assert(vstd::is_layout_compatible_v<lc_a, lc_b>);
static_assert(vstd::is_layout_compatible_v<lc_a, const lc_a>);
static_assert(!vstd::is_layout_compatible_v<lc_a, lc_c>);
static_assert(vstd::is_layout_compatible_v<lc_enum_int, lc_plain_enum>);
static_assert(vstd::is_layout_compatible_v<lc_enum_int, lc_enum_int>);
static_assert(!vstd::is_layout_compatible_v<lc_enum_int, unsigned>);
static_assert(vstd::is_layout_compatible_v<int[3], int[3]>);
static_assert(!vstd::is_layout_compatible_v<int[3], int[4]>);
static_assert(vstd::is_layout_compatible_v<int[], int[]>);
static_assert(!vstd::is_layout_compatible_v<int[3], int[]>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_layout_compatible<int, const int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_layout_compatible<int, long>>);
#  if defined(__cpp_lib_is_layout_compatible)
using layout_types = list<int, const int, volatile int, unsigned, long, char, signed char, bool, float, double, void*,
                          int*, int (*)[3], std::nullptr_t, lc_a, lc_b, lc_c, const lc_a, lc_enum_int, lc_plain_enum,
                          unscoped_enum, scoped_enum, scoped_u32, unscoped_u8, int[3], int[4], int[], const int[3], agg,
                          unpadded, standard_layout, base_a, empty, u_plain, u_class, void>;
VLIBCPP_CHECK_BINARY(layout_types, layout_types, is_layout_compatible);
#  endif
#endif

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_BASE_OF
struct pi_base
{
    int x;
};

struct pi_derived : pi_base
{
};

struct pi_two_bases : pi_base, left_a
{
    int y;
};

struct pi_non_standard_layout : pi_base
{
    int a;
    int b;
};

static_assert(vstd::is_pointer_interconvertible_base_of_v<pi_base, pi_derived>);
static_assert(vstd::is_pointer_interconvertible_base_of_v<pi_derived, pi_derived>);
static_assert(vstd::is_pointer_interconvertible_base_of_v<pi_base, const pi_derived>);
static_assert(!vstd::is_pointer_interconvertible_base_of_v<pi_derived, pi_base>);
static_assert(!vstd::is_pointer_interconvertible_base_of_v<int, int>);
static_assert(!vstd::is_pointer_interconvertible_base_of_v<pi_base, poly>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_pointer_interconvertible_base_of<pi_base, pi_derived>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_pointer_interconvertible_base_of<pi_derived, pi_base>>);
#  if defined(__cpp_lib_is_pointer_interconvertible)
using interconvertible_types = list<pi_base, pi_derived, pi_two_bases, pi_non_standard_layout, base_a, pub_d, left_a,
                                    ambiguous, vleft, diamond, empty, agg, poly, concrete, int, const pi_derived>;
VLIBCPP_CHECK_BINARY(interconvertible_types, interconvertible_types, is_pointer_interconvertible_base_of);
#  endif
#endif

} // namespace

int main()
{
    VLIBCPP_TEST((vstd::is_same<int, int>::value));
    VLIBCPP_TEST((!vstd::is_same<int, long>::value));
    VLIBCPP_TEST((vstd::is_base_of<base_a, pub_d> {}));
    VLIBCPP_TEST((vstd::is_convertible<int, long>() == true));
    VLIBCPP_TEST((vstd::is_nothrow_convertible<int, long>::value));

    return vlibcpp_test::report_errors();
}
