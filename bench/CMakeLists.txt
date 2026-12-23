# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# Google Benchmark programs, one per component: <component>_bench, from <component>_bench.cpp, as C++20.  Each measures
# vstd beside the platform's std.  Measure in a Release build (scripts/check.sh's <compiler>-bench configs).  ctest runs
# each program for one iteration per benchmark, which checks only that it works.

file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*_bench.cpp")
if(NOT sources)
    message(STATUS "vlibcpp: bench/ has no <component>_bench.cpp yet")
    return()
endif()

vlibcpp_require_benchmark()

foreach(source IN LISTS sources)
    cmake_path(GET source STEM program)
    add_executable("${program}" "${source}")
    target_link_libraries("${program}" PRIVATE vlibcpp::vlibcpp vlibcpp_test_options benchmark::benchmark_main)
    vlibcpp_set_standard("${program}" 20)
    add_test(NAME "bench.${program}" COMMAND "${program}" --benchmark_min_time=1x)
    set_tests_properties("bench.${program}" PROPERTIES TIMEOUT 120)
endforeach()
