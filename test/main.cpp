// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// main for every GoogleTest program, and the functions through which the checks report failures (check.hpp).

#include "check.hpp"

#include <gtest/gtest.h>

namespace {

template <typename T>
bool check_equal(const char* file, int line, const char* a_text, const char* b_text, T a, T b)
{
    if (a == b)
    {
        return true;
    }

    ADD_FAILURE_AT(file, line) << "check failed: " << a_text << " == " << b_text << "\n  " << a_text << " is "
                               << testing::PrintToString(a) << "\n  " << b_text << " is " << testing::PrintToString(b);
    return false;
}

} // namespace

void vlibcpp_test::fail(const char* file, int line, const char* what)
{
    ADD_FAILURE_AT(file, line) << "check failed: " << what;
}

bool vlibcpp_test::eq_int(const char* file, int line, const char* a_text, const char* b_text, long long a, long long b)
{
    return check_equal(file, line, a_text, b_text, a, b);
}

bool vlibcpp_test::eq_size(const char* file, int line, const char* a_text, const char* b_text, std::size_t a,
                           std::size_t b)
{
    return check_equal(file, line, a_text, b_text, a, b);
}

bool vlibcpp_test::eq_ptr(const char* file, int line, const char* a_text, const char* b_text, const void* a,
                          const void* b)
{
    return check_equal(file, line, a_text, b_text, a, b);
}

bool vlibcpp_test::eq_str(const char* file, int line, const char* a_text, const char* b_text, std::string_view a,
                          std::string_view b)
{
    return check_equal(file, line, a_text, b_text, a, b);
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
