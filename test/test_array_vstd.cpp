// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// What vstd::array chooses itself, where the standard leaves it open: the iterator types are plain pointers, and
// data(), begin() and end() of an array of no elements are null pointers.  These checks do not hold for every
// std::array, and are not run against it.  operator[], front() and back() of an array of no elements abort, which the
// standard leaves undefined, and are not called here.

#include <vlibcpp/array.hpp>
#include "check.hpp"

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

TEST(array_vstd, zero_pointers)
{
    vstd::array<int, 0> a {};
    const vstd::array<int, 0>& ca {a};

    CHECK_EQ_PTR(a.data(), nullptr);
    CHECK_EQ_PTR(ca.data(), nullptr);
    CHECK_EQ_PTR(a.begin(), nullptr);
    CHECK_EQ_PTR(a.end(), nullptr);
    CHECK_EQ_PTR(ca.begin(), nullptr);
    CHECK_EQ_PTR(ca.end(), nullptr);
    CHECK_EQ_PTR(a.cbegin(), nullptr);
    CHECK_EQ_PTR(a.cend(), nullptr);
    CHECK_EQ_PTR(a.rbegin().base(), nullptr);
    CHECK_EQ_PTR(a.rend().base(), nullptr);
    CHECK_EQ_PTR(ca.rbegin().base(), nullptr);
    CHECK_EQ_PTR(ca.rend().base(), nullptr);
    CHECK_EQ_PTR(a.crbegin().base(), nullptr);
    CHECK_EQ_PTR(a.crend().base(), nullptr);

    vstd::array<std::string, 0> s {};
    CHECK_EQ_PTR(s.data(), nullptr);
    CHECK_EQ_PTR(s.begin(), nullptr);
    CHECK_EQ_PTR(s.end(), nullptr);

    vstd::array<no_default, 0> n {};
    CHECK_EQ_PTR(n.data(), nullptr);
    CHECK(n.begin() == n.end());
    CHECK_EQ_PTR(n.begin(), nullptr);

    // Whether the elements' type can be swapped does not matter: there are none.
    vstd::array<not_swappable, 0> e {};
    vstd::array<not_swappable, 0> f {};
    vstd::swap(e, f);
    e.swap(f);
    e.fill(not_swappable {});
    CHECK(e.empty());
    CHECK_EQ_PTR(e.data(), nullptr);
}

TEST(array_vstd, zero_at_always_throws)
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

        CHECK(threw);

        threw = false;

        try
        {
            static_cast<void>(ca.at(i));
        }
        catch (const std::out_of_range&)
        {
            threw = true;
        }

        CHECK(threw);
    }
}

} // namespace
