# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# A consumer that adds vlibcpp's source tree with add_subdirectory (run by test/CMakeLists.txt's cmake_subdir_test).

cmake_minimum_required(VERSION 3.25)

project(cmake_subdir_test LANGUAGES CXX)

add_subdirectory(../.. vlibcpp)

add_executable(quick ../quick.cpp)
target_link_libraries(quick vlibcpp::vlibcpp)

enable_testing()
add_test(NAME quick COMMAND quick)

add_custom_target(check COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -C $<CONFIG>)
