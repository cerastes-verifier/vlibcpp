// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The object concepts, movable, copyable, semiregular and regular: against std's over the matrix of types, and against
// hand-written answers with classes that miss exactly one requirement.

#include <vlibcpp/concepts.hpp>
#include "check.hpp"
#include "type_traits_types.hpp"

#include <concepts>
#include <memory>
#include <string>
#include <vector>

namespace concepts_object {

// Move-only, with everything else.
struct movable_only
{
    movable_only() = default;
    movable_only(movable_only&&) = default;
    movable_only& operator=(movable_only&&) = default;
    bool operator==(const movable_only&) const = default;
};

struct no_move_assign
{
    no_move_assign() = default;
    no_move_assign(no_move_assign&&) = default;
    no_move_assign& operator=(no_move_assign&&) = delete;
};

// = returns a value, so swap's assignments are not those of a movable type.
struct odd_assign
{
    odd_assign(const odd_assign&) = default;
    odd_assign operator=(const odd_assign&);
};

struct no_copy_assign
{
    no_copy_assign() = default;
    no_copy_assign(const no_copy_assign&) = default;
    no_copy_assign(no_copy_assign&&) = default;
    no_copy_assign& operator=(const no_copy_assign&) = delete;
    no_copy_assign& operator=(no_copy_assign&&) = default;
};

struct no_copy_construct
{
    no_copy_construct() = default;
    no_copy_construct(const no_copy_construct&) = delete;
    no_copy_construct(no_copy_construct&&) = default;
    no_copy_construct& operator=(const no_copy_construct&) = default;
    no_copy_construct& operator=(no_copy_construct&&) = default;
};

struct no_assign_from_non_const
{
    no_assign_from_non_const() = default;
    no_assign_from_non_const(const no_assign_from_non_const&) = default;
    no_assign_from_non_const& operator=(no_assign_from_non_const&) = delete;
    no_assign_from_non_const& operator=(const no_assign_from_non_const&) = default;
    no_assign_from_non_const& operator=(no_assign_from_non_const&&) = default;
};

struct no_assign_from_const_rvalue
{
    no_assign_from_const_rvalue() = default;
    no_assign_from_const_rvalue(const no_assign_from_const_rvalue&) = default;
    no_assign_from_const_rvalue& operator=(const no_assign_from_const_rvalue&) = default;
    no_assign_from_const_rvalue& operator=(no_assign_from_const_rvalue&&) = default;
    no_assign_from_const_rvalue& operator=(const no_assign_from_const_rvalue&&) = delete;
};

struct no_default
{
    explicit no_default(int);

    bool operator==(const no_default&) const = default;
};

struct with_equality
{
    int x;

    bool operator==(const with_equality&) const = default;
};

} // namespace concepts_object

namespace {

using namespace vlibcpp_test::tt;
using namespace concepts_object;

#if defined(__EDG__)
// Fewer under cerastes's front end, which evaluates the matrix slowly.
using object_types = cat<class_types, list<void, bool, int, const int, volatile int, int&, int&&, int*, std::nullptr_t,
                                           scoped_enum, u_plain, u_nontrivial, int[3], int[], fn_void, int mem::*>>;
#else
using object_types = all_types;
#endif

VLIBCPP_CHECK_FOR_ALL(object_types, vstd::movable<T> == std::movable<T>);
VLIBCPP_CHECK_FOR_ALL(object_types, vstd::copyable<T> == std::copyable<T>);
VLIBCPP_CHECK_FOR_ALL(object_types, vstd::semiregular<T> == std::semiregular<T>);
VLIBCPP_CHECK_FOR_ALL(object_types, vstd::regular<T> == std::regular<T>);

// How many of the four concepts, each of which requires the one before it, T satisfies; -1 if it satisfies one without
// the one before it.
template <typename T>
constexpr int level()
{
    constexpr bool m {vstd::movable<T>};
    constexpr bool c {vstd::copyable<T>};
    constexpr bool s {vstd::semiregular<T>};
    constexpr bool r {vstd::regular<T>};
    return (c && !m) || (s && !c) || (r && !s) ? -1 : int {m} + int {c} + int {s} + int {r};
}

// Regular.
static_assert(level<int>() == 4);
static_assert(level<double>() == 4);
static_assert(level<int*>() == 4);
static_assert(level<fn_void*>() == 4);
static_assert(level<int mem::*>() == 4);
static_assert(level<std::nullptr_t>() == 4);
static_assert(level<scoped_enum>() == 4);
static_assert(level<std::string>() == 4);
static_assert(level<std::vector<int>>() == 4);
static_assert(level<with_equality>() == 4);

// Semiregular: no ==.
static_assert(level<empty>() == 3);
static_assert(level<agg>() == 3);
static_assert(level<u_plain>() == 3);
static_assert(level<poly>() == 3);
static_assert(level<nothrow_special>() == 3);

// Copyable: no default constructor.
static_assert(level<no_default>() == 2);
static_assert(level<implicit_int>() == 2);

// Movable only.
static_assert(level<movable_only>() == 1);
static_assert(vstd::default_initializable<movable_only> && vstd::equality_comparable<movable_only>);
static_assert(level<move_only>() == 1);
static_assert(level<std::unique_ptr<int>>() == 1);
static_assert(level<no_copy_construct>() == 1);
static_assert(level<no_copy_assign>() == 1);
static_assert(level<no_assign_from_non_const>() == 1);
static_assert(level<no_assign_from_const_rvalue>() == 1);
static_assert(vstd::copy_constructible<no_copy_assign>);
static_assert(vstd::copy_constructible<no_assign_from_non_const>);
static_assert(vstd::copy_constructible<no_assign_from_const_rvalue>);

// Not even movable.
static_assert(level<void>() == 0);
static_assert(level<int&>() == 0); // move constructible, assignable and swappable, but not an object
static_assert(vstd::move_constructible<int&> && vstd::assignable_from<int&, int&> && vstd::swappable<int&>);
static_assert(level<int&&>() == 0);
static_assert(level<const int>() == 0);
static_assert(level<volatile agg>() == 0);
static_assert(level<int[3]>() == 0);
static_assert(vstd::swappable<int[3]>);
static_assert(level<int[]>() == 0);
static_assert(level<fn_void>() == 0);
static_assert(level<del_copy>() == 0);
static_assert(level<with_ref>() == 0);
static_assert(level<with_const>() == 0);
static_assert(level<abstract>() == 0);
static_assert(level<throwing>() == 0);
static_assert(level<no_move_assign>() == 0);
static_assert(level<odd_assign>() == 0);
static_assert(vstd::copy_constructible<odd_assign> && vstd::is_copy_assignable_v<odd_assign>);

// A closure without a capture is regular: C++20 gives it a default constructor and an assignment, and == compares the
// pointers to functions that two of them convert to.  With a capture it is only copy constructible.
constexpr auto stateless {[] { return 1; }};
constexpr auto stateful {[n = 1] { return n; }};
static_assert(level<vstd::remove_const_t<decltype(stateless)>>() == 4);
static_assert(level<vstd::remove_const_t<decltype(stateful)>>() == 0);
static_assert(vstd::copy_constructible<vstd::remove_const_t<decltype(stateful)>>);

} // namespace

TEST(concepts_object, levels)
{
    CHECK_EQ_INT(level<int>(), 4);
    CHECK_EQ_INT(level<agg>(), 3);
    CHECK_EQ_INT(level<no_default>(), 2);
    CHECK_EQ_INT(level<movable_only>(), 1);
    CHECK_EQ_INT(level<del_copy>(), 0);
    CHECK_EQ_INT(stateless() + stateful(), 2);
}
