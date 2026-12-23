# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# What the tests (test/) and the benchmarks (bench/) share: the flags of their programs, and the libraries.
#
# vlibcpp_require_googletest() and vlibcpp_require_benchmark(): make GTest::gtest and benchmark::benchmark available in
# the caller's directory.  An installed package is used when it links with this build's compiler and flags; otherwise the
# release pinned below is fetched and built with them.  "Installed" is not enough: a distribution's package is built
# against libstdc++ and does not link into the Clang configuration, which uses libc++.  A sanitizer build always fetches,
# so that the library is instrumented like the rest of the program.
#
# To build without a network, point FETCHCONTENT_SOURCE_DIR_GOOGLETEST and FETCHCONTENT_SOURCE_DIR_BENCHMARK at unpacked
# sources.  Change a pinned release and its hash together.
include(FetchContent)

# Sanitizers for every test and benchmark program (scripts/check.sh's <compiler>-asan configs): "" (none) or
# "address,undefined".
set(VLIBCPP_SANITIZE "" CACHE STRING "-fsanitize= list for the tests and benchmarks: empty or address,undefined")
set(vlibcpp_sanitize_options -fsanitize=${VLIBCPP_SANITIZE} -fno-sanitize-recover=all -fno-omit-frame-pointer)

# The flags of every test and benchmark program; consumers of vlibcpp::vlibcpp get none of them.
add_library(vlibcpp_test_options INTERFACE)
target_compile_options(vlibcpp_test_options INTERFACE
    -Wall -Wextra -Werror
    -Wsign-conversion -Wconversion -Wundef -Wold-style-cast -Wfloat-equal -Wshadow -Wcast-qual -Wcast-align
    -Wdouble-promotion -Wformat=2
    $<$<CXX_COMPILER_ID:GNU>:-Wlogical-op -Wstack-protector>
    $<$<CXX_COMPILER_ID:Clang,AppleClang>:-Wnull-dereference -Wthread-safety -Wunused-lambda-capture -Wassign-enum>
)
if(VLIBCPP_SANITIZE)
    target_compile_options(vlibcpp_test_options INTERFACE ${vlibcpp_sanitize_options})
    target_link_options(vlibcpp_test_options INTERFACE -fsanitize=${VLIBCPP_SANITIZE})
endif()

# vlibcpp_set_standard(<target> <std>): exactly C++<std>, without GNU extensions.
function(vlibcpp_set_standard target std)
    set_target_properties("${target}" PROPERTIES CXX_STANDARD "${std}" CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
endfunction()

# vlibcpp_probe_installed(<result> <package> <version> <target> <source>): <result> is true if an installed <package>
# links <source>.  The probe is a project of its own, so a package that is found but unusable leaves no targets here.
function(vlibcpp_probe_installed result package version target source)
    set(${result} FALSE PARENT_SCOPE)
    if(VLIBCPP_SANITIZE)
        message(STATUS "${package}: a sanitizer build uses the fetched release")
        return()
    endif()
    # A PROJECT try_compile takes nothing from this build by itself: -stdlib=libc++ is in CMAKE_CXX_FLAGS.
    try_compile(usable
                PROJECT vlibcpp_probe
                SOURCE_DIR "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/probe"
                BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}/probe_${package}"
                NO_CACHE
                CMAKE_FLAGS "-DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}" "-DCMAKE_CXX_FLAGS=${CMAKE_CXX_FLAGS}"
                            "-DCMAKE_EXE_LINKER_FLAGS=${CMAKE_EXE_LINKER_FLAGS}"
                            "-DPROBE_PACKAGE=${package}" "-DPROBE_VERSION=${version}" "-DPROBE_TARGET=${target}"
                            "-DPROBE_SOURCE=${source}" "-D${package}_DIR=${${package}_DIR}"
                            "-DCMAKE_PREFIX_PATH=${CMAKE_PREFIX_PATH}")
    if(usable)
        message(STATUS "${package}: using the installed package")
    else()
        message(STATUS "${package}: no installed package links with this build; using the fetched release")
    endif()
    set(${result} ${usable} PARENT_SCOPE)
endfunction()

# vlibcpp_build_fetched(<target>...): how a fetched library is built: as C++20, without warnings, and with the
# sanitizers, which the program that links it brings only for itself.
function(vlibcpp_build_fetched)
    foreach(target IN LISTS ARGN)
        vlibcpp_set_standard(${target} 20)
        target_compile_options(${target} PRIVATE -w)
        if(VLIBCPP_SANITIZE)
            target_compile_options(${target} PRIVATE ${vlibcpp_sanitize_options})
        endif()
    endforeach()
endfunction()

macro(vlibcpp_require_googletest)
    vlibcpp_probe_installed(vlibcpp_gtest_installed GTest 1.14 GTest::gtest gtest.cpp)
    if(vlibcpp_gtest_installed)
        find_package(GTest 1.14 CONFIG REQUIRED)
    else()
        set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
        set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(googletest
                             URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.tar.gz
                             URL_HASH SHA256=6e3191c1455468b3fc35a417fb565c1c5071aee1b7e7f85e30cf48a98d37d8b5
                             EXCLUDE_FROM_ALL SYSTEM)
        FetchContent_MakeAvailable(googletest)
        vlibcpp_build_fetched(gtest)
    endif()
endmacro()

macro(vlibcpp_require_benchmark)
    vlibcpp_probe_installed(vlibcpp_benchmark_installed benchmark 1.8 benchmark::benchmark benchmark.cpp)
    if(vlibcpp_benchmark_installed)
        find_package(benchmark 1.8 CONFIG REQUIRED)
    else()
        set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
        set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
        set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(benchmark
                             URL https://github.com/google/benchmark/archive/refs/tags/v1.9.5.tar.gz
                             URL_HASH SHA256=9631341c82bac4a288bef951f8b26b41f69021794184ece969f8473977eaa340
                             EXCLUDE_FROM_ALL SYSTEM)
        FetchContent_MakeAvailable(benchmark)
        vlibcpp_build_fetched(benchmark benchmark_main)
    endif()
endmacro()
