# Bitwise extensions to the C++ Standard Library

> "If we wanted, we could smash them to bits."
>
> — Councillor Hamann, *The Matrix Reloaded* (2003)

[![Project Status: Active](https://www.repostatus.org/badges/latest/active.svg)](https://www.repostatus.org/#active)
[![License](https://img.shields.io/badge/license-Boost-blue.svg)](https://opensource.org/licenses/BSL-1.0)
[![Language](https://img.shields.io/badge/language-C++-blue.svg)](https://isocpp.org/)
[![Standard](https://img.shields.io/badge/c%2B%2B-23-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B#Standardization)
[![OpenSSF Scorecard](https://api.scorecard.dev/projects/github.com/rhalbersma/xstd-bits/badge)](https://scorecard.dev/viewer/?uri=github.com/rhalbersma/xstd-bits)

xstd-bits is a header-only C++ library for bit twiddling, suited to both a sequence of bools and an ordered set of
integers. It takes over the roles of the well-established `std::bitset`, `std::vector<bool>` and
`boost::dynamic_bitset`, split along the lines of the standard containers each of them resembles:
`std::array<bool, N>`, `std::inplace_vector<bool, N>`, `std::vector<bool>`, `std::valarray<bool>` and
`std::set<std::size_t>`. By leveraging C++23 techniques and idioms, xstd-bits answers those containers' interfaces line
for line, while its algorithms work a whole block at a time: code that reads like the standard library runs a word at a
time, as hand-written flag words do. xstd-bits is easy to extend with your own key and block types, can view bits
stored anywhere, and interoperates out of the box with the standard library's ranges and hashing, Boost.Hash2,
Boost.ContainerHash and `boost::dynamic_bitset`.

## Headers

xstd-bits is twelve containers: three readings of a block of bits over four storages, and three views of bits that
something else owns. The reading picks the vocabulary, the storage whether size and capacity are static or dynamic:

| the width is…                   | set                  | sequence                                       | valarray                  |
| :------------------------------ | :------------------- | :--------------------------------------------- | :------------------------ |
| fixed at compile time           | `bit_fixed_set<N>`   | `bit_array<N>`                                 | `bit_fixed_valarray<N>`   |
| at most `N`, never more         | `bit_inplace_set<N>` | `bit_inplace_vector<N>`                        | `bit_inplace_valarray<N>` |
| known only at run time          | `bit_set`            | `bit_vector`                                   | `bit_valarray`            |
| whatever bits someone else owns | `bit_set_view`       | `bit_span`, and `bit_subspan` for a part of it | `bit_span` over one       |

The fourth storage, Boost's `small_vector`, inline up to a capacity and on the heap past it, is under `ext/`.

The headers come at three levels:

- `<xstd/bits.hpp>` includes the whole library, the Boost extensions aside, and the inplace column only where the standard library has `std::inplace_vector`.
- An umbrella per standard header the library has counterparts for, named after it with a `bit_` prefix and
  sectioned by that header's synopsis: `<xstd/bits/bit_vector.hpp>` for `<vector>`, `<xstd/bits/bit_algorithm.hpp>`
  for `<algorithm>`, and so on. `<xstd/bits/bit.hpp>` extends `<bit>` itself, as xstd-ints' does.
- Beneath each umbrella, in the folder of its name, a header per entity or per family of tightly related entities,
  such as the three quantifiers or the four set operations.

The Boost extensions sit apart, under `<xstd/bits/ext/>`. The umbrellas are:

<div class="headers" markdown>

| Header | Description |
| :----- | :---------- |
| `<xstd/bits/bit_array.hpp>` | `bit_array`, the sequence of `bool` at a fixed width, with `to_bit_array`, and the tuple interface; `std::hash` is opt-in, in `<xstd/bits/bit_array/hash.hpp>`. |
| `<xstd/bits/bit_inplace_vector.hpp>` | `bit_inplace_vector`, the sequence of `bool` within an inline capacity, with erasure; `std::hash` is opt-in, in `<xstd/bits/bit_inplace_vector/hash.hpp>`. |
| `<xstd/bits/bit_vector.hpp>` | `bit_vector`, the sequence of `bool` on the heap, with erasure; `std::hash` is opt-in, in `<xstd/bits/bit_vector/hash.hpp>`. |
| `<xstd/bits/bit_set.hpp>` | The ordered sets of keys at a fixed width, within an inline capacity and on the heap, the set view, the key mappings, the enum and flag sets, and erasure; `std::hash` is opt-in, in `<xstd/bits/bit_set/hash.hpp>`. |
| `<xstd/bits/bit_valarray.hpp>` | The valarrays of `bool` on the heap, at a fixed width and within an inline capacity, with their slices and helper arrays. |
| `<xstd/bits/bit_span.hpp>` | `bit_span` and `bit_subspan`, the sequence reading of bits another object holds, whole or from any bit offset. |
| `<xstd/bits/bit_algorithm.hpp>` | The `std::ranges` algorithms over bits, a block at a time, and the tests of whether two sets intersect or are disjoint. |
| `<xstd/bits/bit_iterator.hpp>` | `bit_advance`, `bit_distance`, `bit_next` and `bit_prev`, an offset step on a sequence and select and rank on a set. |
| `<xstd/bits/bit_concepts.hpp>` | What holds bits and what an owner takes as its storage, what a set asks of its key mapping, and what an owner takes as blocks or converts. |
| `<xstd/bits/bit_type_traits.hpp>` | How a storage rebinds, the transformations that give an owner another block or width, and the blocks they choose. |
| `<xstd/bits/bit_functional.hpp>` | The comparisons across block types and storages. The hash and digest of the bits, `bit_hash` and `bit_digest`, are opt-in, in their own headers. |
| `<xstd/bits/bit_ranges.hpp>` | `from_blocks`, the tag that reads an argument's blocks as bits. |
| `<xstd/bits/bit_utility.hpp>` | `indeterminate`, the tag that leaves a fixed-width owner's blocks unwritten for a later assignment. |
| `<xstd/bits/bit.hpp>` | `bit_convert`, the positions of any bit storage into any other, at any two widths, and `bit_compress` and `bit_expand`, PEXT and PDEP over owners of any width. |
| `<xstd/bits/ext/boost.hpp>` | The three readings in Boost.Container's `small_vector`, inline up to a capacity and on the heap past it. |
| `<xstd/bits/ext/boost/dynamic_bitset.hpp>` | `bit_convert` to and from `boost::dynamic_bitset`. |

</div>

[The reference](doc/reference/index.md) lists each group's headers and specifies each entity,
[the guide](doc/guide.md) tells how to choose among them and what each promises against its standard counterpart,
[the design notes](doc/design.md) give the rationale, and [the migration guide](doc/migration.md) the before and after
for `std::bitset`, `boost::dynamic_bitset`, flag words and enumeration flags.

## Usage

```cpp
#include <xstd/bits/bit_algorithm.hpp> // bit_count, bit_rotate
#include <xstd/bits/bit_set.hpp>       // bit_fixed_set
#include <xstd/bits/bit_vector.hpp>    // bit_vector
#include <algorithm>                   // equal
#include <cassert>                     // assert
#include <cstddef>                     // size_t
#include <format>                      // format
#include <set>                         // set

auto main() -> int
{
        auto s = xstd::bit_fixed_set<64>{2, 3, 5, 7};
        s.insert(11);
        assert(s.contains(5) and not s.contains(4));
        assert(std::format("{}", s) == "{2, 3, 5, 7, 11}");
        assert(std::ranges::equal(s, std::set<std::size_t>{2, 3, 5, 7, 11}));

        auto v = xstd::bit_vector{true, false, true};
        v.push_back(true);
        assert(std::format("{}", v) == "[true, false, true, true]");
        assert(xstd::ranges::bit_count(v, true) == 3);
        xstd::ranges::bit_rotate(v, v.begin() + 1);
        assert(std::format("{}", v) == "[false, true, true, true]");
}
```

A set formats in braces, as `std::set` does, and a sequence in brackets, as `std::vector<bool>` does.
`xstd::ranges::bit_count` and `bit_rotate` are `std::ranges::count` and `std::ranges::rotate` done a block at a time.
[The guide](doc/guide.md#examples) has more: a prime sieve over any set, and hashing with a chosen algorithm.

## Requirements

- A conforming [C++23](https://wg21.link/N4950) compiler
- CMake 3.30 or later when using the supplied CMake project
- [xstd-ints](https://github.com/rhalbersma/xstd-ints) and [xstd-misc](https://github.com/rhalbersma/xstd-misc), fetched automatically via CMake `FetchContent` when not already installed
- [Boost.Hash2](https://github.com/boostorg/hash2), only where a hash header is included: each family's `hash.hpp`, `bit_hash` or `bit_digest`, the `hash2` feature in `vcpkg.json`, and a `Boost::hash2` the consumer links itself
- [Boost.Container](https://github.com/boostorg/container), only where an inplace header is included on a standard library without `std::inplace_vector`, or an `ext/` column header: the `container` feature in `vcpkg.json`, and a `Boost::container` the consumer links itself
- [Boost.DynamicBitset](https://github.com/boostorg/dynamic_bitset), only where `<xstd/bits/ext/boost/dynamic_bitset.hpp>` is included: the `dynamic-bitset` feature in `vcpkg.json`, and a `Boost::dynamic_bitset` the consumer links itself

The library compiles as C++23 and measures its interfaces against the current
[working draft](https://eel.is/c++draft/); [the guide](doc/guide.md#two-standards) says what follows from that.

CI covers the toolchains in the table below, and no older ones. The test suite and the benchmarks have dependencies of
their own, [Boost](https://www.boost.io/), [Google Benchmark](https://github.com/google/benchmark) and
[range-v3](https://github.com/ericniebler/range-v3) among them, which [CONTRIBUTING.md](CONTRIBUTING.md#test-suite-requirements)
lists; none of them is needed to use the library.

## Installation

The library is header-only and its CMake target carries everything a consumer needs: the include directories, the `xstd-ints` and `xstd-misc` dependencies, and `cxx_std_23`. Link `xstd::bits` and you are done — there is no `target_include_directories` or `CMAKE_CXX_STANDARD` to set on your side.

All three methods below are built by the [Consumption workflow](.github/workflows/consumption.yml), on every pull request, so what is written here is what is tested.

### `find_package`, against an installed copy

```cmake
find_package(xstd-bits 0.1.0 CONFIG REQUIRED)
target_link_libraries(my_target PRIVATE xstd::bits)
```

Installing needs no test dependencies:

```sh
cmake --preset no-tests-vcpkg          # or --preset no-tests, which installs nothing through vcpkg
cmake --build --preset no-tests-vcpkg
cmake --install build/no-tests-vcpkg --prefix /where/you/want/it
```

The installed package config calls `find_dependency` for `xstd-ints` and `xstd-misc`, so those two have to be findable from the consuming project too. The version file is written `SameMinorVersion`, so `find_package(xstd-bits 0.1.0)` accepts 0.1.x and rejects 0.2.0.

### `add_subdirectory`, against a vendored copy

```cmake
add_subdirectory(external/xstd-bits)
target_link_libraries(my_target PRIVATE xstd::bits)
```

`xstd::bits` is an alias of the real target, so it spells the same thing here as under `find_package`. The tests and benchmarks are guarded by `PROJECT_IS_TOP_LEVEL` and do not configure when the library is a subdirectory, whatever your `BUILD_TESTING` is set to.

### `FetchContent`, against the repository

```cmake
include(FetchContent)
FetchContent_Declare(
    xstd-bits
    GIT_REPOSITORY https://github.com/rhalbersma/xstd-bits.git
    GIT_TAG        v0.2.0        # the newest release; main carries what has merged since
)
FetchContent_MakeAvailable(xstd-bits)
target_link_libraries(my_target PRIVATE xstd::bits)
```

`xstd-ints` and `xstd-misc` are fetched in turn if they are not already installed, at the commits `CMakeLists.txt` pins. Boost is not fetched: where an opt-in header needs Boost.Container or Boost.Hash2, it has to be installed, whether through vcpkg, your distribution, or a Boost tree you already have, and linked by your target.

### The vcpkg manifest

[`vcpkg.json`](vcpkg.json) is this repository's own manifest, not a published port: it is what `VCPKG_ROOT`-based presets install from when you build **this** library. Its `test` feature — Boost.Test, Boost.Dynamic Bitset, Boost.Unordered, Google Benchmark and range-v3 — is a default feature because building the repository normally means building its tests. The `no-tests-vcpkg` preset turns that off with `VCPKG_MANIFEST_NO_DEFAULT_FEATURES`, so a packaging or install build pays for nothing it does not ask for. Consuming the library by any of the three methods above does not read this manifest at all.

## Continuous Integration

We continuously test the stable, qualification, and development branches of the
major [C++23](https://wg21.link/N4950) toolchains (compilers and standard
libraries) in both Debug and Release mode:

<!-- cpp-ci: begin of what renders from .github/cpp-ci.toml -->

| Platform | Compiler | Standard Library | Stable | Qualification | Development | Status |
| :------- | :------- | :--------------- | :----- | :------------ | :---------- | :----- |
| Linux | GCC | libstdc++ | 15 | 16 | 17-SVN | [![GCC](https://github.com/rhalbersma/xstd-bits/actions/workflows/gcc.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/gcc.yml) |
| Windows | MinGW | libstdc++ | 15 | 16 | — | [![MinGW](https://github.com/rhalbersma/xstd-bits/actions/workflows/mingw.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/mingw.yml) |
| s390x | GCC | libstdc++ | 15 | — | — | [![s390x](https://github.com/rhalbersma/xstd-bits/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/s390x.yml) |
| Linux | Clang | libstdc++ | 22 (libstdc++ 15) | 23 (libstdc++ 16) | 24-SVN (libstdc++ 17-SVN) | [![Clang](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang.yml) |
| Linux | Clang | libc++ | 22 | 23 | 24-SVN | [![Clang libc++](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang-libc%2B%2B.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang-libc%2B%2B.yml) |
| macOS | Apple Clang | libc++ | 17.0.0 (Xcode 16.4) | 21.0.0 (Xcode 26.6) | — | [![Apple Clang](https://github.com/rhalbersma/xstd-bits/actions/workflows/apple-clang.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/apple-clang.yml) |
| iOS | Apple Clang | libc++ | Xcode 26.3, 26.6, 27: iOS 18, 26, 27 | — | — | [![iOS](https://github.com/rhalbersma/xstd-bits/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/ios.yml) |
| Windows | Clang-CL | MSVC | 19.1.5 (VS 2022) | 20.1.8 (VS 2026) | 20.1.8 (VS 2026-Preview) | [![Clang-CL](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang-cl.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang-cl.yml) |
| Windows | MSVC | MSVC | 2022 | 2026 | 2026-Preview | [![MSVC](https://github.com/rhalbersma/xstd-bits/actions/workflows/msvc.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/msvc.yml) |

Beyond the three rungs, each of these targets builds with one toolchain release and runs the tests where the target runs:

| Target | Compiler | Standard Library | Release | Tests run under | Status |
| :----- | :------- | :--------------- | :------ | :-------------- | :----- |
| s390x | GCC | libstdc++ | 15 | `qemu-s390x` | [![s390x](https://github.com/rhalbersma/xstd-bits/actions/workflows/s390x.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/s390x.yml) |
| WebAssembly | Emscripten | libc++ | 6.0.12 | node | [![Emscripten](https://github.com/rhalbersma/xstd-bits/actions/workflows/emscripten.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/emscripten.yml) |
| Android | Clang | libc++ | NDK r30 | API 35, 36, 37, under `qemu-aarch64` | [![Android](https://github.com/rhalbersma/xstd-bits/actions/workflows/android.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/android.yml) |
| iOS | Apple Clang | libc++ | Xcode 26.3, 26.6, 27 | iOS 18, 26, 27, in the Simulator | [![iOS](https://github.com/rhalbersma/xstd-bits/actions/workflows/ios.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/ios.yml) |

<!-- cpp-ci: end of what renders from .github/cpp-ci.toml -->

[CONTRIBUTING.md](CONTRIBUTING.md#the-ci-matrix) says what each channel is, and which legs run beyond the table.

Beyond the compilers, CI holds coverage at 100%, tests the tests by mutation, consumes the library through
`find_package`, `add_subdirectory` and `FetchContent`, runs the sanitizers, analyzes the code with Clang-Tidy, MSVC's `/analyze` and CodeQL, and builds the
documentation site:

[![Coverage](https://codecov.io/gh/rhalbersma/xstd-bits/branch/main/graph/badge.svg)](https://codecov.io/gh/rhalbersma/xstd-bits)
[![Mutation](https://github.com/rhalbersma/xstd-bits/actions/workflows/mutation.yml/badge.svg)](doc/mutation.md)
[![Consumption](https://github.com/rhalbersma/xstd-bits/actions/workflows/consumption.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/consumption.yml)
[![Sanitizers](https://github.com/rhalbersma/xstd-bits/actions/workflows/sanitizers.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/sanitizers.yml)
[![Clang-Tidy](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang-tidy.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/clang-tidy.yml)
[![MSVC-Analyze](https://github.com/rhalbersma/xstd-bits/actions/workflows/msvc-analyze.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/msvc-analyze.yml)
[![CodeQL](https://github.com/rhalbersma/xstd-bits/actions/workflows/codeql.yml/badge.svg)](https://github.com/rhalbersma/xstd-bits/actions/workflows/codeql.yml)
[![Documentation](https://github.com/rhalbersma/xstd-bits/actions/workflows/pages.yml/badge.svg)](https://rhalbersma.github.io/xstd-bits/)

## License

<pre>
         Copyright Rein Halbersma 2014-2026.
Distributed under the <a href="http://www.boost.org/users/license.html">Boost Software License, Version 1.0</a>.
   (See accompanying file LICENSE_1_0.txt or copy at
         <a href="http://www.boost.org/LICENSE_1_0.txt">http://www.boost.org/LICENSE_1_0.txt</a>)
</pre>
