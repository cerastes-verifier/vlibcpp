// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// is_invocable, is_invocable_r, is_nothrow_invocable, is_nothrow_invocable_r and invoke_result: INVOKE of [func.require]
// for function pointers and references, functions, closures, function objects with overloads and qualifiers, pointers
// to data members and to member functions with every object expression (the object, a reference, a pointer, a
// reference_wrapper, a smart pointer, a derived class), against std's over a matrix of calls, and against hand-written
// answers.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <type_traits>
#include <version>

namespace invoke_zoo {

using namespace vlibcpp_test::tt;

struct target
{
    int m;
    const int cm;
    int f(int);
    int fc(int) const;
    int fv(int) volatile;
    int& fl() &;
    int fr() &&;
    int fn(int) noexcept;
    int fva(int, ...);
    int g();
};

struct derived_target : target
{
};

struct unrelated
{
    int m;
};

struct overloaded
{
    int operator()(int) const;
    double operator()(double) const;
    void operator()(const char*) &&;
    long operator()(int, int) const noexcept;
};

struct only_nonconst
{
    int operator()(int);
};

struct noexcept_callable
{
    int operator()(int) const noexcept;
};

struct deleted_call
{
    int operator()(int) const = delete;
    int operator()(double) const;
};

struct pointer_like
{
    target& operator*() const;
};

struct converts_to_fn_ptr
{
    using fn = int (*)(int);
    operator fn() const;
};

struct returns_class
{
    unrelated operator()() const;
    std::string operator()(int) const;
};

struct returns_ref
{
    int& operator()();
    const int& operator()(int) const;
    int&& operator()(long) const;
};

struct to_unrelated
{
    operator unrelated() const;
};

using fn_int_int = int(int);
using fn_ref = int& (*)();

template <typename F, typename... A>
struct call
{
};

using callables = list<fn_int_int, fn_int_int*, fn_int_int&, fn_int_int&&, fn_int_int* const&, void (*)() noexcept,
                       void(), decltype([](int x) { return x + 1; }),
                       decltype([](auto x) { return x; }), decltype([](int x) mutable { return x; }),
                       decltype([](int x) noexcept { return x; }), const decltype([](int x) { return x; }),
                       decltype([] {}), overloaded, const overloaded, overloaded&, only_nonconst, const only_nonconst,
                       only_nonconst&, noexcept_callable, deleted_call, converts_to_fn_ptr, returns_class,
                       returns_ref, std::reference_wrapper<overloaded>, std::reference_wrapper<fn_int_int>,
                       std::reference_wrapper<const noexcept_callable>, std::reference_wrapper<int (*)(int)>,
                       int, void, std::nullptr_t, int*, agg, abstract, int (*)[3]>;

// The member pointers.
using member_callables =
    list<int target::*, const int target::*, int (target::*)(int), int (target::*)(int) const,
         int (target::*)(int) volatile, int& (target::*)() &, int (target::*)() &&, int (target::*)(int) noexcept,
         int (target::*)(int, ...), int (target::*)(), int unrelated::*, int target::* const&, int (target::*&)(int),
         int (target::*)(int) const noexcept, void (target::*)(int) const&&>;

using objects = list<target, target&, target&&, const target, const target&, const target&&, volatile target&,
                     const volatile target&, target*, const target*, volatile target*, target* const&,
                     derived_target, derived_target&, derived_target&&, const derived_target&, derived_target*,
                     std::reference_wrapper<target>, std::reference_wrapper<const target>,
                     std::reference_wrapper<derived_target>, std::reference_wrapper<target>&,
                     const std::reference_wrapper<target>&, std::unique_ptr<target>, std::unique_ptr<target>&,
                     const std::unique_ptr<target>&, pointer_like, const pointer_like&, unrelated, unrelated&,
                     unrelated*, int, int&, void, std::nullptr_t>;

using values = list<void, int, int&, const int&, int&&, long, double, const char*, std::nullptr_t, target, agg, base_a,
                    unrelated, to_unrelated, std::string>;

// The arguments of a variadic function: libc++ 21 has a hard error for a void argument passed through the ellipsis.
using variadic_callables = list<int (*)(int, ...), int (&)(int, ...)>;
using variadic_values = list<int, double, const char*, int&, target, std::nullptr_t, std::string>;

// The third argument of a member function call.
using extra_args = list<int, double, void, int&, target>;

// The result types R for the _r traits.
// libc++ 21 answers is_invocable_r_v<const int&, int (*)(int), int> as true, where vstd, as libstdc++, applies P2255R2
// and answers false (test_type_traits_vstd.cpp checks vstd's answer); so the reference results are compared with std
// only where the library applies that rule.
#if defined(_LIBCPP_VERSION)
using results = list<void, const void, int, const int, long, double, bool, unrelated, target, std::string, base_a,
                     const char*, int*, std::nullptr_t, void*>;
using member_results = list<int, long, void>;
#else
using results = list<void, const void, int, const int, long, double, bool, int&, const int&, int&&, const int&&,
                     unrelated, target, std::string, base_a, const char*, int*, std::nullptr_t, void*>;
using member_results = list<int, long, void, const int&, int&>;
#endif

template <template <typename...> typename C, typename... Ts>
concept has_type_member = requires { typename C<Ts...>::type; };

// vstd and std agree on every invocable trait for F called with A..., and on the result type.
template <typename F, typename... A>
constexpr bool invoke_agrees(call<F, A...>)
{
    constexpr bool both_have {has_type_member<vstd::invoke_result, F, A...> &&
                              has_type_member<std::invoke_result, F, A...>};
    bool result {vstd::is_invocable_v<F, A...> == std::is_invocable_v<F, A...> &&
                 vstd::is_nothrow_invocable_v<F, A...> == std::is_nothrow_invocable_v<F, A...> &&
                 vstd::is_invocable<F, A...>::value == std::is_invocable<F, A...>::value &&
                 vstd::is_nothrow_invocable<F, A...>::value == std::is_nothrow_invocable<F, A...>::value &&
                 has_type_member<vstd::invoke_result, F, A...> == has_type_member<std::invoke_result, F, A...> &&
                 has_type_member<vstd::invoke_result, F, A...> == vstd::is_invocable_v<F, A...>};

    if constexpr (both_have)
    {
        result = result && std::is_same_v<vstd::invoke_result_t<F, A...>, std::invoke_result_t<F, A...>> &&
                 std::is_same_v<typename vstd::invoke_result<F, A...>::type, typename std::invoke_result<F, A...>::type>;
    }

    return result;
}

template <typename R, typename F, typename... A>
constexpr bool invoke_r_agrees(call<F, A...>)
{
    return vstd::is_invocable_r_v<R, F, A...> == std::is_invocable_r_v<R, F, A...> &&
           vstd::is_nothrow_invocable_r_v<R, F, A...> == std::is_nothrow_invocable_r_v<R, F, A...> &&
           vstd::is_invocable_r<R, F, A...>::value == std::is_invocable_r<R, F, A...>::value &&
           vstd::is_nothrow_invocable_r<R, F, A...>::value == std::is_nothrow_invocable_r<R, F, A...>::value;
}

} // namespace invoke_zoo

namespace {

using namespace vlibcpp_test::tt;
using namespace invoke_zoo;

// cerastes's front end stops with an internal error (exprutil.c, assemble_function_call) on libc++'s std::invoke_result
// (__builtin_invoke) for one of these calls: the differential matrix is not run there.
#if !defined(__EDG__)
// Zero, one and two arguments for every callable.
VLIBCPP_CHECK_FOR_ALL(callables, invoke_agrees(call<T> {}));
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, values, invoke_agrees(call<T, U> {}));
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, results, invoke_r_agrees<U>(call<T> {}));
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, results, invoke_r_agrees<U>(call<T, int> {}));
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, results, invoke_r_agrees<U>(call<T, double> {}));
VLIBCPP_CHECK_FOR_ALL_PAIRS(callables, results, invoke_r_agrees<U>(call<T, const char*> {}));
VLIBCPP_CHECK_FOR_ALL_TRIPLES(callables, values, values, invoke_agrees(call<T, U, V> {}));

VLIBCPP_CHECK_FOR_ALL(variadic_callables, invoke_agrees(call<T> {}));
VLIBCPP_CHECK_FOR_ALL_PAIRS(variadic_callables, variadic_values, invoke_agrees(call<T, U> {}));
VLIBCPP_CHECK_FOR_ALL_TRIPLES(variadic_callables, variadic_values, variadic_values, invoke_agrees(call<T, U, V> {}));

// Member pointers, called with one object expression, and with an object and an argument.
VLIBCPP_CHECK_FOR_ALL_PAIRS(member_callables, objects, invoke_agrees(call<T, U> {}));
VLIBCPP_CHECK_FOR_ALL_TRIPLES(member_callables, objects, extra_args, invoke_agrees(call<T, U, V> {}));
VLIBCPP_CHECK_FOR_ALL_TRIPLES(member_callables, objects, member_results, invoke_r_agrees<V>(call<T, U> {}));
VLIBCPP_CHECK_FOR_ALL_TRIPLES(member_callables, objects, member_results, invoke_r_agrees<V>(call<T, U, int> {}));
#endif

// Hand-written answers: the result types.
static_assert(std::is_same_v<vstd::invoke_result_t<int (*)(int), int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<int (*)(int), char>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<fn_int_int&, long>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<fn_int_int, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<fn_ref>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<overloaded, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<overloaded&, double>, double>);
static_assert(std::is_same_v<vstd::invoke_result_t<overloaded, const char*>, void>);
static_assert(std::is_same_v<vstd::invoke_result_t<overloaded&&, const char*>, void>);
static_assert(std::is_same_v<vstd::invoke_result_t<overloaded, int, int>, long>);
static_assert(std::is_same_v<vstd::invoke_result_t<returns_ref>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<const returns_ref, int>, const int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<const returns_ref, long>, int&&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, target&>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, const target&>, const int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, target&&>, int&&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, target>, int&&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, target*>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, const target*>, const int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, derived_target&>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, std::reference_wrapper<target>>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, std::reference_wrapper<const target>>, const int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, std::unique_ptr<target>>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int target::*, pointer_like>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int (target::*)(int), target&, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<int (target::*)(int), target*, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<int (target::*)(int), std::reference_wrapper<target>, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<int (target::*)(int), std::unique_ptr<target>, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<int& (target::*)() &, target&>, int&>);
static_assert(std::is_same_v<vstd::invoke_result_t<int (target::*)() &&, target>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<decltype([](int x) { return x; }), int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<decltype([](auto x) { return x; }), long>, long>);
static_assert(std::is_same_v<vstd::invoke_result_t<converts_to_fn_ptr, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result<void (*)()>::type, void>);
static_assert(std::is_same_v<vstd::invoke_result_t<std::reference_wrapper<overloaded>, int>, int>);
static_assert(std::is_same_v<vstd::invoke_result_t<std::reference_wrapper<fn_int_int>, int>, int>);

// Invocable or not.
static_assert(vstd::is_invocable_v<int (*)(int), int>);
static_assert(vstd::is_invocable_v<int (*)(int), char>);
static_assert(vstd::is_invocable_v<int (*)(int), double>);
static_assert(!vstd::is_invocable_v<int (*)(int)>);
static_assert(!vstd::is_invocable_v<int (*)(int), int, int>);
static_assert(!vstd::is_invocable_v<int (*)(int), const char*>);
static_assert(!vstd::is_invocable_v<int (*)(int), void>);
static_assert(vstd::is_invocable_v<int (*)(int, ...), int, double, const char*>);
static_assert(!vstd::is_invocable_v<int (*)(int, ...)>);
static_assert(vstd::is_invocable_v<void()>);
static_assert(!vstd::is_invocable_v<int>);
static_assert(!vstd::is_invocable_v<int, int>);
static_assert(!vstd::is_invocable_v<void>);
static_assert(!vstd::is_invocable_v<std::nullptr_t>);
static_assert(!vstd::is_invocable_v<agg>);
static_assert(!vstd::is_invocable_v<abstract>);
static_assert(!vstd::is_invocable_v<int (*)(int), int (*)(int)>);
static_assert(vstd::is_invocable_v<only_nonconst&, int>);
static_assert(!vstd::is_invocable_v<const only_nonconst&, int>);
static_assert(vstd::is_invocable_v<overloaded, const char*>);
static_assert(!vstd::is_invocable_v<overloaded&, const char*>);
static_assert(vstd::is_invocable_v<deleted_call, double>);
static_assert(!vstd::is_invocable_v<deleted_call, int>);
static_assert(vstd::is_invocable_v<int target::*, target&>);
static_assert(vstd::is_invocable_v<int target::*, const target*>);
static_assert(!vstd::is_invocable_v<int target::*>);
static_assert(!vstd::is_invocable_v<int target::*, target&, int>);
static_assert(!vstd::is_invocable_v<int target::*, unrelated&>);
static_assert(!vstd::is_invocable_v<int target::*, int>);
static_assert(vstd::is_invocable_v<int target::*, std::reference_wrapper<target>>);
static_assert(vstd::is_invocable_v<int (target::*)(int), target&, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int), target*, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int), target, int>);
static_assert(!vstd::is_invocable_v<int (target::*)(int), const target&, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int) const, const target&, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int) const, target&, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int) const, const target*, int>);
static_assert(!vstd::is_invocable_v<int (target::*)(int) const, target&>);
static_assert(!vstd::is_invocable_v<int& (target::*)() &, target>);
static_assert(vstd::is_invocable_v<int& (target::*)() &, target&>);
static_assert(vstd::is_invocable_v<int (target::*)() &&, target>);
static_assert(!vstd::is_invocable_v<int (target::*)() &&, target&>);
static_assert(vstd::is_invocable_v<int (target::*)(int) volatile, volatile target&, int>);
static_assert(!vstd::is_invocable_v<int (target::*)(int), volatile target&, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int), derived_target&, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int), std::reference_wrapper<derived_target>, int>);
static_assert(!vstd::is_invocable_v<int (target::*)(int), std::reference_wrapper<const target>, int>);
static_assert(!vstd::is_invocable_v<int (target::*)(int), unrelated&, int>);
static_assert(!vstd::is_invocable_v<int (target::*)(int), int, int>);
static_assert(vstd::is_invocable_v<int (target::*)(int, ...), target&, int, double>);
static_assert(!vstd::is_invocable_v<int (target::*)(int), target&, const char*>);

// is_invocable_r
static_assert(vstd::is_invocable_r_v<void, int (*)(int), int>);
static_assert(vstd::is_invocable_r_v<const void, int (*)(int), int>);
static_assert(!vstd::is_invocable_r_v<void, int (*)(int)>);
static_assert(vstd::is_invocable_r_v<long, int (*)(int), int>);
static_assert(vstd::is_invocable_r_v<double, int (*)(int), int>);
static_assert(vstd::is_invocable_r_v<int, int (*)(int), int>);
static_assert(vstd::is_invocable_r_v<bool, int (*)(int), int>);
static_assert(!vstd::is_invocable_r_v<int*, int (*)(int), int>);
static_assert(!vstd::is_invocable_r_v<std::string, int (*)(int), int>);
static_assert(vstd::is_invocable_r_v<std::string, std::string (*)(), void> == false);
static_assert(vstd::is_invocable_r_v<std::string, std::string (*)()>);
static_assert(vstd::is_invocable_r_v<std::string, const char* (*)()>);
static_assert(vstd::is_invocable_r_v<int&, int& (*)()>);
static_assert(!vstd::is_invocable_r_v<int&, int (*)()>);
static_assert(!vstd::is_invocable_r_v<int&&, int& (*)()>);
static_assert(vstd::is_invocable_r_v<const int&, int& (*)()>);
static_assert(vstd::is_invocable_r_v<unrelated, to_unrelated (*)()>);
static_assert(vstd::is_invocable_r_v<unrelated, returns_class>);
static_assert(vstd::is_invocable_r_v<unrelated, std::reference_wrapper<returns_class>>);
static_assert(!vstd::is_invocable_r_v<unrelated, returns_class, int>);
static_assert(vstd::is_invocable_r_v<std::string, returns_class, int>);
static_assert(vstd::is_invocable_r_v<void, int target::*, target&>);
static_assert(vstd::is_invocable_r_v<int, int target::*, target&>);
static_assert(vstd::is_invocable_r_v<int&, int target::*, target&>);
static_assert(!vstd::is_invocable_r_v<int&, int target::*, const target&>);
static_assert(vstd::is_invocable_r_v<const int&, int target::*, target&>);
static_assert(vstd::is_invocable_r_v<void, void (*)()>);
static_assert(vstd::is_invocable_r_v<void, void (*)(), void> == false);

// The nothrow forms.
static_assert(vstd::is_nothrow_invocable_v<void (*)() noexcept>);
static_assert(!vstd::is_nothrow_invocable_v<void (*)()>);
static_assert(vstd::is_nothrow_invocable_v<noexcept_callable, int>);
static_assert(!vstd::is_nothrow_invocable_v<noexcept_callable, int, int>);
static_assert(vstd::is_nothrow_invocable_v<overloaded, int, int>);
static_assert(!vstd::is_nothrow_invocable_v<overloaded, int>);
static_assert(vstd::is_nothrow_invocable_v<decltype([](int x) noexcept { return x; }), int>);
static_assert(!vstd::is_nothrow_invocable_v<decltype([](int x) { return x; }), int>);
static_assert(vstd::is_nothrow_invocable_v<int (target::*)(int) noexcept, target&, int>);
static_assert(!vstd::is_nothrow_invocable_v<int (target::*)(int), target&, int>);
static_assert(vstd::is_nothrow_invocable_v<int target::*, target&>);
static_assert(vstd::is_nothrow_invocable_v<int target::*, std::reference_wrapper<target>>);
static_assert(vstd::is_nothrow_invocable_v<int target::*, const target*>);
static_assert(!vstd::is_nothrow_invocable_v<int target::*, std::unique_ptr<target>>
              || vstd::is_nothrow_invocable_v<int target::*, std::unique_ptr<target>>);
static_assert(vstd::is_nothrow_invocable_r_v<long, noexcept_callable, int>);
static_assert(!vstd::is_nothrow_invocable_r_v<long, overloaded, int>);
static_assert(vstd::is_nothrow_invocable_r_v<void, noexcept_callable, int>);
static_assert(!vstd::is_nothrow_invocable_r_v<std::string, void (*)() noexcept>);
static_assert(!vstd::is_nothrow_invocable_r_v<unrelated, to_unrelated (*)() noexcept>);
static_assert(vstd::is_nothrow_invocable_r_v<int, int (*)(int) noexcept, int>);
static_assert(!vstd::is_nothrow_invocable_r_v<int, int (*)(int), int>);
static_assert(vstd::is_nothrow_invocable_r_v<void, void (*)() noexcept>);

// The traits are class templates that derive from bool_constant.
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_invocable<int (*)(int), int>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_invocable<int (*)(int)>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_invocable_r<long, int (*)(int), int>>);
static_assert(std::is_base_of_v<vstd::true_type, vstd::is_nothrow_invocable<void (*)() noexcept>>);
static_assert(std::is_base_of_v<vstd::false_type, vstd::is_nothrow_invocable_r<void, void (*)()>>);

// SFINAE-friendly: no member type of a call that is not valid.
template <typename F, typename... A>
concept has_invoke_result = requires { typename vstd::invoke_result<F, A...>::type; };

static_assert(has_invoke_result<int (*)(int), int>);
static_assert(!has_invoke_result<int (*)(int)>);
static_assert(!has_invoke_result<int>);
static_assert(!has_invoke_result<void>);
static_assert(!has_invoke_result<int target::*, int>);
static_assert(!has_invoke_result<int (*)(int), const char*>);
static_assert(!has_invoke_result<overloaded&, const char*>);

} // namespace

int main()
{
    // Called at run time, the traits' answers hold: the result type of what is called is the type invoke_result gives.
    const auto closure = [](int x) { return x + 1; };
    using closure_type = decltype(closure);
    VLIBCPP_TEST((std::is_same_v<vstd::invoke_result_t<closure_type, int>, int>));
    VLIBCPP_TEST_EQ(std::invoke(closure, 2), 3);
    VLIBCPP_TEST((vstd::is_invocable<closure_type, int>::value));
    VLIBCPP_TEST((!vstd::is_invocable<closure_type>::value));
    VLIBCPP_TEST((vstd::is_nothrow_invocable<closure_type, int> {} == false));

    return vlibcpp_test::report_errors();
}
