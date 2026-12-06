// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The functions of <vlibcpp/type_traits.hpp>: is_constant_evaluated (true in a constant expression, false at run time),
// and, where the compiler has the builtins, is_within_lifetime (C++26), is_pointer_interconvertible_with_class and
// is_corresponding_member.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"

#include <type_traits>
#include <version>

namespace {

constexpr int which_evaluation()
{
    return vstd::is_constant_evaluated() ? 1 : 2;
}

constexpr int std_which_evaluation()
{
    return std::is_constant_evaluated() ? 1 : 2;
}

// Not a constant expression: the argument is a run-time value.
int run_time_which(int ignored)
{
    return which_evaluation() + ignored;
}

static_assert(vstd::is_constant_evaluated());
static_assert(std::is_same_v<decltype(vstd::is_constant_evaluated()), bool>);
static_assert(noexcept(vstd::is_constant_evaluated()));
static_assert(which_evaluation() == 1);
static_assert(which_evaluation() == std_which_evaluation());

constexpr bool in_constant_initializer {vstd::is_constant_evaluated()};
static_assert(in_constant_initializer);

constexpr int in_array_bound[vstd::is_constant_evaluated() ? 2 : 3] {};
static_assert(sizeof(in_array_bound) == 2U * sizeof(int));

// The initializer of a constexpr variable is a constant expression; that of a plain const int whose initializer is a
// constant expression is one too.
const int const_int {which_evaluation()};
static_assert(const_int == 1 || const_int == 2);

// A template argument is a constant expression.
template <int N>
struct holder
{
    static constexpr int value {N};
};

static_assert(holder<which_evaluation()>::value == 1);

#if VLIBCPP_HAS_IS_WITHIN_LIFETIME
union within_union
{
    int i;
    char c;
};

struct within_flag
{
    bool b;
};

constexpr within_union active_int {.i = 1};
static_assert(vstd::is_within_lifetime(&active_int.i));
static_assert(!vstd::is_within_lifetime(&active_int.c));

consteval bool within_after_switching()
{
    within_union u {.i = 1};
    const bool before {vstd::is_within_lifetime(&u.i) && !vstd::is_within_lifetime(&u.c)};

    u.c = 'a';
    return before && vstd::is_within_lifetime(&u.c) && !vstd::is_within_lifetime(&u.i);
}

static_assert(within_after_switching());
static_assert(std::is_same_v<decltype(vstd::is_within_lifetime(&active_int.i)), bool>);
#  if defined(__cpp_lib_is_within_lifetime)
static_assert(vstd::is_within_lifetime(&active_int.i) == std::is_within_lifetime(&active_int.i));
static_assert(vstd::is_within_lifetime(&active_int.c) == std::is_within_lifetime(&active_int.c));
#  endif
#endif

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS || VLIBCPP_HAS_IS_CORRESPONDING_MEMBER
struct first
{
    int a;
    double b;
};

struct second
{
    int c;
    double d;
    char e;
};

struct third
{
    double q;
    int r;
};

struct not_standard_layout_class
{
    int a;
    virtual void f()
    {
    }
};

struct empty_first
{
    int x;
};

struct with_two_bases : first, third
{
};

struct array_member
{
    int arr[2];
    int tail;
};
#endif

#if VLIBCPP_HAS_IS_POINTER_INTERCONVERTIBLE_WITH_CLASS
static_assert(vstd::is_pointer_interconvertible_with_class(&first::a));
static_assert(!vstd::is_pointer_interconvertible_with_class(&first::b));
static_assert(vstd::is_pointer_interconvertible_with_class(&second::c));
static_assert(!vstd::is_pointer_interconvertible_with_class(&second::e));
static_assert(vstd::is_pointer_interconvertible_with_class(&third::q));
static_assert(!vstd::is_pointer_interconvertible_with_class(&third::r));
static_assert(vstd::is_pointer_interconvertible_with_class(&array_member::arr));
static_assert(!vstd::is_pointer_interconvertible_with_class(&array_member::tail));
static_assert(!vstd::is_pointer_interconvertible_with_class(&not_standard_layout_class::a));
static_assert(!vstd::is_pointer_interconvertible_with_class<first, int>(nullptr));
static_assert(noexcept(vstd::is_pointer_interconvertible_with_class(&first::a)));
static_assert(std::is_same_v<decltype(vstd::is_pointer_interconvertible_with_class(&first::a)), bool>);
#  if defined(__cpp_lib_is_pointer_interconvertible)
static_assert(vstd::is_pointer_interconvertible_with_class(&first::a) ==
              std::is_pointer_interconvertible_with_class(&first::a));
static_assert(vstd::is_pointer_interconvertible_with_class(&first::b) ==
              std::is_pointer_interconvertible_with_class(&first::b));
static_assert(vstd::is_pointer_interconvertible_with_class(&with_two_bases::q) ==
              std::is_pointer_interconvertible_with_class(&with_two_bases::q));
#  endif
#endif

#if VLIBCPP_HAS_IS_CORRESPONDING_MEMBER
static_assert(vstd::is_corresponding_member(&first::a, &second::c));
static_assert(vstd::is_corresponding_member(&first::b, &second::d));
static_assert(vstd::is_corresponding_member(&second::c, &first::a));
static_assert(vstd::is_corresponding_member(&first::a, &first::a));
static_assert(!vstd::is_corresponding_member(&first::a, &second::d));
static_assert(!vstd::is_corresponding_member(&first::b, &second::e));
static_assert(!vstd::is_corresponding_member(&first::a, &third::q));
static_assert(!vstd::is_corresponding_member(&first::b, &third::r));
static_assert(!vstd::is_corresponding_member(&first::a, &not_standard_layout_class::a));
static_assert(!vstd::is_corresponding_member<first, second, int, int>(nullptr, &second::c));
static_assert(noexcept(vstd::is_corresponding_member(&first::a, &second::c)));
static_assert(std::is_same_v<decltype(vstd::is_corresponding_member(&first::a, &second::c)), bool>);
#  if defined(__cpp_lib_is_pointer_interconvertible)
static_assert(vstd::is_corresponding_member(&first::a, &second::c) == std::is_corresponding_member(&first::a, &second::c));
static_assert(vstd::is_corresponding_member(&first::a, &second::d) == std::is_corresponding_member(&first::a, &second::d));
static_assert(vstd::is_corresponding_member(&first::b, &third::r) == std::is_corresponding_member(&first::b, &third::r));
#  endif
#endif

} // namespace

int main()
{
    // At run time is_constant_evaluated is false; in a constant expression it is true.
    VLIBCPP_TEST(!vstd::is_constant_evaluated());
    VLIBCPP_TEST_EQ(run_time_which(0), 2);
    VLIBCPP_TEST_EQ(which_evaluation(), which_evaluation());

    bool at_run_time {vstd::is_constant_evaluated()};
    VLIBCPP_TEST(!at_run_time);
    VLIBCPP_TEST(vstd::is_constant_evaluated() == std::is_constant_evaluated());

    constexpr bool at_compile_time {vstd::is_constant_evaluated()};
    VLIBCPP_TEST(at_compile_time);

    // A constexpr variable and a plain variable differ: the first is a constant expression, the second at run time.
    constexpr int forced {which_evaluation()};
    const int not_forced {run_time_which(0)};
    VLIBCPP_TEST_EQ(forced, 1);
    VLIBCPP_TEST_EQ(not_forced, 2);

#if VLIBCPP_HAS_IS_CORRESPONDING_MEMBER
    // The constexpr functions also run at run time.
    VLIBCPP_TEST(vstd::is_corresponding_member(&first::a, &second::c));
    VLIBCPP_TEST(!vstd::is_corresponding_member(&first::a, &second::d));
    VLIBCPP_TEST(vstd::is_pointer_interconvertible_with_class(&first::a));
    VLIBCPP_TEST(!vstd::is_pointer_interconvertible_with_class(&first::b));
#endif

    return vlibcpp_test::report_errors();
}
