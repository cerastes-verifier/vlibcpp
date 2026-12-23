// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// GoogleTest and the checks of the tests, which are vlibc's (its test/check.h) and CHECK_EQ_STR.  Each check is used in
// a function that returns void, such as the body of a TEST: a failure is recorded and leaves the function.
//
//   CHECK(cond)            any condition; a failure shows the expression;
//   CHECK_EQ_INT(a, b)     two integers of any type except std::size_t;
//   CHECK_EQ_SIZE(a, b)    two std::size_t values;
//   CHECK_EQ_PTR(a, b)     two object pointers;
//   CHECK_EQ_STR(a, b)     two strings (std::string, const char*), by their characters.
//
// The CHECK_EQ forms evaluate each argument once, and a failure shows both expressions and both values.  The tests'
// -Wconversion and -Wsign-conversion refuse an argument of the wrong kind.
//
// cerastes's front end (scripts/check_contracts.sh) parses the tests and runs nothing.  It does not see GoogleTest,
// whose macros it refuses in a program and whose headers take it most of a minute: there, a TEST is a plain function.
// So a test uses only TEST and the checks above, or puts anything else of GoogleTest's under !defined(__EDG__).

#ifndef VLIBCPP_TEST_CHECK_HPP
#define VLIBCPP_TEST_CHECK_HPP

#include <cstddef>
#include <string_view>

#if defined(__EDG__)
#  define TEST(suite, name) void suite##_##name()
#else
#  include <gtest/gtest.h>
#endif

namespace vlibcpp_test {

// Records a failure of the running test, and returns (defined in main.cpp, as are the others).
void fail(const char* file, int line, const char* what);

// Each returns whether a equals b, and if not records a failure with both expressions and values.
bool eq_int(const char* file, int line, const char* a_text, const char* b_text, long long a, long long b);
bool eq_size(const char* file, int line, const char* a_text, const char* b_text, std::size_t a, std::size_t b);
bool eq_ptr(const char* file, int line, const char* a_text, const char* b_text, const void* a, const void* b);
bool eq_str(const char* file, int line, const char* a_text, const char* b_text, std::string_view a,
            std::string_view b);

} // namespace vlibcpp_test

#define CHECK(cond)                                          \
    do                                                       \
    {                                                        \
        if (!(cond))                                         \
        {                                                    \
            ::vlibcpp_test::fail(__FILE__, __LINE__, #cond); \
            return;                                          \
        }                                                    \
    } while (0)

#define CHECK_EQ_INT(a, b)                                                 \
    do                                                                     \
    {                                                                      \
        if (!::vlibcpp_test::eq_int(__FILE__, __LINE__, #a, #b, (a), (b))) \
        {                                                                  \
            return;                                                        \
        }                                                                  \
    } while (0)

#define CHECK_EQ_SIZE(a, b)                                                 \
    do                                                                      \
    {                                                                       \
        if (!::vlibcpp_test::eq_size(__FILE__, __LINE__, #a, #b, (a), (b))) \
        {                                                                   \
            return;                                                         \
        }                                                                   \
    } while (0)

#define CHECK_EQ_PTR(a, b)                                                 \
    do                                                                     \
    {                                                                      \
        if (!::vlibcpp_test::eq_ptr(__FILE__, __LINE__, #a, #b, (a), (b))) \
        {                                                                  \
            return;                                                        \
        }                                                                  \
    } while (0)

#define CHECK_EQ_STR(a, b)                                                 \
    do                                                                     \
    {                                                                      \
        if (!::vlibcpp_test::eq_str(__FILE__, __LINE__, #a, #b, (a), (b))) \
        {                                                                  \
            return;                                                        \
        }                                                                  \
    } while (0)

#endif // VLIBCPP_TEST_CHECK_HPP
