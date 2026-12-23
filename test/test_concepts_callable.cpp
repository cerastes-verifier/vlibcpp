// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The callable concepts, invocable, regular_invocable, predicate, relation, equivalence_relation and
// strict_weak_order: against std's over the matrix of types and over a list of callables, and against hand-written
// answers.

#include <vlibcpp/concepts.hpp>
#include "check.hpp"
#include "type_traits_types.hpp"

#include <concepts>
#include <functional>
#include <memory>
#include <string>

namespace {

using namespace vlibcpp_test::tt;

// Results that are, and that are not, boolean-testable.
struct implicit_bool
{
    operator bool() const;
};

struct explicit_bool
{
    explicit operator bool() const;
};

struct bool_without_not
{
    operator bool() const;
    void operator!() const;
};

// Callable only as the value category that its name says.
struct lvalue_only
{
    bool operator()(int) &;
};

struct rvalue_only
{
    bool operator()(int) &&;
};

struct const_callable
{
    bool operator()(int) const;
};

struct non_const_callable
{
    bool operator()(int);
};

struct takes_move_only
{
    bool operator()(move_only) const;
};

// Compares int with agg in one order only.
struct int_then_agg
{
    bool operator()(int, int) const;
    bool operator()(const agg&, const agg&) const;
    bool operator()(int, const agg&) const;
};

struct int_and_agg : int_then_agg
{
    using int_then_agg::operator();
    bool operator()(const agg&, int) const;
};

// Everything but two agg.
struct no_agg_agg
{
    bool operator()(int, int) const;
    bool operator()(int, const agg&) const;
    bool operator()(const agg&, int) const;
};

struct member
{
    bool flag;

    bool test(int) const;
};

#if defined(__EDG__)
// Fewer under cerastes's front end, which evaluates the products slowly.
using callables = list<bool (*)(int), explicit_bool (*)(int), lvalue_only, rvalue_only, takes_move_only, int_then_agg,
                       int_and_agg, no_agg_agg, bool member::*, std::less<>, int, void>;

using arguments = list<int, agg, move_only, const member&, void>;
#else
using callables = list<bool (*)(int), bool (&)(int), bool(int), void (*)(int), int (*)(int, int),
                       bool (*)(int, int) noexcept, implicit_bool (*)(int), explicit_bool (*)(int), lvalue_only,
                       lvalue_only&, rvalue_only, rvalue_only&, const_callable, const const_callable&,
                       non_const_callable, const non_const_callable&, takes_move_only, int_then_agg, int_and_agg,
                       no_agg_agg, bool member::*, bool (member::*)(int) const, std::less<>, std::equal_to<int>,
                       std::less<std::string>, std::reference_wrapper<const_callable>, int, void, agg, abstract>;

using arguments = list<int, int&, double, agg, const agg&, move_only, move_only&, member, const member&, member*,
                       std::unique_ptr<member>, std::string, const char*, void, int*>;
#endif

VLIBCPP_CHECK_FOR_ALL(callables, vstd::invocable<T> == std::invocable<T>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, arguments, vstd::invocable<T, U> == std::invocable<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, arguments, vstd::regular_invocable<T, U> == vstd::invocable<T, U>);
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, arguments, vstd::predicate<T, U> == std::predicate<T, U>);
VLIBCPP_CHECK_FOR_ALL_TRIPLES(callables, arguments, arguments, vstd::invocable<T, U, V> == std::invocable<T, U, V>);
VLIBCPP_CHECK_FOR_ALL_TRIPLES(callables, arguments, arguments, vstd::relation<T, U, V> == std::relation<T, U, V>);
VLIBCPP_CHECK_FOR_ALL_TRIPLES(callables, arguments, arguments,
                              vstd::equivalence_relation<T, U, V> == vstd::relation<T, U, V> &&
                                  vstd::strict_weak_order<T, U, V> == vstd::relation<T, U, V>);

// invocable and regular_invocable
static_assert(vstd::invocable<void (*)()>);
static_assert(vstd::invocable<void()>);
static_assert(vstd::invocable<void (&)(int), char>);
static_assert(vstd::invocable<void (*)(...), int, agg, int*>);
static_assert(!vstd::invocable<void (*)(...), void>); // not std's: true with libstdc++ 16, an error with libc++ 21
static_assert(!vstd::invocable<void (*)(), int>);
static_assert(!vstd::invocable<void (*)(int)>);
static_assert(!vstd::invocable<void (*)(int), int*>);
static_assert(!vstd::invocable<int>);
static_assert(!vstd::invocable<void>);
static_assert(!vstd::invocable<agg, int>);
static_assert(vstd::invocable<lvalue_only&, int>);
static_assert(!vstd::invocable<lvalue_only, int>);
static_assert(vstd::invocable<rvalue_only, int>);
static_assert(!vstd::invocable<rvalue_only&, int>);
static_assert(vstd::invocable<const const_callable&, int>);
static_assert(!vstd::invocable<const non_const_callable&, int>);
static_assert(vstd::invocable<takes_move_only, move_only>);
static_assert(!vstd::invocable<takes_move_only, move_only&>);
static_assert(vstd::regular_invocable<const_callable, int>);
static_assert(!vstd::regular_invocable<const_callable, agg>);

// A pointer to a member is called on an object, a pointer to it, or a std::reference_wrapper.
static_assert(vstd::invocable<bool member::*, member>);
static_assert(vstd::invocable<bool member::*, const member*>);
static_assert(vstd::invocable<bool member::*, std::unique_ptr<member>>);
static_assert(vstd::invocable<bool (member::*)(int) const, member&, int>);
static_assert(vstd::invocable<bool (member::*)(int) const, std::reference_wrapper<member>, int>);
static_assert(!vstd::invocable<bool member::*, agg>);
static_assert(!vstd::invocable<bool member::*>);
static_assert(!vstd::invocable<bool (member::*)(int) const, member&>);

// predicate: the result is boolean-testable.
static_assert(vstd::predicate<bool (*)()>);
static_assert(vstd::predicate<const_callable, int>);
static_assert(vstd::predicate<int (*)(int), int>);
static_assert(vstd::predicate<int* (*)()>);
static_assert(vstd::predicate<const bool& (*)()>);
static_assert(vstd::predicate<implicit_bool (*)()>);
static_assert(vstd::predicate<bool member::*, member&>);
static_assert(vstd::predicate<bool (member::*)(int) const, member*, int>);
static_assert(!vstd::predicate<const_callable, agg>);
static_assert(!vstd::predicate<void (*)()>);
static_assert(!vstd::predicate<agg (*)()>);
static_assert(!vstd::predicate<scoped_enum (*)()>);
static_assert(vstd::invocable<explicit_bool (*)()>);
static_assert(!vstd::predicate<explicit_bool (*)()>);
static_assert(vstd::invocable<bool_without_not (*)()>);
static_assert(!vstd::predicate<bool_without_not (*)()>);

// relation, equivalence_relation and strict_weak_order: a predicate of the two types in all four orders.
#define CHECK_RELATION(ANSWER, ...)                                      \
    static_assert(vstd::relation<__VA_ARGS__> == (ANSWER));              \
    static_assert(vstd::equivalence_relation<__VA_ARGS__> == (ANSWER));  \
    static_assert(vstd::strict_weak_order<__VA_ARGS__> == (ANSWER))

CHECK_RELATION(true, bool (*)(int, int), int, int);
CHECK_RELATION(true, bool (*)(int, int), int, long);
CHECK_RELATION(true, int (*)(int, int), int, int);
CHECK_RELATION(true, std::less<>, int, double);
CHECK_RELATION(true, std::equal_to<std::string>, std::string, const char*);
CHECK_RELATION(true, int_and_agg, int, agg);
CHECK_RELATION(true, int_and_agg, agg, int);
CHECK_RELATION(true, int_then_agg, int, int);
CHECK_RELATION(true, int_then_agg, agg, agg);
CHECK_RELATION(false, int_then_agg, int, agg); // not agg, int
CHECK_RELATION(false, int_then_agg, agg, int);
CHECK_RELATION(true, no_agg_agg, int, int);
CHECK_RELATION(false, no_agg_agg, int, agg); // not agg, agg
CHECK_RELATION(false, no_agg_agg, agg, int);
CHECK_RELATION(false, bool (*)(int), int, int);
CHECK_RELATION(false, void (*)(int, int), int, int);
CHECK_RELATION(false, explicit_bool (*)(int, int), int, int);
CHECK_RELATION(false, std::less<>, int, int*);
CHECK_RELATION(false, int, int, int);

// Functions constrained with the concepts, which take closures.
template <typename F>
    requires vstd::predicate<F&, int>
constexpr int count_below(int n, F f)
{
    int count {0};
    for (int i {0}; i < n; ++i)
    {
        if (f(i))
        {
            ++count;
        }
    }
    return count;
}

template <typename T, vstd::strict_weak_order<T, T> Less>
constexpr T smaller(T a, T b, Less less)
{
    return less(b, a) ? b : a;
}

static_assert(count_below(10, [](int i) { return i % 2 == 0; }) == 5);

} // namespace

TEST(concepts_callable, closures)
{
    int calls {0};
    const int odd {count_below(5, [&calls](int i) mutable { ++calls; return i % 2 != 0; })};
    CHECK_EQ_INT(odd, 2);
    CHECK_EQ_INT(calls, 5);
    CHECK_EQ_INT(smaller(3, 2, [](int a, int b) { return a < b; }), 2);
    CHECK_EQ_INT(smaller(3, 2, std::greater<> {}), 3);

    const auto two {[](int, int) { return true; }};
    CHECK((!vstd::predicate<decltype(two), int>));
    CHECK((vstd::relation<decltype(two), int, char>));
}
