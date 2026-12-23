# Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
# SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#
# vlibcpp: the verified C++ standard library for cerastes, header-only.  One target, vlibcpp::vlibcpp, an interface
# library that requires C++20 and puts include/ and the directory of <cerastes.h> on the include path.  It carries no
# warning or sanitizer flag: those are set on the tests and benchmarks only (cmake/VlibcppTestLibraries.cmake).
#
# Built as the top-level project, it also builds the tests (BUILD_TESTING, from CTest) and the benchmarks
# (VLIBCPP_BENCHMARKS), and installs the headers with a CMake package (find_package(vlibcpp)) and a pkg-config file.
# Added with add_subdirectory, it defines the target only.

cmake_minimum_required(VERSION 3.25)

project(vlibcpp VERSION 0.1.0 LANGUAGES CXX)

# <cerastes.h> belongs to cerastes and is never copied into vlibcpp, nor installed with it.
set(VLIBCPP_CERASTES_INCLUDE_DIR "${PROJECT_SOURCE_DIR}/../cerastes/include"
    CACHE PATH "The directory that holds <cerastes.h> (cerastes's include/)")
cmake_path(ABSOLUTE_PATH VLIBCPP_CERASTES_INCLUDE_DIR NORMALIZE)

if(NOT EXISTS "${VLIBCPP_CERASTES_INCLUDE_DIR}/cerastes.h")
    message(FATAL_ERROR "<cerastes.h> is not in VLIBCPP_CERASTES_INCLUDE_DIR (${VLIBCPP_CERASTES_INCLUDE_DIR}): check out "
                        "cerastes next to vlibcpp, or pass -DVLIBCPP_CERASTES_INCLUDE_DIR=<cerastes>/include")
endif()

include(GNUInstallDirs)

add_library(vlibcpp INTERFACE)

add_library(vlibcpp::vlibcpp ALIAS vlibcpp)

# The cerastes directory is a build-tree path only: the installed package finds it again (cmake/vlibcppConfig.cmake.in).
target_include_directories(vlibcpp INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${VLIBCPP_CERASTES_INCLUDE_DIR}>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(vlibcpp INTERFACE cxx_std_20)

if(PROJECT_IS_TOP_LEVEL)

    # Tests (GoogleTest) and benchmarks (Google Benchmark) are for vlibcpp's own builds: a project that adds vlibcpp as
    # a subdirectory gets neither, and fetches nothing.
    option(VLIBCPP_BENCHMARKS "Build the benchmarks in bench/ (scripts/check.sh's <compiler>-bench configs)" OFF)

    include(CTest)

    if(BUILD_TESTING OR VLIBCPP_BENCHMARKS)

        include(cmake/VlibcppTestLibraries.cmake)

    endif()

    if(BUILD_TESTING)

        add_subdirectory(test)

    endif()

    if(VLIBCPP_BENCHMARKS)

        add_subdirectory(bench)

    endif()

    # Installation and config-file package generation.  vlibcpp is header-only and the same on every architecture, so
    # its CMake package and its pkg-config file go under share/.
    include(CMakePackageConfigHelpers)

    install(DIRECTORY "include/"
            DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )

    install(TARGETS vlibcpp
            EXPORT vlibcppTargets
    )

    install(EXPORT vlibcppTargets
            FILE vlibcppTargets.cmake
            NAMESPACE vlibcpp::
            DESTINATION "${CMAKE_INSTALL_DATADIR}/cmake/vlibcpp"
    )

    configure_package_config_file(
            "${PROJECT_SOURCE_DIR}/cmake/vlibcppConfig.cmake.in"
            "${PROJECT_BINARY_DIR}/vlibcppConfig.cmake"
            INSTALL_DESTINATION "${CMAKE_INSTALL_DATADIR}/cmake/vlibcpp"
    )

    # 0.x releases promise no compatibility between minor versions.
    write_basic_package_version_file(
            "${PROJECT_BINARY_DIR}/vlibcppConfigVersion.cmake"
            VERSION ${PROJECT_VERSION}
            COMPATIBILITY SameMinorVersion
            ARCH_INDEPENDENT
    )

    install(FILES
            "${PROJECT_BINARY_DIR}/vlibcppConfig.cmake"
            "${PROJECT_BINARY_DIR}/vlibcppConfigVersion.cmake"
            DESTINATION "${CMAKE_INSTALL_DATADIR}/cmake/vlibcpp"
    )

    # The .pc file finds the prefix from its own directory, so an installed tree can be moved.
    file(RELATIVE_PATH VLIBCPP_PC_PREFIX "${CMAKE_INSTALL_FULL_DATADIR}/pkgconfig" "${CMAKE_INSTALL_PREFIX}")

    configure_file(
            "${PROJECT_SOURCE_DIR}/cmake/vlibcpp.pc.in"
            "${PROJECT_BINARY_DIR}/vlibcpp.pc"
            @ONLY
    )

    install(FILES
            "${PROJECT_BINARY_DIR}/vlibcpp.pc"
            DESTINATION "${CMAKE_INSTALL_DATADIR}/pkgconfig"
    )

endif()
