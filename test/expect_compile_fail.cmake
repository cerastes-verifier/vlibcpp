# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# cmake -DBUILD_DIR=<dir> -DTARGET=<target> -DREGEX=<regex> -P expect_compile_fail.cmake
# Builds <target> in <dir>, which must fail with a diagnostic matching <regex>: a build that succeeds, or that fails
# for another reason, fails the test (test/CMakeLists.txt's vlibcpp_add_compile_fail_test).

foreach(variable IN ITEMS BUILD_DIR TARGET REGEX)
    if(NOT DEFINED ${variable})
        message(FATAL_ERROR "expect_compile_fail.cmake: ${variable} is not set")
    endif()
endforeach()

execute_process(COMMAND "${CMAKE_COMMAND}" --build "${BUILD_DIR}" --target "${TARGET}"
                RESULT_VARIABLE result
                OUTPUT_VARIABLE output
                ERROR_VARIABLE output)

if(result EQUAL 0)
    message(FATAL_ERROR "${TARGET} compiled, but must not:\n${output}")
endif()

if(NOT output MATCHES "${REGEX}")
    message(FATAL_ERROR "${TARGET} failed to compile, but without a diagnostic matching '${REGEX}':\n${output}")
endif()

message(STATUS "${TARGET} failed to compile, as expected ('${REGEX}')")
