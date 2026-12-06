// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The type properties of vstd (the ones a compiler answers about a class: trivial, standard layout, empty, polymorphic,
// abstract, final, aggregate, virtual destructor, unique representations) and alignment_of, rank and extent, against
// std's over the matrix of types, and against hand-written answers.

#include <vlibcpp/type_traits.hpp>
#include "lightweight_test.hpp"
#include "type_traits_types.hpp"

#include <cstddef>
#include <type_traits>
#include <version>

// is_pod is deprecated since C++20 and is_trivial since C++26: both are used here on purpose.
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"

namespace {

using namespace vlibcpp_test::tt;

VLIBCPP_CHECK_UNARY(all_types, is_trivial);
VLIBCPP_CHECK_UNARY(all_types, is_trivially_copyable);
VLIBCPP_CHECK_UNARY(all_types, is_standard_layout);
VLIBCPP_CHECK_UNARY(all_types, is_pod);
VLIBCPP_CHECK_UNARY(all_types, is_empty);
VLIBCPP_CHECK_UNARY(all_types, is_polymorphic);
VLIBCPP_CHECK_UNARY(all_types, is_abstract);
VLIBCPP_CHECK_UNARY(all_types, is_final);
VLIBCPP_CHECK_UNARY(all_types, is_aggregate);
VLIBCPP_CHECK_UNARY(all_types, has_virtual_destructor);
VLIBCPP_CHECK_UNARY(all_types, has_unique_object_representations);

// The complete object types, for alignment_of.
using aligned_object_types = with_cv<cat<list<std::nullptr_t>, integer_types, floating_types, enum_types, class_types,
                                         union_types, pointer_types, member_pointer_types,
                                         list<int[3], int[2][3], empty[2], poly[2], void* [3]>>>;

VLIBCPP_CHECK_FOR_ALL(aligned_object_types, vstd::alignment_of_v<T> == std::alignment_of_v<T> &&
                                                vstd::alignment_of<T>::value == std::alignment_of<T>::value &&
                                                vstd::alignment_of_v<T> == alignof(T) &&
                                                std::is_base_of_v<vstd::integral_constant<std::size_t, alignof(T)>,
                                                                  vstd::alignment_of<T>>);
VLIBCPP_CHECK_FOR_ALL(with_refs<aligned_object_types>, vstd::alignment_of_v<T> == std::alignment_of_v<T>);

VLIBCPP_CHECK_FOR_ALL(all_types, vstd::rank_v<T> == std::rank_v<T> && vstd::rank<T>::value == std::rank<T>::value &&
                                     std::is_base_of_v<vstd::integral_constant<std::size_t, std::rank_v<T>>,
                                                       vstd::rank<T>>);
VLIBCPP_CHECK_FOR_ALL(all_types, vstd::extent_v<T> == std::extent_v<T> &&
                                     vstd::extent<T>::value == std::extent<T>::value &&
                                     vstd::extent_v<T, 0U> == std::extent_v<T, 0U> &&
                                     vstd::extent_v<T, 1U> == std::extent_v<T, 1U> &&
                                     vstd::extent_v<T, 2U> == std::extent_v<T, 2U> &&
                                     vstd::extent<T, 3U>::value == std::extent<T, 3U>::value &&
                                     std::is_base_of_v<vstd::integral_constant<std::size_t, std::extent_v<T, 1U>>,
                                                       vstd::extent<T, 1U>>);

// Hand-written answers.
static_assert(vstd::is_trivial_v<int>);
static_assert(vstd::is_trivial_v<agg>);
static_assert(!vstd::is_trivial_v<tc_not_trivial>);
static_assert(vstd::is_trivially_copyable_v<tc_not_trivial>);
static_assert(!vstd::is_trivially_copyable_v<not_trivially_copyable>);
static_assert(!vstd::is_trivially_copyable_v<poly>);
static_assert(vstd::is_trivially_copyable_v<int[3]>);
static_assert(!vstd::is_trivially_copyable_v<void>);
static_assert(!vstd::is_trivially_copyable_v<int&>);
static_assert(vstd::is_standard_layout_v<agg>);
static_assert(vstd::is_standard_layout_v<int[2]>);
static_assert(!vstd::is_standard_layout_v<not_standard_layout>);
static_assert(!vstd::is_standard_layout_v<poly>);
static_assert(!vstd::is_standard_layout_v<diamond>);
static_assert(vstd::is_pod_v<agg>);
static_assert(!vstd::is_pod_v<poly>);
static_assert(vstd::is_empty_v<empty>);
static_assert(vstd::is_empty_v<final_empty>);
static_assert(vstd::is_empty_v<pub_d>);
static_assert(!vstd::is_empty_v<poly>);
static_assert(!vstd::is_empty_v<agg>);
static_assert(!vstd::is_empty_v<int>);
static_assert(!vstd::is_empty_v<u_empty>);
static_assert(vstd::is_polymorphic_v<poly>);
static_assert(vstd::is_polymorphic_v<abstract>);
static_assert(vstd::is_polymorphic_v<concrete>);
static_assert(vstd::is_polymorphic_v<vdtor>);
static_assert(!vstd::is_polymorphic_v<empty>);
static_assert(!vstd::is_polymorphic_v<poly&>);
static_assert(!vstd::is_polymorphic_v<diamond>);
static_assert(vstd::is_abstract_v<abstract>);
static_assert(vstd::is_abstract_v<abstract_vdtor>);
static_assert(!vstd::is_abstract_v<concrete>);
static_assert(!vstd::is_abstract_v<poly>);
static_assert(!vstd::is_abstract_v<abstract*>);
static_assert(vstd::is_final_v<final_empty>);
static_assert(vstd::is_final_v<final_poly>);
static_assert(!vstd::is_final_v<empty>);
static_assert(!vstd::is_final_v<int>);
static_assert(vstd::is_aggregate_v<agg>);
static_assert(vstd::is_aggregate_v<int[3]>);
static_assert(vstd::is_aggregate_v<const nested_agg>);
static_assert(vstd::is_aggregate_v<pub_d>);
static_assert(!vstd::is_aggregate_v<non_agg>);
static_assert(!vstd::is_aggregate_v<poly>);
static_assert(!vstd::is_aggregate_v<int>);
static_assert(!vstd::is_aggregate_v<priv_d>);
static_assert(vstd::has_virtual_destructor_v<vdtor>);
static_assert(vstd::has_virtual_destructor_v<abstract_vdtor>);
static_assert(!vstd::has_virtual_destructor_v<poly>);
static_assert(!vstd::has_virtual_destructor_v<int>);
static_assert(vstd::has_unique_object_representations_v<unpadded>);
static_assert(vstd::has_unique_object_representations_v<int>);
static_assert(vstd::has_unique_object_representations_v<int[3]>);
static_assert(!vstd::has_unique_object_representations_v<padded>);
static_assert(!vstd::has_unique_object_representations_v<float>);
static_assert(!vstd::has_unique_object_representations_v<double>);
static_assert(!vstd::has_unique_object_representations_v<void>);
static_assert(!vstd::has_unique_object_representations_v<int&>);

static_assert(vstd::alignment_of_v<char> == 1U);
static_assert(vstd::alignment_of_v<int> == alignof(int));
static_assert(vstd::alignment_of_v<int[7]> == alignof(int));
static_assert(vstd::alignment_of_v<agg> == alignof(agg));
static_assert(vstd::alignment_of_v<int&> == alignof(int));
static_assert(vstd::rank_v<int> == 0U);
static_assert(vstd::rank_v<int[]> == 1U);
static_assert(vstd::rank_v<int[2][3]> == 2U);
static_assert(vstd::rank_v<int[][3][4]> == 3U);
static_assert(vstd::rank_v<int (*)[3]> == 0U);
static_assert(vstd::rank_v<int (&)[3]> == 0U);
static_assert(vstd::rank_v<const int[2][3]> == 2U);
static_assert(vstd::extent_v<int> == 0U);
static_assert(vstd::extent_v<int[]> == 0U);
static_assert(vstd::extent_v<int[5]> == 5U);
static_assert(vstd::extent_v<int[5], 1U> == 0U);
static_assert(vstd::extent_v<int[5][6]> == 5U);
static_assert(vstd::extent_v<int[5][6], 1U> == 6U);
static_assert(vstd::extent_v<int[5][6], 2U> == 0U);
static_assert(vstd::extent_v<int[][6], 0U> == 0U);
static_assert(vstd::extent_v<int[][6], 1U> == 6U);
static_assert(vstd::extent_v<int[3][4][5], 2U> == 5U);
static_assert(std::is_same_v<vstd::rank<int[2]>::value_type, std::size_t>);
static_assert(std::is_same_v<vstd::extent<int[2]>::value_type, std::size_t>);
static_assert(std::is_same_v<vstd::alignment_of<int>::value_type, std::size_t>);

} // namespace

int main()
{
    VLIBCPP_TEST_EQ(vstd::alignment_of<int>::value, alignof(int));
    VLIBCPP_TEST_EQ(vstd::alignment_of<int>{}(), alignof(int));
    VLIBCPP_TEST_EQ(vstd::rank<int[4][5]>::value, 2U);
    VLIBCPP_TEST_EQ((vstd::extent<int[4][5], 1U>::value), 5U);
    VLIBCPP_TEST_EQ(static_cast<std::size_t>(vstd::extent<int[4][5]> {}), 4U);
    VLIBCPP_TEST(vstd::is_empty<empty>::value);
    VLIBCPP_TEST(vstd::is_polymorphic<poly> {});

    return vlibcpp_test::report_errors();
}
