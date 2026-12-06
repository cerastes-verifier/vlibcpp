// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// What vstd::array chooses itself, where the standard leaves it open: the iterator types are plain pointers, and
// data(), begin() and end() of an array of no elements are null pointers.  These checks do not hold for every
// std::array, and are not run against it.  operator[], front() and back() of an array of no elements abort, which the
// standard leaves undefined, and are not called here.

#include <vlibcpp/array.hpp>
#include "lightweight_test.hpp"

#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>

namespace {

struct not_swappable
{
    int v;

    not_swappable() = default;
    not_swappable(const not_swappable&) = delete;
    not_swappable& operator=(const not_swappable&) = delete;
};

struct no_default
{
    explicit no_default(int x) : v {x} {}

    int v;
};

// The iterators are pointers.
static_assert(std::is_same_v<vstd::array<int, 3>::iterator, int*>);
static_assert(std::is_same_v<vstd::array<int, 3>::const_iterator, const int*>);
static_assert(std::is_same_v<vstd::array<std::string, 3>::iterator, std::string*>);
static_assert(std::is_same_v<vstd::array<std::string, 3>::const_iterator, const std::string*>);
static_assert(std::is_same_v<vstd::array<const int, 3>::iterator, const int*>);
static_assert(std::is_same_v<vstd::array<int, 0>::iterator, int*>);
static_assert(std::is_same_v<vstd::array<int, 0>::const_iterator, const int*>);
static_assert(std::is_same_v<vstd::array<no_default, 0>::iterator, no_default*>);
static_assert(std::is_same_v<vstd::array<int, 3>::reverse_iterator, std::reverse_iterator<int*>>);
static_assert(std::is_same_v<vstd::array<int, 3>::const_reverse_iterator, std::reverse_iterator<const int*>>);

constexpr bool constant_zero_pointers()
{
    vstd::array<int, 0> a {};
    const vstd::array<int, 0> b {};

    return a.data() == nullptr && b.data() == nullptr && a.begin() == nullptr && a.end() == nullptr &&
           b.begin() == nullptr && b.end() == nullptr && a.cbegin() == nullptr && a.cend() == nullptr &&
           a.rbegin().base() == nullptr && a.rend().base() == nullptr && b.rbegin().base() == nullptr &&
           b.rend().base() == nullptr && a.crbegin().base() == nullptr && a.crend().base() == nullptr;
}

static_assert(constant_zero_pointers());

void test_zero_pointers()
{
    vstd::array<int, 0> a {};
    const vstd::array<int, 0>& ca {a};

    VLIBCPP_TEST(a.data() == nullptr);
    VLIBCPP_TEST(ca.data() == nullptr);
    VLIBCPP_TEST(a.begin() == nullptr);
    VLIBCPP_TEST(a.end() == nullptr);
    VLIBCPP_TEST(ca.begin() == nullptr);
    VLIBCPP_TEST(ca.end() == nullptr);
    VLIBCPP_TEST(a.cbegin() == nullptr);
    VLIBCPP_TEST(a.cend() == nullptr);
    VLIBCPP_TEST(a.rbegin().base() == nullptr);
    VLIBCPP_TEST(a.rend().base() == nullptr);
    VLIBCPP_TEST(ca.rbegin().base() == nullptr);
    VLIBCPP_TEST(ca.rend().base() == nullptr);
    VLIBCPP_TEST(a.crbegin().base() == nullptr);
    VLIBCPP_TEST(a.crend().base() == nullptr);

    vstd::array<std::string, 0> s {};
    VLIBCPP_TEST(s.data() == nullptr);
    VLIBCPP_TEST(s.begin() == nullptr);
    VLIBCPP_TEST(s.end() == nullptr);

    vstd::array<no_default, 0> n {};
    VLIBCPP_TEST(n.data() == nullptr);
    VLIBCPP_TEST(n.begin() == n.end());
    VLIBCPP_TEST(n.begin() == nullptr);

    // Whether the elements' type can be swapped does not matter: there are none.
    vstd::array<not_swappable, 0> e {};
    vstd::array<not_swappable, 0> f {};
    vstd::swap(e, f);
    e.swap(f);
    e.fill(not_swappable {});
    VLIBCPP_TEST(e.empty());
    VLIBCPP_TEST(e.data() == nullptr);
}

void test_zero_at_always_throws()
{
    vstd::array<int, 0> a {};
    const vstd::array<int, 0>& ca {a};

    for (std::size_t i {0U}; i < 4U; ++i)
    {
        bool threw {false};

        try
        {
            static_cast<void>(a.at(i));
        }
        catch (const std::out_of_range&)
        {
            threw = true;
        }

        VLIBCPP_TEST(threw);

        threw = false;

        try
        {
            static_cast<void>(ca.at(i));
        }
        catch (const std::out_of_range&)
        {
            threw = true;
        }

        VLIBCPP_TEST(threw);
    }
}

} // namespace

int main()
{
    test_zero_pointers();
    test_zero_at_always_throws();

    return vlibcpp_test::report_errors();
}
