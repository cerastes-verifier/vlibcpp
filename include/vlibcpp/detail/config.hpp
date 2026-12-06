// Part of vlibcpp, under the Apache License v2.0 with LLVM Exceptions or the Boost Software License 1.0.
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
//
// The configuration every vlibcpp header includes first: the language check, the library's version and the cerastes
// annotation macros.

#ifndef VLIBCPP_DETAIL_CONFIG_HPP
#define VLIBCPP_DETAIL_CONFIG_HPP

#if !defined(__cplusplus) || __cplusplus < 202002L
#  error "vlibcpp requires C++20 or later"
#endif

// The version of vlibcpp, kept equal to project(VERSION) in CMakeLists.txt (test/check_cmake_version.cpp checks it).
// VLIBCPP_VERSION is major * 100000 + minor * 100 + patch, the encoding of BOOST_VERSION.
#define VLIBCPP_VERSION_MAJOR 0
#define VLIBCPP_VERSION_MINOR 1
#define VLIBCPP_VERSION_PATCH 0
#define VLIBCPP_VERSION (VLIBCPP_VERSION_MAJOR * 100000 + VLIBCPP_VERSION_MINOR * 100 + VLIBCPP_VERSION_PATCH)

// The CERASTES_* contract macros.  The header belongs to cerastes and is never copied here: its directory is put on the
// include path by the CMake target vlibcpp::vlibcpp (VLIBCPP_CERASTES_INCLUDE_DIR).  With an ordinary compiler the
// macros expand to nothing.
#include <cerastes.h>

#endif // VLIBCPP_DETAIL_CONFIG_HPP
