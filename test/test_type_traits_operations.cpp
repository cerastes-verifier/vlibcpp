// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The traits of what a type can do (constructible, assignable, destructible, swappable, with their trivially and
// nothrow forms), against std's over the matrix of types, and against hand-written answers.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>
#include <version>

// A class whose swap is found by ADL, and a class whose ADL swap is not found.
namespace adl {

struct swappable_by_adl
{
    int v;
};

void swap(swappable_by_adl& a, swappable_by_adl& b) noexcept
{
    const int t {a.v};
    a.v = b.v;
    b.v = t;
}

struct swappable_by_adl_throwing
{
    int v;
};

void swap(swappable_by_adl_throwing&, swappable_by_adl_throwing&) noexcept(false)
{
}

struct not_swappable_at_all
{
    not_swappable_at_all(const not_swappable_at_all&) = delete;
    not_swappable_at_all& operator=(const not_swappable_at_all&) = delete;
};

struct swap_deleted
{
};

void swap(swap_deleted&, swap_deleted&) = delete;

} // namespace adl

namespace {

using namespace vlibcpp_test::tt;

#if defined(__EDG__)
// Fewer under cerastes's front end, which evaluates the matrix slowly.
using op_types = list<void, int, const int, int&, int&&, int*, void*, std::nullptr_t, agg, poly, abstract, del_default,
                      del_copy, move_only, del_dtor, priv_dtor, throwing, nothrow_special, explicit_int, implicit_int,
                      tc_not_trivial, not_trivially_copyable, std::string, int[3], int[], void(), void (&)(),
                      unscoped_enum, scoped_enum, u_plain>;
#else
using op_types = all_types;
#endif


// Unary traits on every type.
#define CHECK_OPERATION_UNARY(NAME) VLIBCPP_CHECK_UNARY(op_types, NAME)

CHECK_OPERATION_UNARY(is_default_constructible);
CHECK_OPERATION_UNARY(is_copy_constructible);
CHECK_OPERATION_UNARY(is_move_constructible);
CHECK_OPERATION_UNARY(is_copy_assignable);
CHECK_OPERATION_UNARY(is_move_assignable);
CHECK_OPERATION_UNARY(is_destructible);
CHECK_OPERATION_UNARY(is_trivially_default_constructible);
CHECK_OPERATION_UNARY(is_trivially_copy_constructible);
CHECK_OPERATION_UNARY(is_trivially_move_constructible);
CHECK_OPERATION_UNARY(is_trivially_copy_assignable);
CHECK_OPERATION_UNARY(is_trivially_move_assignable);
CHECK_OPERATION_UNARY(is_trivially_destructible);
CHECK_OPERATION_UNARY(is_nothrow_default_constructible);
CHECK_OPERATION_UNARY(is_nothrow_copy_constructible);
CHECK_OPERATION_UNARY(is_nothrow_move_constructible);
CHECK_OPERATION_UNARY(is_nothrow_copy_assignable);
CHECK_OPERATION_UNARY(is_nothrow_move_assignable);
CHECK_OPERATION_UNARY(is_nothrow_destructible);
CHECK_OPERATION_UNARY(is_swappable);
CHECK_OPERATION_UNARY(is_nothrow_swappable);

// The constructible and assignable traits with arguments.
#define CHECK_CONSTRUCTIBLE(NAME)                                                                                       \
    VLIBCPP_CHECK_FOR_ALL(                                                                                              \
        op_types, vstd::NAME##_v<T> == std::NAME##_v<T> && vstd::NAME##_v<T, int> == std::NAME##_v<T, int> &&          \
                       vstd::NAME##_v<T, int, int> == std::NAME##_v<T, int, int> &&                                     \
                       vstd::NAME##_v<T, T> == std::NAME##_v<T, T> &&                                                   \
                       vstd::NAME##_v<T, lref<T>> == std::NAME##_v<T, lref<T>> &&                                                 \
                       vstd::NAME##_v<T, rref<T>> == std::NAME##_v<T, rref<T>> &&                                               \
                       vstd::NAME##_v<T, clref<T>> == std::NAME##_v<T, clref<T>> &&                                     \
                       vstd::NAME##_v<T, std::nullptr_t> == std::NAME##_v<T, std::nullptr_t> &&                         \
                       vstd::NAME##_v<T, const char*> == std::NAME##_v<T, const char*> &&                               \
                       vstd::NAME<T, int>::value == std::NAME<T, int>::value &&                                         \
                       std::is_base_of_v<vstd::bool_constant<std::NAME##_v<T, rref<T>>>, vstd::NAME<T, rref<T>>>)

CHECK_CONSTRUCTIBLE(is_constructible);
CHECK_CONSTRUCTIBLE(is_trivially_constructible);
CHECK_CONSTRUCTIBLE(is_nothrow_constructible);

#define CHECK_ASSIGNABLE(NAME)                                                                                          \
    VLIBCPP_CHECK_FOR_ALL(op_types, vstd::NAME##_v<T, int> == std::NAME##_v<T, int> &&                                  \
                                         vstd::NAME##_v<T, T> == std::NAME##_v<T, T> &&                                 \
                                         vstd::NAME##_v<T, lref<T>> == std::NAME##_v<T, lref<T>> &&                               \
                                         vstd::NAME##_v<T, rref<T>> == std::NAME##_v<T, rref<T>> &&                             \
                                         vstd::NAME##_v<T, clref<T>> == std::NAME##_v<T, clref<T>> &&                   \
                                         vstd::NAME##_v<lref<T>, T> == std::NAME##_v<lref<T>, T> &&                               \
                                         vstd::NAME##_v<lref<T>, int> == std::NAME##_v<lref<T>, int> &&                           \
                                         vstd::NAME##_v<lref<T>, clref<T>> == std::NAME##_v<lref<T>, clref<T>> &&                 \
                                         vstd::NAME##_v<rref<T>, T> == std::NAME##_v<rref<T>, T> &&                             \
                                         vstd::NAME<T, int>::value == std::NAME<T, int>::value &&                       \
                                         std::is_base_of_v<vstd::bool_constant<std::NAME##_v<lref<T>, T>>,                   \
                                                           vstd::NAME<lref<T>, T>>)

CHECK_ASSIGNABLE(is_assignable);
CHECK_ASSIGNABLE(is_trivially_assignable);
CHECK_ASSIGNABLE(is_nothrow_assignable);

// Pairs.
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_constructible);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_trivially_constructible);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_nothrow_constructible);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_assignable);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_trivially_assignable);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_nothrow_assignable);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_swappable_with);
VLIBCPP_CHECK_BINARY(pair_types, pair_types, is_nothrow_swappable_with);

// The swappable traits of the types with an ADL swap.
static_assert(vstd::is_swappable_v<adl::swappable_by_adl>);
static_assert(vstd::is_nothrow_swappable_v<adl::swappable_by_adl>);
static_assert(vstd::is_swappable_with_v<adl::swappable_by_adl&, adl::swappable_by_adl&>);
static_assert(vstd::is_nothrow_swappable_with_v<adl::swappable_by_adl&, adl::swappable_by_adl&>);
static_assert(!vstd::is_swappable_with_v<adl::swappable_by_adl, adl::swappable_by_adl>);
static_assert(!vstd::is_swappable_with_v<adl::swappable_by_adl&, int&>);
static_assert(vstd::is_swappable_v<adl::swappable_by_adl_throwing>);
static_assert(!vstd::is_nothrow_swappable_v<adl::swappable_by_adl_throwing>);
static_assert(!vstd::is_nothrow_swappable_with_v<adl::swappable_by_adl_throwing&, adl::swappable_by_adl_throwing&>);
static_assert(!vstd::is_swappable_v<adl::not_swappable_at_all>);
static_assert(!vstd::is_nothrow_swappable_v<adl::not_swappable_at_all>);
static_assert(!vstd::is_swappable_v<adl::swap_deleted>);
static_assert(!vstd::is_nothrow_swappable_v<adl::swap_deleted>);
static_assert(vstd::is_swappable_v<int>);
static_assert(vstd::is_nothrow_swappable_v<int>);
static_assert(vstd::is_swappable_v<int[3]>);
static_assert(vstd::is_nothrow_swappable_v<int[3]>);
static_assert(vstd::is_swappable_v<adl::swappable_by_adl[2]>);
static_assert(vstd::is_swappable_v<std::string>);
static_assert(vstd::is_nothrow_swappable_v<std::string>);
static_assert(vstd::is_swappable_v<std::unique_ptr<int>>);
static_assert(!vstd::is_swappable_v<void>);
static_assert(!vstd::is_swappable_v<int[]>);
static_assert(!vstd::is_swappable_v<void()>);
static_assert(!vstd::is_swappable_v<const int>);
static_assert(vstd::is_swappable_with_v<int&, int&>);
static_assert(!vstd::is_swappable_with_v<int&, long&>);
static_assert(!vstd::is_swappable_with_v<const int&, const int&>);
static_assert(vstd::is_swappable_with_v<std::string&, std::string&>);
static_assert(vstd::is_swappable_v<move_only>);
static_assert(!vstd::is_swappable_v<del_copy>);
static_assert(vstd::is_swappable_v<throwing>);
static_assert(!vstd::is_nothrow_swappable_v<throwing>);
static_assert(vstd::is_nothrow_swappable_v<nothrow_special>);

// Hand-written answers for the special members.
static_assert(vstd::is_default_constructible_v<int>);
static_assert(vstd::is_default_constructible_v<const int> == std::is_default_constructible_v<const int>);
static_assert(!vstd::is_default_constructible_v<void>);
static_assert(!vstd::is_default_constructible_v<int&>);
static_assert(!vstd::is_default_constructible_v<int[]>);
static_assert(vstd::is_default_constructible_v<int[3]>);
static_assert(!vstd::is_default_constructible_v<del_default>);
static_assert(!vstd::is_default_constructible_v<abstract>);
static_assert(!vstd::is_default_constructible_v<explicit_int>);
static_assert(!vstd::is_default_constructible_v<void()>);
static_assert(vstd::is_copy_constructible_v<int>);
static_assert(vstd::is_copy_constructible_v<int&>);
static_assert(!vstd::is_copy_constructible_v<int&&>);
static_assert(!vstd::is_copy_constructible_v<void>);
static_assert(!vstd::is_copy_constructible_v<del_copy>);
static_assert(!vstd::is_copy_constructible_v<move_only>);
static_assert(!vstd::is_copy_constructible_v<void()>);
static_assert(!vstd::is_copy_constructible_v<int[3]>);
static_assert(vstd::is_move_constructible_v<move_only>);
static_assert(vstd::is_move_constructible_v<int&>);
static_assert(vstd::is_move_constructible_v<int&&>);
static_assert(vstd::is_move_constructible_v<del_copy> == std::is_move_constructible_v<del_copy>);
static_assert(vstd::is_move_constructible_v<const int>);
static_assert(!vstd::is_move_constructible_v<abstract>);
static_assert(vstd::is_copy_assignable_v<int>);
static_assert(!vstd::is_copy_assignable_v<const int>);
static_assert(!vstd::is_copy_assignable_v<void>);
static_assert(!vstd::is_copy_assignable_v<del_copy>);
static_assert(!vstd::is_copy_assignable_v<move_only>);
static_assert(vstd::is_move_assignable_v<move_only>);
static_assert(!vstd::is_move_assignable_v<with_const>);
static_assert(!vstd::is_move_assignable_v<with_ref>);
static_assert(vstd::is_destructible_v<int>);
static_assert(vstd::is_destructible_v<int&>);
static_assert(vstd::is_destructible_v<int[3]>);
static_assert(!vstd::is_destructible_v<int[]>);
static_assert(!vstd::is_destructible_v<void>);
static_assert(!vstd::is_destructible_v<void()>);
static_assert(!vstd::is_destructible_v<del_dtor>);
static_assert(!vstd::is_destructible_v<priv_dtor>);
static_assert(vstd::is_destructible_v<vdtor>);
static_assert(vstd::is_nothrow_destructible_v<int>);
static_assert(vstd::is_nothrow_destructible_v<vdtor>);
static_assert(!vstd::is_nothrow_destructible_v<throwing>);
static_assert(vstd::is_trivially_destructible_v<agg>);
static_assert(!vstd::is_trivially_destructible_v<vdtor>);
static_assert(!vstd::is_trivially_destructible_v<std::string>);
static_assert(vstd::is_trivially_default_constructible_v<agg>);
static_assert(!vstd::is_trivially_default_constructible_v<tc_not_trivial>);
static_assert(vstd::is_trivially_copy_constructible_v<tc_not_trivial>);
static_assert(vstd::is_trivially_move_constructible_v<tc_not_trivial>);
static_assert(vstd::is_trivially_copy_assignable_v<tc_not_trivial>);
static_assert(!vstd::is_trivially_copy_constructible_v<not_trivially_copyable>);
static_assert(vstd::is_nothrow_default_constructible_v<int>);
static_assert(!vstd::is_nothrow_default_constructible_v<throwing>);
static_assert(vstd::is_nothrow_default_constructible_v<nothrow_special>);
static_assert(vstd::is_nothrow_copy_constructible_v<nothrow_special>);
static_assert(vstd::is_nothrow_move_constructible_v<nothrow_special>);
static_assert(!vstd::is_nothrow_move_constructible_v<throwing>);
static_assert(vstd::is_nothrow_move_assignable_v<nothrow_special>);
static_assert(!vstd::is_nothrow_copy_assignable_v<throwing>);
static_assert(vstd::is_nothrow_move_constructible_v<std::string>);
static_assert(vstd::is_nothrow_move_constructible_v<std::unique_ptr<int>>);

static_assert(vstd::is_constructible_v<int>);
static_assert(vstd::is_constructible_v<int, int>);
static_assert(vstd::is_constructible_v<int, double>);
static_assert(!vstd::is_constructible_v<int, int, int>);
#if !defined(__EDG__) // cerastes's front end has no parenthesized initialization of aggregates (P0960R3)
static_assert(vstd::is_constructible_v<agg, int, double>);
#endif
static_assert(vstd::is_constructible_v<agg, int> == std::is_constructible_v<agg, int>);
static_assert(vstd::is_constructible_v<explicit_int, int>);
static_assert(vstd::is_constructible_v<implicit_int, long>);
static_assert(!vstd::is_constructible_v<implicit_int, const char*>);
static_assert(vstd::is_constructible_v<int&, int&>);
static_assert(!vstd::is_constructible_v<int&, int>);
static_assert(vstd::is_constructible_v<const int&, int>);
static_assert(vstd::is_constructible_v<int&&, int>);
static_assert(!vstd::is_constructible_v<int&&, int&>);
static_assert(!vstd::is_constructible_v<void, void>);
static_assert(!vstd::is_constructible_v<void>);
static_assert(!vstd::is_constructible_v<int[], int>);
static_assert(vstd::is_constructible_v<std::string, const char*>);
static_assert(vstd::is_constructible_v<std::string, std::size_t, char>);
static_assert(!vstd::is_constructible_v<abstract>);
static_assert(vstd::is_constructible_v<base_a, pub_d>);
static_assert(!vstd::is_constructible_v<priv_d, base_a>);
static_assert(vstd::is_constructible_v<int*, std::nullptr_t>);
static_assert(!vstd::is_constructible_v<int*, int>);
static_assert(vstd::is_nothrow_constructible_v<nothrow_from_int, int>);
static_assert(!vstd::is_nothrow_constructible_v<implicit_int, int>);
static_assert(vstd::is_nothrow_constructible_v<int, double>);
static_assert(vstd::is_trivially_constructible_v<int, int>);
static_assert(vstd::is_trivially_constructible_v<agg, const agg&>);
static_assert(!vstd::is_trivially_constructible_v<implicit_int, int>);
static_assert(vstd::is_assignable_v<int&, int>);
static_assert(!vstd::is_assignable_v<int, int>);
static_assert(!vstd::is_assignable_v<int&&, int>);
static_assert(vstd::is_assignable_v<int&, double>);
static_assert(!vstd::is_assignable_v<const int&, int>);
static_assert(vstd::is_assignable_v<std::string&, const char*>);
static_assert(vstd::is_assignable_v<agg&, agg>);
static_assert(vstd::is_assignable_v<agg, agg>);
static_assert(!vstd::is_assignable_v<int*&, int>);
static_assert(vstd::is_nothrow_assignable_v<int&, int>);
static_assert(vstd::is_trivially_assignable_v<int&, int>);
static_assert(!vstd::is_trivially_assignable_v<std::string&, std::string>);

} // namespace

int main()
{
    // The swap of the standard, found through the swappable traits' context, works as the traits say.
    adl::swappable_by_adl a {1};
    adl::swappable_by_adl b {2};

    using std::swap;
    swap(a, b);
    VLIBCPP_TEST_EQ(a.v, 2);
    VLIBCPP_TEST_EQ(b.v, 1);
    VLIBCPP_TEST(vstd::is_swappable<adl::swappable_by_adl>::value);
    VLIBCPP_TEST(vstd::is_nothrow_swappable<adl::swappable_by_adl> {});
    VLIBCPP_TEST(!vstd::is_swappable<adl::not_swappable_at_all>::value);

    return vlibcpp_test::report_errors();
}
