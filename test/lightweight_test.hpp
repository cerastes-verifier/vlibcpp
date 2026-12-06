// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The tests' harness, after <boost/core/lightweight_test.hpp> (vlibcpp depends on no Boost library).  Each check that
// fails prints the expression and its location and is counted; main returns vlibcpp_test::report_errors(), which is
// nonzero when any check failed.

#ifndef VLIBCPP_TEST_LIGHTWEIGHT_TEST_HPP
#define VLIBCPP_TEST_LIGHTWEIGHT_TEST_HPP

#include <cstring>
#include <iostream>

namespace vlibcpp_test {

namespace detail {

inline int& error_count() noexcept
{
    static int count {0};
    return count;
}

inline void report_failure(const char* expression, const char* file, int line, const char* function)
{
    std::cerr << file << '(' << line << "): test '" << expression << "' failed in function '" << function << "'\n";
    ++error_count();
}

template <typename T, typename U>
void test_eq(const char* expression1, const char* expression2, const char* file, int line, const char* function,
             const T& t, const U& u)
{
    if (!(t == u))
    {
        std::cerr << file << '(' << line << "): test '" << expression1 << " == " << expression2 << "' ('" << t
                  << "' == '" << u << "') failed in function '" << function << "'\n";
        ++error_count();
    }
}

template <typename T, typename U>
void test_ne(const char* expression1, const char* expression2, const char* file, int line, const char* function,
             const T& t, const U& u)
{
    if (!(t != u))
    {
        std::cerr << file << '(' << line << "): test '" << expression1 << " != " << expression2 << "' ('" << t
                  << "' != '" << u << "') failed in function '" << function << "'\n";
        ++error_count();
    }
}

inline void test_cstr_eq(const char* expression1, const char* expression2, const char* file, int line,
                         const char* function, const char* s1, const char* s2)
{
    if (std::strcmp(s1, s2) != 0)
    {
        std::cerr << file << '(' << line << "): test '" << expression1 << " == " << expression2 << "' ('" << s1
                  << "' == '" << s2 << "') failed in function '" << function << "'\n";
        ++error_count();
    }
}

} // namespace detail

inline int report_errors()
{
    const int errors {detail::error_count()};

    if (errors == 0)
    {
        std::cerr << "No errors detected.\n";
        return 0;
    }

    std::cerr << errors << " error" << (errors == 1 ? "" : "s") << " detected.\n";
    return 1;
}

} // namespace vlibcpp_test

#define VLIBCPP_TEST(expr) \
    ((expr) ? static_cast<void>(0) : ::vlibcpp_test::detail::report_failure(#expr, __FILE__, __LINE__, __func__))

#define VLIBCPP_TEST_EQ(expr1, expr2) \
    (::vlibcpp_test::detail::test_eq(#expr1, #expr2, __FILE__, __LINE__, __func__, expr1, expr2))

#define VLIBCPP_TEST_NE(expr1, expr2) \
    (::vlibcpp_test::detail::test_ne(#expr1, #expr2, __FILE__, __LINE__, __func__, expr1, expr2))

#define VLIBCPP_TEST_CSTR_EQ(expr1, expr2) \
    (::vlibcpp_test::detail::test_cstr_eq(#expr1, #expr2, __FILE__, __LINE__, __func__, expr1, expr2))

#endif // VLIBCPP_TEST_LIGHTWEIGHT_TEST_HPP
