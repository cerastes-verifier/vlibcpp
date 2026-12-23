# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# vlibcpp's tests, with GoogleTest (cmake/VlibcppTestLibraries.cmake) and CTest (no Boost and no b2).  Every program is
# built and run once per C++ standard in VLIBCPP_TEST_CXX_STANDARDS that the compiler supports:
# - GoogleTest programs: check_cmake_version.cpp and every test/test_*.cpp.  Each TEST is the ctest test
#   <suite>.<test>.cxx<std>;
# - programs without it: quick.cpp and every example/*.cpp (what a user writes), as <name>.cxx<std>;
# - header checks: every header under include/ compiles on its own (and defines its include guard), twice, and before
#   and after the standard header of the same name; these are build targets, so a header that fails breaks the build;
# - compile-fail tests: a program that must not compile, with the diagnostic it must produce (compile_tests/);
# - consumer projects: cmake_subdir_test (add_subdirectory) and cmake_install_test (find_package after an install).
# Every program is built with the warnings of the owner's Boost libraries' test Jamfiles, as errors.

if(NOT CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    message(FATAL_ERROR "vlibcpp's tests support GCC and Clang only (${CMAKE_CXX_COMPILER_ID})")
endif()

set(VLIBCPP_TEST_CXX_STANDARDS "20;23;26" CACHE STRING "The C++ standards the tests are built with, where supported")

set(standards)
foreach(std IN LISTS VLIBCPP_TEST_CXX_STANDARDS)
    if("cxx_std_${std}" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
        list(APPEND standards "${std}")
    else()
        message(STATUS "vlibcpp: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION} has no C++${std}: skipped")
    endif()
endforeach()
if(NOT standards)
    message(FATAL_ERROR "vlibcpp: none of the standards in VLIBCPP_TEST_CXX_STANDARDS (${VLIBCPP_TEST_CXX_STANDARDS}) "
                        "is supported by ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
endif()

include(GoogleTest)
vlibcpp_require_googletest()

# main.cpp, once per standard for every GoogleTest program.
foreach(std IN LISTS standards)
    add_library("vlibcpp_test_main.cxx${std}" STATIC main.cpp)
    target_link_libraries("vlibcpp_test_main.cxx${std}" PUBLIC GTest::gtest PRIVATE vlibcpp_test_options)
    vlibcpp_set_standard("vlibcpp_test_main.cxx${std}" "${std}")
endforeach()

# UBSan's reports (the <compiler>-asan configs) come with a stack trace.
set(test_properties ENVIRONMENT "UBSAN_OPTIONS=print_stacktrace=1" TIMEOUT 120)

# vlibcpp_add_gtest(<name> <source>): the program <name>.cxx<std> for each standard, and a ctest test
# <suite>.<test>.cxx<std> for each TEST(<suite>, <test>) in <source>.  Each ctest test is a process of its own.  A new
# TEST needs no change here.
function(vlibcpp_add_gtest name source)
    foreach(std IN LISTS standards)
        set(target "${name}.cxx${std}")
        add_executable("${target}" "${source}")
        target_link_libraries("${target}" PRIVATE vlibcpp::vlibcpp vlibcpp_test_options "vlibcpp_test_main.cxx${std}")
        vlibcpp_set_standard("${target}" "${std}")
        gtest_discover_tests("${target}"
                             TEST_SUFFIX ".cxx${std}"
                             DISCOVERY_MODE PRE_TEST
                             DISCOVERY_TIMEOUT 60
                             PROPERTIES ${test_properties})
    endforeach()
endfunction()

# vlibcpp_add_run_test(<name> <source>): the test <name>.cxx<std> for each standard builds <source>, a program with its
# own main and without GoogleTest, and runs it; it passes when the program returns 0.
function(vlibcpp_add_run_test name source)
    foreach(std IN LISTS standards)
        set(target "${name}.cxx${std}")
        add_executable("${target}" "${source}")
        target_link_libraries("${target}" PRIVATE vlibcpp::vlibcpp vlibcpp_test_options)
        vlibcpp_set_standard("${target}" "${std}")
        add_test(NAME "${target}" COMMAND "${target}")
        set_tests_properties("${target}" PROPERTIES ${test_properties})
    endforeach()
endfunction()

# vlibcpp_add_compile_fail_test(<name> <source> <std> <regex>): building <source> as C++<std> must fail with a
# diagnostic that matches <regex> (expect_compile_fail.cmake), so it cannot pass by failing for another reason.  The
# target is left out of the build; the test builds it.  It is not linked to vlibcpp::vlibcpp, whose cxx_std_20 would
# raise the standard, nor to vlibcpp_test_options: without -Werror only a hard error fails the build.
function(vlibcpp_add_compile_fail_test name source std regex)
    add_executable("${name}" EXCLUDE_FROM_ALL "${source}")
    target_include_directories("${name}" PRIVATE $<TARGET_PROPERTY:vlibcpp,INTERFACE_INCLUDE_DIRECTORIES>)
    vlibcpp_set_standard("${name}" "${std}")
    add_test(NAME "${name}"
             COMMAND "${CMAKE_COMMAND}" "-DBUILD_DIR=${CMAKE_BINARY_DIR}" "-DTARGET=${name}" "-DREGEX=${regex}"
                     -P "${CMAKE_CURRENT_SOURCE_DIR}/expect_compile_fail.cmake")
    set_tests_properties("${name}" PROPERTIES RESOURCE_LOCK vlibcpp_build_tree)
endfunction()

# GoogleTest programs.
vlibcpp_add_gtest(check_cmake_version check_cmake_version.cpp)
foreach(std IN LISTS standards)
    target_compile_definitions("check_cmake_version.cxx${std}" PRIVATE
                               "VLIBCPP_TEST_PROJECT_VERSION=\"${PROJECT_VERSION}\"")
endforeach()

file(GLOB tests CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/test_*.cpp")
foreach(path IN LISTS tests)
    cmake_path(GET path STEM stem)
    vlibcpp_add_gtest("${stem}" "${path}")
endforeach()

# Programs without GoogleTest: quick.cpp, which the consumer projects below build too, and the examples, which
# the documentation includes (doc/modules/ROOT/examples is a link to example/).
vlibcpp_add_run_test(quick quick.cpp)

file(GLOB examples CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/example/*.cpp")
foreach(path IN LISTS examples)
    cmake_path(GET path STEM stem)
    vlibcpp_add_run_test("example.${stem}" "${path}")
endforeach()

# Header checks: one translation unit per header, form and standard, written into the build tree.
set(form_alone [=[
#include <@header@>
#ifndef @guard@
#  error "<@header@> does not define @guard@"
#endif
]=])
set(form_twice [=[
#include <@header@>
#include <@header@>
]=])
# A component header <vlibcpp/<name>.hpp> is named after the standard header <name>: both orders must compile.
set(form_std_first [=[
#if __has_include(<@std_header@>)
#  include <@std_header@>
#endif
#include <@header@>
]=])
set(form_vlibcpp_first [=[
#include <@header@>
#if __has_include(<@std_header@>)
#  include <@std_header@>
#endif
]=])

file(GLOB_RECURSE headers CONFIGURE_DEPENDS RELATIVE "${PROJECT_SOURCE_DIR}/include" "${PROJECT_SOURCE_DIR}/include/*.hpp")
foreach(std IN LISTS standards)
    set(sources)
    foreach(header IN LISTS headers)
        # vlibcpp.hpp -> VLIBCPP_HPP; vlibcpp/detail/config.hpp -> VLIBCPP_DETAIL_CONFIG_HPP
        string(REGEX REPLACE "\\.hpp$" "" stem "${header}")
        string(REPLACE "/" "_" flat "${stem}")
        string(TOUPPER "${flat}_HPP" guard)
        set(forms alone twice)
        if(header MATCHES "^vlibcpp/([^/]+)\\.hpp$")
            set(std_header "${CMAKE_MATCH_1}")
            list(APPEND forms std_first vlibcpp_first)
        endif()
        foreach(form IN LISTS forms)
            set(source "${CMAKE_CURRENT_BINARY_DIR}/headers/${flat}.${form}.cxx${std}.cpp")
            file(CONFIGURE OUTPUT "${source}" CONTENT "${form_${form}}" @ONLY)
            list(APPEND sources "${source}")
        endforeach()
    endforeach()
    add_library("vlibcpp_headers.cxx${std}" OBJECT ${sources})
    target_link_libraries("vlibcpp_headers.cxx${std}" PRIVATE vlibcpp::vlibcpp vlibcpp_test_options)
    vlibcpp_set_standard("vlibcpp_headers.cxx${std}" "${std}")
endforeach()

# Compile-fail tests.
vlibcpp_add_compile_fail_test(config_cxx17_fail compile_tests/config_cxx17_fail.cpp 17
                              "vlibcpp requires C\\+\\+20 or later")

vlibcpp_add_compile_fail_test(array_get_out_of_range_fail compile_tests/array_get_out_of_range_fail.cpp 20
                              "vstd::get: the index is out of range")
vlibcpp_add_compile_fail_test(array_tuple_element_out_of_range_fail
                              compile_tests/array_tuple_element_out_of_range_fail.cpp 20
                              "tuple_element of vstd::array: the index is out of range")
vlibcpp_add_compile_fail_test(array_deduction_mixed_types_fail compile_tests/array_deduction_mixed_types_fail.cpp 20
                              "vstd::array: deduction needs every initializer to have the same type")
vlibcpp_add_compile_fail_test(array_to_array_multidimensional_fail
                              compile_tests/array_to_array_multidimensional_fail.cpp 20
                              "vstd::to_array: the element type is an array")
vlibcpp_add_compile_fail_test(array_to_array_not_copyable_fail compile_tests/array_to_array_not_copyable_fail.cpp 20
                              "vstd::to_array: the element type is not copy constructible")
vlibcpp_add_compile_fail_test(array_to_array_not_movable_fail compile_tests/array_to_array_not_movable_fail.cpp 20
                              "vstd::to_array: the element type is not move constructible")

# vstd::make_signed and make_unsigned: the Mandates (not an integral or enumeration type, or cv bool).
foreach(test IN ITEMS make_signed_bool make_signed_const_bool make_signed_float make_signed_pointer make_signed_class
                      make_unsigned_bool make_unsigned_float make_unsigned_pointer make_unsigned_reference)
    string(REGEX MATCH "^make_(un)?signed" trait "${test}")
    vlibcpp_add_compile_fail_test(type_traits_${test}_fail compile_tests/type_traits_${test}_fail.cpp 20
                                  "vstd::${trait}: the type is not an integral or enumeration type other than bool")
endforeach()

# The deprecated traits, each in the first standard that deprecates it (the source makes the warning an error).
vlibcpp_add_compile_fail_test(type_traits_is_pod_deprecated_fail compile_tests/type_traits_is_pod_deprecated_fail.cpp 20
                              "vstd::is_pod_v is deprecated in C\\+\\+20")
if("cxx_std_23" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
    vlibcpp_add_compile_fail_test(type_traits_aligned_storage_deprecated_fail
                                  compile_tests/type_traits_aligned_storage_deprecated_fail.cpp 23
                                  "vstd::aligned_storage_t is deprecated in C\\+\\+23")
endif()
if("cxx_std_26" IN_LIST CMAKE_CXX_COMPILE_FEATURES)
    vlibcpp_add_compile_fail_test(type_traits_is_trivial_deprecated_fail
                                  compile_tests/type_traits_is_trivial_deprecated_fail.cpp 26
                                  "vstd::is_trivial_v is deprecated in C\\+\\+26")
endif()

# Consumer projects, built with this build's compiler and flags by ctest --build-and-test, and run.
# cmake_subdir_test adds this source tree with add_subdirectory.
add_test(NAME cmake_subdir_test
         COMMAND "${CMAKE_CTEST_COMMAND}"
                 --build-and-test "${CMAKE_CURRENT_SOURCE_DIR}/cmake_subdir_test"
                                  "${CMAKE_CURRENT_BINARY_DIR}/cmake_subdir_test"
                 --build-generator "${CMAKE_GENERATOR}"
                 --build-options "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}" "-DCMAKE_CXX_FLAGS=${CMAKE_CXX_FLAGS}"
                                 "-DVLIBCPP_CERASTES_INCLUDE_DIR=${VLIBCPP_CERASTES_INCLUDE_DIR}"
                 --test-command "${CMAKE_CTEST_COMMAND}" --output-on-failure)

# cmake_install_test finds the package installed into a prefix in the build tree, and nothing else: <cerastes.h> is
# found through the installed vlibcppConfig.cmake.
set(install_prefix "${CMAKE_CURRENT_BINARY_DIR}/cmake_install_test/prefix")
add_test(NAME cmake_install_test.install
         COMMAND "${CMAKE_COMMAND}" --install "${PROJECT_BINARY_DIR}" --prefix "${install_prefix}")
set_tests_properties(cmake_install_test.install PROPERTIES FIXTURES_SETUP vlibcpp_installed)
add_test(NAME cmake_install_test
         COMMAND "${CMAKE_CTEST_COMMAND}"
                 --build-and-test "${CMAKE_CURRENT_SOURCE_DIR}/cmake_install_test"
                                  "${CMAKE_CURRENT_BINARY_DIR}/cmake_install_test/build"
                 --build-generator "${CMAKE_GENERATOR}"
                 --build-options "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}" "-DCMAKE_CXX_FLAGS=${CMAKE_CXX_FLAGS}"
                                 "-DCMAKE_PREFIX_PATH=${install_prefix}"
                 --test-command "${CMAKE_CTEST_COMMAND}" --output-on-failure)
set_tests_properties(cmake_install_test PROPERTIES FIXTURES_REQUIRED vlibcpp_installed)
