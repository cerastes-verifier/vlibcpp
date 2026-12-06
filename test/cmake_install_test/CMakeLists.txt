# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# A consumer of an installed vlibcpp (run by test/CMakeLists.txt's cmake_install_test, with CMAKE_PREFIX_PATH set to
# the prefix it installed into).

cmake_minimum_required(VERSION 3.25)

project(cmake_install_test LANGUAGES CXX)

find_package(vlibcpp REQUIRED)

add_executable(quick ../quick.cpp)
target_link_libraries(quick vlibcpp::vlibcpp)

enable_testing()
add_test(NAME quick COMMAND quick)

add_custom_target(check COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -C $<CONFIG>)
