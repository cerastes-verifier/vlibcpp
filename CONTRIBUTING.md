# Contributing to vlibcpp

## We are welcoming contributions

- Bug fixes and test cases for them
- New components (with tests, documentation, and their cerastes contracts)
- Documentation and examples

## Getting set up

Clone cerastes next to vlibcpp: vlibcpp's headers include `<cerastes.h>` from `../cerastes/include`.

```bash
git clone https://github.com/cerastes-verifier/cerastes
git clone https://github.com/<you>/vlibcpp
cd vlibcpp
git remote add upstream https://github.com/cerastes-verifier/vlibcpp
```

To use a `<cerastes.h>` elsewhere, set `VLIBCPP_CERASTES_INCLUDE_DIR` (an environment variable for
`scripts/check.sh`, a cache variable for CMake).

## Building and testing

- All tests with both compilers: `scripts/check.sh` (builds in `build/gcc` and `build/clang`)
- One compiler: `scripts/check.sh gcc` or `scripts/check.sh clang`
- Under AddressSanitizer and UBSan: `scripts/check.sh gcc-asan clang-asan`; every configuration: `scripts/check.sh all`
- Single test, after a first `check.sh`: `ctest --test-dir build/gcc -R array.at_throws`
- Each test runs once per C++ standard (C++20, C++23 and C++26), as `<suite>.<test>.cxx<std>`

Tests use [GoogleTest](https://github.com/google/googletest): a `TEST` in `test/test_<component>.cpp`, with the checks
of `test/check.hpp`. Benchmarks use [Google Benchmark](https://github.com/google/benchmark):
`bench/<component>_bench.cpp`, built by `scripts/check.sh gcc-bench clang-bench`. CMake uses an installed copy of each
if it links with the build's compiler and standard library, and otherwise downloads a pinned release.

The compilers are fixed per platform in `scripts/check.sh`: `g++-16` and `clang++-21` with libc++ on Linux, Homebrew's
`g++-16` and the Command Line Tools' `clang++` on macOS.

## Building the documentation

`doc/build_antora.sh` builds the site into `build/doc` (Node.js and npm required; CI uses the major version in
`doc/.node-version`). It fails on any Antora warning.

## Pull request process

- Fork, branch from `main`, PR back to `main`
- One logical change per PR; rebase before requesting review
- Tests required for new features and bug fixes
- **Open (non-draft) PRs are assumed ready for review.** Use GitHub's Draft state while iterating, then mark the PR as *Ready for review* when you want maintainers to look at it.
- Squash on merge by default

## Merge criteria

Before a PR is merged, all of the following must hold:

1. CI is green on the full matrix.
2. New behavior has tests.
3. Bug fixes have a regression test.
4. Documentation under [doc/](doc/) is updated if the public API changed.
5. No new compiler warnings on the supported toolchains.
6. The PR is rebased on current `main` with a clean commit history.
7. The principal maintainer has approved.

## Reporting bugs

1. Search [existing issues](https://github.com/cerastes-verifier/vlibcpp/issues) first
2. Note compiler, version, OS, and the vlibcpp and cerastes commits
3. A minimal reproducer
4. Expected Output versus Actual Output is explained.

## Security

See [SECURITY.md](SECURITY.md).

## License

By contributing, you agree your contribution is licensed as vlibcpp is: under the Boost Software License 1.0 ([LICENSE-BSL](LICENSE-BSL)) or the Apache License v2.0 with LLVM Exceptions ([LICENSE-APACHE](LICENSE-APACHE)), at the recipient's option (`BSL-1.0 OR Apache-2.0 WITH LLVM-exception`).
