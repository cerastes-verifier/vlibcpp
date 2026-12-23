# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What this is

vlibcpp (`cerastes-verifier/vlibcpp`) is the verified C++ standard library that integrates with cerastes, a deductive
verifier for C and C++, checked out at `../cerastes`. Its C counterparts are vlibc (`../vlibc`) and vlibm (`../vlibm`).

- Each component goes in the header `<vlibcpp/<component>.hpp>` (`include/vlibcpp/<component>.hpp`), with its names in
  the namespace `vstd` (owner, 2026-12-06). That `<component>` is the name of the standard library header it
  corresponds to is an assumption, not yet confirmed by the owner: the header checks compile each component before
  and after the standard header of its name.
- `<vlibcpp.hpp>` is the convenience header: it includes every component header.
- The repository mirrors the layout of the owner's Boost libraries (the models are `boostorg/int128`, `decimal` and
  `charconv`), with CMake and CTest only: no B2, no `build.jam`, no Jamfiles (owner, 2026-12-06).

Status: the framework and three components, `vstd::array` (`<vlibcpp/array.hpp>`, 2026-12-06), the type traits
(`<vlibcpp/type_traits.hpp>`, 2026-12-06, written ahead of cerastes's M5.0, which decides how cerastes reads type
traits: `../cerastes/plan.md`, "Before M5") and the concepts (`<vlibcpp/concepts.hpp>`, 2026-12-23, written ahead of
cerastes's M5 and M6). The framework is the configuration header, CMake (target, install, package), the tests, CI, and
the documentation at https://cerastes.dev/vlibcpp/doc/. `cerastes verify` rejects every template (exit 2,
`cerastes-unsupported_declaration`), so it rejects any program that includes a vlibcpp component header or
`<vlibcpp.hpp>`: the contracts are type-checked by cerastes's front end (`scripts/check_contracts.sh`), not verified.
vlibcpp's design has no cerastes decision yet: what is trusted, what is verified, and how `vstd` relates to the
platform's `std`. `vstd::array` is its own class template, not an alias of `std::array` (an assumption, not yet
confirmed by the owner), so it is not one of the standard's tuple-like types. vlibc's design (cerastes decisions 0030
and 0048: the shim directory, `vlibc_` names, trust tags) is not vlibcpp's, so check with the owner before adopting any
of it. cerastes cannot verify uses of C++ classes and templates yet (its installation page, "Known limitations"); check
`../cerastes/plan.md` before assuming what cerastes reads.

## Commands

- `scripts/check.sh` configures, builds and tests with both of this platform's CI compilers, in `build/gcc` and
  `build/clang`. `scripts/check.sh clang` (or `gcc`) runs one. `<cc>-asan` adds AddressSanitizer and UBSan
  (RelWithDebInfo, in `build/<cc>-asan`), and `<cc>-bench` is Release with the benchmarks; `scripts/check.sh all` runs
  all six. The CMake options are `VLIBCPP_SANITIZE` and `VLIBCPP_BENCHMARKS`.
  The compilers are fixed per platform in the script:
  - Linux: `g++-16`, and `clang++-21` with `-stdlib=libc++` (cerastes's Linux front end reads libc++ 21). `clang-asan`
    needs Ubuntu's `libclang-rt-21-dev`, which CI installs.
  - macOS: Homebrew's `g++-16`, and the Command Line Tools' `clang++`.
- Every run test is built and run once per standard in `VLIBCPP_TEST_CXX_STANDARDS` (20, 23 and 26) that the compiler
  supports, named `<suite>.<test>.cxx<std>` (a GoogleTest `TEST`) or `<name>.cxx<std>` (`quick` and the examples). One
  test after a first `check.sh`:
  `cmake --build build/gcc && ctest --test-dir build/gcc -R '^array\.at_throws\.cxx20$'`. A test program also runs by
  itself, with GoogleTest's options: `build/gcc/test/test_array.cxx20 --gtest_filter='array.at_*'`.
- To measure, once there is a benchmark: `scripts/check.sh gcc-bench`, then
  `build/gcc-bench/bench/<component>_bench`. ctest runs each benchmark program for one iteration only
  (`bench.<component>_bench`), as a check that it works.
- `<cerastes.h>` comes from `../cerastes/include`. To use another directory, set `VLIBCPP_CERASTES_INCLUDE_DIR`: as an
  environment variable for `check.sh`, or as a cache variable for CMake.
- `scripts/check_contracts.sh [file]...` runs cerastes's front end (`../cerastes/scripts/cerastes-fe.sh --c++20`) over
  every `test/test_*.cpp` and `example/*.cpp`, or the files named. A file fails on an error, or on a warning in
  `include/` (`cerastes verify` makes some warnings errors, such as an unrecognized `#pragma GCC`). GCC and Clang never
  see the contracts (the macros expand to nothing), so this is the only check that they parse and type-check in every
  instance the tests create. It needs a built cerastes (`CERASTES_ROOT`, default `../cerastes`; `scripts/bootstrap.sh`
  there) and is not run in CI. It is slow: tens of seconds per file, so run one process per file, a few at once. Read
  its exit status, not piped output.
  `VLIBCPP_CONTRACTS_STD=c++23` (or `c++26`) runs it as that standard instead: the C++23 and C++26 parts of a header
  (such as `is_scoped_enum` or `is_virtual_base_of`) are only type-checked that way.
- `doc/build_antora.sh` builds the documentation into `build/doc`. It runs `npm ci` in `doc/`, checks the UI bundle's
  SHA-256, and fails on any Antora warning.
- CI:
  - `.github/workflows/ci.yml` runs `scripts/check.sh <cc> <cc>-asan` for each compiler on `ubuntu-26.04` (x86-64) and
    `xcode-27` (arm64), the runners of vlibc and cerastes. It checks out cerastes's `include/` next to vlibcpp at the
    commit in `CERASTES_COMMIT`. Move that commit deliberately, to a commit on cerastes's `main`.
  - `.github/workflows/docs.yml` builds the docs on pull requests, and deploys them to GitHub Pages from `main`.

## Testing: GoogleTest and Google Benchmark

These are the defaults (owner, 2026-12-23, as in vlibc): every new test is a GoogleTest test and every new benchmark a
Google Benchmark one. Don't write a test with its own `main`, or a hand-written timing loop. The exceptions are what
GoogleTest cannot express: the compile-fail tests, the header checks, the consumer projects, and `quick.cpp` and the
examples, which are what a user writes.

- **A test** is a `TEST(<suite>, <test>)` in `test/test_<suite>.cpp`. The file and the `TEST` are found by themselves.
  It includes `check.hpp`, not `<gtest/gtest.h>`. `test/main.cpp` is the `main` of every test program; don't link
  `gtest_main`.
- **The checks** are vlibc's (`test/check.hpp`): `CHECK(cond)`, and for equality `CHECK_EQ_INT`, `CHECK_EQ_SIZE`
  (`std::size_t`) and `CHECK_EQ_PTR`, which also report both values. `CHECK_EQ_STR` (`std::string` or `const char*`, by
  the characters) is vlibcpp's own. A failed check returns from its function, which must return `void`. Compare other
  types (enumerations, comparison categories, iterators, whole arrays) with `CHECK(a == b)`.
- **cerastes's front end never sees GoogleTest:** `check_contracts.sh` parses the tests, the front end refuses
  GoogleTest's macros when its headers are not system headers, and reading the headers takes it about 50 s a file. So
  under `__EDG__` `check.hpp` defines `TEST` as a plain function. A test that uses anything else of GoogleTest's
  (`EXPECT_*`, `TEST_F`, `TYPED_TEST`) must put it under `!defined(__EDG__)`, and its contracts are then not checked.
- **A benchmark** goes in `bench/<component>_bench.cpp` (found by itself), with the platform's `std` beside `vstd`.
  Measure only in a `-bench` config. There is none yet, and CI does not run the `-bench` configs: add them to
  `ci.yml`'s matrix with the first benchmark, as in vlibc.
- **Where the libraries come from:** `cmake/VlibcppTestLibraries.cmake` (after vlibc's; keep the pinned releases equal)
  uses an installed package if a probe program links with it under this build's compiler and flags, and otherwise
  fetches the release pinned there by hash (a distribution's package uses libstdc++, so it does not link into the Linux
  Clang configs). Sanitizer configs always fetch, so that the library is instrumented. Offline:
  `-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=<dir>` and `-DFETCHCONTENT_SOURCE_DIR_BENCHMARK=<dir>`. A project that adds
  vlibcpp as a subdirectory gets no tests and no fetch.
- The libraries are for `test/` and `bench/` only. Nothing in `include/` or `example/` may depend on them.

## Layout

- `include/vlibcpp/detail/config.hpp` is included first by every vlibcpp header. It rejects anything before C++20,
  defines `VLIBCPP_VERSION_MAJOR`/`_MINOR`/`_PATCH` and `VLIBCPP_VERSION` (`BOOST_VERSION`'s encoding), and includes
  `<cerastes.h>`. The version equals `project(VERSION)` in `CMakeLists.txt`, and `test/check_cmake_version.cpp`
  checks it, so change both together. The version macros are kept out of `<vlibcpp/version.hpp>`, which is left for
  a component named after `<version>`.
- `include/vlibcpp/type_traits.hpp`: every name of `<type_traits>` in C++20, 23 and 26, all of them available from
  C++20, as vstd's own class templates (not aliases of `std`'s). It uses no `std` trait. Of `std` it uses `std::swap`
  (the swappable context of [swappable.requirements] is defined with it), `std::reference_wrapper` (INVOKE,
  `unwrap_reference`) and `<stdfloat>`'s types. No `__has_include` in a header:
  `cerastes verify` does not support it (the `__STDCPP_*_T__` macros decide whether `<stdfloat>` is included).
  - Each trait is defined in the language or by a compiler builtin. The table is on the docs page
    (`type_traits.adoc`, "How Each Trait Is Defined") and in the header's opening comment. Keep the two, and the tests,
    in step: it is what cerastes's M5.0 needs to know (which traits are builtins it must model, which are ordinary
    templates).
  - A builtin every compiler must have stops the header with `#error` when missing. A facility whose builtin some
    compilers lack has a `VLIBCPP_HAS_*` macro, always defined to 0 or 1 (`-Wundef`), and exists only where it is 1.
    The builtins alone decide, so the values are the same in every mode. On this machine GCC 16 lacks
    `__builtin_is_within_lifetime`, and Clang 21 and cerastes's front end lack
    `__builtin_is_pointer_interconvertible_with_class` and `__builtin_is_corresponding_member`. The front end has
    `__builtin_is_within_lifetime`, but with a `void*` parameter (a pointer to const is refused) and never as a
    constant expression, so `VLIBCPP_HAS_IS_WITHIN_LIFETIME` is 0 there (`!defined(__EDG__)`). Apple Clang on the
    macOS runner is not measured.
  - Not yet confirmed by the owner, all recorded on the docs page:
    - The integral types include `__int128`. The floating-point types are the standard ones plus C++23's
      `__STDCPP_*_T__` types: not `__float128`, not `_Float16` outside them. libstdc++ and libc++ disagree with each
      other here.
    - `vstd::common_type` and `vstd::common_reference` see only vstd's specializations, not `std`'s.
    - `is_invocable_r` applies P2255 (no binding of a reference result to a temporary) in every standard, as
      libstdc++ does (libc++ 21 does not).
    - `aligned_storage`'s default alignment.
    - The omitted names: `result_of` and `is_literal_type` (removed in C++20); the reflection and relocation
      traits; `constant_wrapper` and `cw` (the C++26 draft declares them in `<utility>`, though libstdc++ 16 has an
      older form in `<type_traits>`).
  - No contract on `integral_constant`'s conversion function (the front end refuses it), `is_constant_evaluated` (its
    result depends on the evaluation context, which a contract cannot name: a design question for cerastes) or
    `is_within_lifetime` (consteval). The contracts of `is_pointer_interconvertible_with_class` and
    `is_corresponding_member` are never type-checked: the front end lacks their builtins, so it never sees them.
- `include/vlibcpp/concepts.hpp`: every name of `<concepts>`, with `vstd::ranges::swap`. The concepts are vstd's own,
  over vstd's traits (owner, 2026-12-23), and use no `std` trait or concept. The scope is `<concepts>` only:
  `three_way_comparable` belongs to `<compare>` (owner, 2026-12-23).
  - Each concept keeps the draft's conjuncts in the draft's order, because subsumption is observable. The header's
    opening comment and the docs page ("How Each Concept Is Defined") say what each rests on; keep the two in step.
  - No lambda in a concept's definition: cerastes's front end evaluates one that names a requires-parameter wrongly
    (`../cerastes/internal/notes/m5b.md`).
  - `detail::boolean_testable` is defined here, and `detail/synth_three_way.hpp` uses it.
  - cerastes's M5a design recognizes only the entity `std::integral` as marking an integral `T`; it must learn
    `vstd::integral` too (`../cerastes/internal/notes/m5.md`, "M5a Eligibility").
  - `ranges::swap` has no contract yet (the owner, 2026-12-23: annotations are not needed yet).
  - P2404 (move-only types in the comparison concepts of two types) applies in every standard, since the current draft
    has it (owner, 2026-12-23: do what the standard currently specifies). libstdc++ does the same; libc++ 21 does not.
- Include guards are `VLIBCPP_<PATH>_HPP`, after the path below `include/` (`vlibcpp/detail/config.hpp` has
  `VLIBCPP_DETAIL_CONFIG_HPP`, and `vlibcpp.hpp` has `VLIBCPP_HPP`). The tests check them.
- `CMakeLists.txt`: the interface target `vlibcpp::vlibcpp` requires `cxx_std_20` and puts `include/` and
  `VLIBCPP_CERASTES_INCLUDE_DIR` on the include path, and carries nothing else (no warning or sanitizer flags). As the
  top-level project it adds `test/` (`BUILD_TESTING`), `bench/` (`VLIBCPP_BENCHMARKS`) and the install rules: the
  headers, a CMake package (`share/cmake/vlibcpp`, `cmake/vlibcppConfig.cmake.in`) and a pkg-config file
  (`share/pkgconfig`, `cmake/vlibcpp.pc.in`). `<cerastes.h>` is never copied or installed. The installed package
  records the configured cerastes directory as an overridable default.
- `test/CMakeLists.txt`:
  - Every program is built with the owner's Boost test Jamfiles' warnings as errors (`vlibcpp_test_options`, in
    `cmake/VlibcppTestLibraries.cmake`).
  - Run tests: the GoogleTest programs `check_cmake_version.cpp` and every `test/test_*.cpp` (found by glob), and,
    without GoogleTest, `quick.cpp` and every `example/*.cpp` as `example.<name>`. vlibcpp depends on no Boost library.
  - Header checks: generated translation units in `build/<config>/test/headers/`. Every header compiles alone (and
    defines its guard) and twice. A component header also compiles before and after the standard header of its name.
    They are build targets, so a failing header breaks `cmake --build`.
  - Compile-fail tests: `vlibcpp_add_compile_fail_test(<name> <source> <std> <regex>)`. Through
    `expect_compile_fail.cmake`, the build must fail and print a diagnostic matching the regex.
    `compile_tests/config_cxx17_fail.cpp` checks that C++17 is rejected; `compile_tests/array_*_fail.cpp` check the
    static_assert messages of `<vlibcpp/array.hpp>`'s Mandates. `compile_tests/type_traits_make_*_fail.cpp` check
    `make_signed`'s and `make_unsigned`'s, and `type_traits_*_deprecated_fail.cpp` check each deprecation message in
    the first standard that deprecates it (the source makes `-Wdeprecated-declarations` an error).
  - The type traits tests share `test/type_traits_types.hpp` (the type matrix and the `VLIBCPP_CHECK_*` macros). They
    compare vstd with `std` where both libraries agree, and assert the draft's answer, or vlibcpp's documented choice,
    where they do not. Under `__EDG__` (`scripts/check_contracts.sh`) a few checks are skipped, each with its reason:
    the front end disagrees there, or is too slow on the full matrices.
  - `cmake_subdir_test` (`add_subdirectory`) and `cmake_install_test` (`find_package` against a prefix installed in
    the build tree) are run by `ctest --build-and-test` with the same compiler.
- `example/`: programs that the docs include. `doc/modules/ROOT/examples` is a link to `../../../example`, as in the
  Boost libraries, and every example is built and run as a test.
- `doc/` (Antora): `antora.yml`, `vlibcpp-playbook.yml`, `build_antora.sh`, `package.json` and `package-lock.json`
  (cerastes's exact pins), `.node-version` (cerastes's: 26), `modules/ROOT/{nav.adoc,pages/}`, and `ui/`.
  `ui/README.md` records `ui/`'s provenance: cerastes's vendored Antora default UI zip and brand assets,
  byte-identical, with vlibcpp's header, footer and `vlibcpp.css`.

## Code style

The owner's Boost libraries' style (as in vlibc, vlibm and cerastes decision 0051; the models are `boost/libs/int128`,
`decimal` and `charconv`), for every C++ file here, headers and tests included:
- Allman braces everywhere: functions, classes, structures, enumerations, lambda bodies, and
  `if`/`else`/`for`/`while`/`do`/`switch` put `{` on a line of its own. Every control statement has braces, even around
  one line. `else` and `else if` start their own line after the `}`.
- 4-space indentation, no tabs. In a `switch` the `case` labels are indented one level and their statements another.
  Preprocessor directives inside a function are indented to the code's level, with a blank line around them.
- Namespaces open on the same line (`namespace vstd {`) and close with `} // namespace vstd`.
- `*` and `&` belong to the type: `T* p`, `const T& r`; one declarator per declaration.
- Template type parameters are declared with `typename`, never `class`: `template <typename T>`,
  `template <typename T, typename = void>`, `template <typename... Ts>`, `[]<typename T>()` (owner, 2026-12-06). This
  holds in code shown in the docs and the README too.
- Unsigned literals carry `U` (`1U << 20U`); initialize with braces (`const std::uint64_t lo {a & UINT32_MAX};`), but keep
  parentheses where braces would select an `initializer_list` constructor.
- `if (`, `for (`, `while (`, `switch (` with a space; none between a function's name and `(`. Lines up to about 120
  columns.
- A function's contract macros, and a trailing requires-clause, go on their own lines, one level deeper than the
  declaration and before its `{`. Loop annotations (`CERASTES_INVARIANT`, `CERASTES_DECREASES`) stand on their own
  lines at the loop's level, just before it; the loop counter is declared before them. (The layout of
  `<vlibcpp/array.hpp>`, not yet confirmed by the owner.)

## Requirements for every component

The languages, CI and license rules are vlibcpp's. The contracts and documentation rules are carried over from vlibc
and vlibm, pending the owner's confirmation for vlibcpp.

- **Languages:** C++20 and later. Each test runs as C++20, C++23 and C++26; behaviour must not differ between them
  unless the standard says it does. C++20 is the baseline: everything compiles and runs with C++20, and features newer
  than C++20 may be behind version or feature-test macros (owner, 2026-12-06). `<vlibcpp/type_traits.hpp>` provides
  its C++23 and C++26 traits in C++20 mode too, behind its `VLIBCPP_HAS_*` macros where a builtin is needed (vlibcpp's
  choice); what depends on the mode there is the deprecation attributes and `<stdfloat>`'s types.
- **CI:** builds and runs in CI on Linux x86-64 and on macOS arm64, with GCC and with Clang on both, also under
  AddressSanitizer and UBSan. Don't rely on what only libstdc++, libc++ or one platform provides unless the other has
  its own path. On macOS, `g++` is Apple Clang, so GCC is invoked by its versioned name (`g++-16`).
- **License:** every file is dual-licensed under BSL-1.0 (`LICENSE-BSL`) and Apache-2.0 WITH LLVM-exception
  (`LICENSE-APACHE`), as vlibc and vlibm are (owner, 2026-12-06), and its header comment carries
  `SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception`. The exceptions are the UI files copied from
  cerastes, which keep cerastes's Apache-2.0 WITH LLVM-exception (`doc/ui/README.md`, "Licenses").
- **Contracts:** each function carries a cerastes contract that states what it computes, not only that it is safe to
  call.
- **Documentation:** each component has its page, and its examples live in `example/`.

## Cerastes annotations

- Contracts use the `CERASTES_*` macros from `<cerastes.h>` (source: `../cerastes/include/cerastes.h`). That header
  must be on the include path; don't copy it into this repo. `vlibcpp/detail/config.hpp` includes it.
- With an ordinary compiler the macros expand to nothing, so annotated code is plain C++. The exceptions are
  `CERASTES_PURE` and `CERASTES_PREDICATE`, which expand to `inline`. Under the cerastes front end each macro becomes a
  `[[cerastes::…]]` attribute.
- The attribute namespace is closed: read `<cerastes.h>` for its current list. Never write `assert` (use `check`); there
  is no `assume`.
- Write `CERASTES_PURE` and `CERASTES_PREDICATE` first in a declaration, before `static`, `constexpr` and the return
  type.
- Placement rules are in `../cerastes/internal/decisions/0006-annotation-language-v0.md`. The user docs are in
  `../cerastes/doc/modules/ROOT/pages/annotations.adoc`.
- Don't invent attributes or spec functions. If a contract needs one, raise it as a design question for cerastes.
- What cerastes's front end accepts in templates, found while writing `<vlibcpp/array.hpp>` (check with
  `scripts/check_contracts.sh` and an explicit instantiation such as `template struct vstd::array<int, 3>;`):
  - The contract of a member function of a class template is instantiated with the class, for every `T`, whether or not
    the member is called; a trailing requires-clause does not shield it. So a contract never applies `==` (or any other
    operation) to elements directly: element comparisons go through `vstd::detail::contract_equal`
    (`include/vlibcpp/detail/contracts.hpp`), a pure function that is the built-in `==` for integers, enumerations and
    pointers and `true` for any other type. The value postconditions say nothing for other element types. That guard
    is vlibcpp's choice, not yet confirmed by the owner (`std::equality_comparable` would state them for more types,
    but falsely for a floating-point NaN, and through a user's `==`).
  - Quantifiers are `cerastes_forall(f, args...)` over pure function templates in `vstd::detail`. The lambda form
    (`cerastes::forall`) needs a body that is one `return`, and fails in free function templates when it calls a pure
    function. `cerastes verify` does not accept a template as `f` yet; that is open, with templates themselves.
  - The trailing arguments of a quantifier are lvalues (members, parameters, locals, `cerastes_old(elems_)`): an rvalue
    (`this`, `&x`, a bare template argument `N`) is rejected, so `N` is a template argument of the pure function.
  - `forall` stands only where cerastes's annotations page allows it (a conjunct, after `||`, an arm of `?:`), not
    inside `==` or under `!`, even though the front end accepts more. With no `exists`, `==` and `<=>` state one
    direction only.
  - A contract names only members declared before it: data members come first in a class. A comparison category
    result is compared with `std::strong_ordering::equal`, not `0` (the literal is rejected).
  - Found while writing `<vlibcpp/type_traits.hpp>`: `ensures` cannot name the result of a constructor, a destructor
    or a conversion function. It also cannot name the result of a function whose return type is deduced or trailing.
    A `CERASTES_PURE` function is never evaluated at compile time by the front end, so a trait is never implemented
    through one.

## Documentation

- The organization's convention (cerastes decision 0004): every repository serves its docs at
  `https://cerastes.dev/<repo>/doc/` from its own GitHub Pages site. `doc/vlibcpp-playbook.yml`'s `site.url` is
  `https://cerastes.dev/vlibcpp/doc`, and `docs.yml` stages the site in `doc/`, with a redirect and `404.html` at the
  root. Pages must be enabled on the repository with "GitHub Actions" as the source.
- The UI is cerastes's (see `doc/ui/README.md`), so the docs look like cerastes's. When cerastes changes its bundle or
  its supplemental files, copy them here.
- Write `pass:[C++]` in prose (also `pass:[C++20]`, `pass:[libc++]`). A bare `++` pair in a paragraph is a passthrough
  that swallows text without a warning.
- Pages describe only what exists. Code shown on a page is included from `example/` with `include::example$...[]`, so
  it is built and run.
- Every page has a `:description:` line under its title (after `:idprefix:`): the summary search engines show, one or
  two sentences under about 155 characters. Write the language name as `{cpp}` there, since an attribute value does
  not process `pass:[...]`. A page whose title says little on its own may set `:page-head-title:`, which replaces the
  `<title>` (otherwise the page's title followed by the playbook's `site.title`); the overview does. As in cerastes
  (`../cerastes/doc/modules/ROOT/pages/dev/documentation.adoc`, "A new page, in order").

## Git

- Commit to local `main` without asking, at the end of a session and after each change the owner asks for. Never
  push; the owner pushes (owner, 2026-12-06, as in vlibc, vlibm and cerastes).
- Never add a `Co-Authored-By: Claude` trailer, or any other Claude attribution, to a commit.
