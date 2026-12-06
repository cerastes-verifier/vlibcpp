// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception

#include <vlibcpp/type_traits.hpp>
#include <cstdio>

// tag::common[]
struct base
{
    int v;
};

struct derived : base
{
};

int add(int a, int b)
{
    return a + b;
}

// common_type: the type that both operands convert to in a conditional expression
static_assert(vstd::is_same_v<vstd::common_type_t<int, long>, long>);
static_assert(vstd::is_same_v<vstd::common_type_t<char, short, int>, int>);
static_assert(vstd::is_same_v<vstd::common_type_t<const int&, volatile int>, int>);

// common_reference: the reference type that both references bind to
static_assert(vstd::is_same_v<vstd::common_reference_t<derived&, base&>, base&>);
static_assert(vstd::is_same_v<vstd::common_reference_t<int&, const int&>, const int&>);
static_assert(vstd::is_same_v<vstd::common_reference_t<int&&, int&>, const int&>);

// invoke_result and is_invocable: INVOKE of the standard, for functions, members and function objects
static_assert(vstd::is_same_v<vstd::invoke_result_t<decltype(&add), int, int>, int>);
static_assert(vstd::is_same_v<vstd::invoke_result_t<int base::*, derived&>, int&>);
static_assert(vstd::is_invocable_v<decltype(&add), int, int>);
static_assert(!vstd::is_invocable_v<decltype(&add), int>);
static_assert(vstd::is_invocable_r_v<long, decltype(&add), int, int>);
static_assert(!vstd::is_invocable_v<int>);

// A type that has no common type has no member type, so the alias is not valid, and detection works
template <typename A, typename B, typename = void>
struct has_common_type : vstd::false_type
{
};

template <typename A, typename B>
struct has_common_type<A, B, vstd::void_t<vstd::common_type_t<A, B>>> : vstd::true_type
{
};

static_assert(has_common_type<int, double>::value);
static_assert(!has_common_type<int, base>::value);
// end::common[]

int main()
{
    // tag::common[]
    const vstd::common_type_t<int, double> d {1.5};
    const vstd::invoke_result_t<decltype(&add), int, int> sum {add(2, 3)};
    std::printf("common_type_t<int, double> value = %.1f, invoke_result sum = %d\n", d, sum);
    std::printf("sizeof(common_type_t<char, short>) = %zu, has_common_type<int, base> = %d\n",
                sizeof(vstd::common_type_t<char, short>), static_cast<int>(has_common_type<int, base>::value));
    // end::common[]

    if (sum != 5 || sizeof(vstd::common_type_t<char, short>) != sizeof(int) || has_common_type<int, base>::value)
    {
        return 1;
    }

    return 0;
}
