# vlibcpp
The Verified C++ Standard Library

|                  | Main |
|------------------|------|
| Github Actions   | [![CI](https://github.com/cerastes-verifier/vlibcpp/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/cerastes-verifier/vlibcpp/actions/workflows/ci.yml) |
| Docs             | [![Docs](https://github.com/cerastes-verifier/vlibcpp/actions/workflows/docs.yml/badge.svg?branch=main)](https://github.com/cerastes-verifier/vlibcpp/actions/workflows/docs.yml) |
---

vlibcpp is the C++ standard library of [cerastes](https://cerastes.dev), a deductive verifier for C and C++.
Its functions are to carry cerastes contracts (the `CERASTES_*` macros of `<cerastes.h>`) that state what each function
computes; cerastes reads them when it verifies a program that uses vlibcpp. With an ordinary compiler the macros expand
to nothing, so vlibcpp's headers are ordinary C++.

vlibcpp is at its start: it has its framework (the headers' configuration, the build, the tests and the documentation)
and three components, `vstd::array` (`<vlibcpp/array.hpp>`), the concepts of `<concepts>` (`<vlibcpp/concepts.hpp>`)
and the type traits of `<type_traits>` (`<vlibcpp/type_traits.hpp>`). Its contracts are type-checked by cerastes's front
end but not verified yet: `cerastes verify` does not support templates.

# How To Use The Library

This library is header-only and requires C++20 or newer, GCC or Clang, and `<cerastes.h>` from a
[cerastes](https://github.com/cerastes-verifier/cerastes) checkout. It has no other dependency; its own tests use
GoogleTest, which CMake downloads if it is not installed.

## CMake

```sh
git clone https://github.com/cerastes-verifier/cerastes
git clone https://github.com/cerastes-verifier/vlibcpp
cmake -S vlibcpp -B vlibcpp/build -DBUILD_TESTING=OFF   # or -DCMAKE_INSTALL_PREFIX=/your/custom/path
cmake --install vlibcpp/build
```

then you can use `find_package(vlibcpp REQUIRED)` and link `vlibcpp::vlibcpp`, or add the source tree with
`add_subdirectory(vlibcpp)`. The project finds `<cerastes.h>` in `../cerastes/include`; set
`VLIBCPP_CERASTES_INCLUDE_DIR` to use another directory.

# Supported Platforms

The CI workflow (`.github/workflows/ci.yml`) builds and runs the tests with C++20, C++23 and C++26, on Linux x86-64
(GCC 16, and Clang 21 with libc++ 21) and on macOS arm64 (Apple Clang and GCC 16), the platforms and compilers of
cerastes.

# Synopsis

Each component of the standard library is a header `<vlibcpp/<component>.hpp>`, and its names are in the namespace
`vstd`:

```cpp
namespace vstd {

// <vlibcpp/array.hpp>
template <typename T, std::size_t N> struct array;           // the counterpart of std::array
template <typename T, std::size_t N> constexpr array<std::remove_cv_t<T>, N> to_array(T (&a)[N]);
template <std::size_t I, typename T, std::size_t N> constexpr T& get(array<T, N>& a) noexcept;
// and the other overloads, == and <=>, and swap

// <vlibcpp/concepts.hpp>
template <typename T> concept integral = /* ... */;          // and the whole of <concepts>, as vstd's own concepts
namespace ranges { inline constexpr /* ... */ swap; }

// <vlibcpp/type_traits.hpp>
template <typename T, T v> struct integral_constant;         // and the whole of <type_traits>, as vstd's own templates
template <typename T> inline constexpr bool is_integral_v = /* ... */;
template <typename T> using remove_cvref_t = /* ... */;

// Components, as they are added

} // namespace vstd
```

The entire library can be conveniently included with `#include <vlibcpp.hpp>`

# Full Documentation

The complete documentation can be found at: https://cerastes.dev/vlibcpp/doc/

# Help and feedback

* **[GitHub Issues](https://github.com/cerastes-verifier/vlibcpp/issues)** for bug reports. Search before opening a new one.

# License

vlibcpp is available under the Boost Software License 1.0 ([LICENSE-BSL](LICENSE-BSL)) or, at your option, the Apache
License v2.0 with LLVM Exceptions ([LICENSE-APACHE](LICENSE-APACHE)).
