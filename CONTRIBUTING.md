# Contributing to xstd-bits

## Workflow

When adding or changing a public utility:

1. Add or update the relevant header under `include/xstd/`.
2. Add or update matching tests under `test/src/bits/`, at the header's path, and the Standard clauses it answers under
   `test/src/spec/`; CMake creates one test executable per `.cpp` file under `test/src/`.
   [Test suite requirements](#test-suite-requirements) has the layout.
3. Build and test locally (see below).
4. Update the header table and examples in [README.md](README.md) when the public API changes.
5. Give a new public entity its row in the relation table of [`doc/reference/index.md`](doc/reference/index.md), in the
   working draft's order, and a new header its reference page under `doc/reference/`, listed in `mkdocs.yml`'s `nav`.

## What a PR must satisfy before it can merge

This repository enforces its quality bar through CI rather than through review discretion. A PR is mergeable once every required check below is green; none of these are aspirational:

- **Every compiler/platform leg passes.** See the table in [README.md](README.md) for the current matrix (GCC, MinGW, s390x, Clang, Clang libc++, Android, Emscripten, Apple Clang, iOS, Clang-CL, MSVC). Every leg a pull request runs is required, including every `Development` leg (`17-SVN`, `24-SVN`, `2026-Preview`), the `libc++` legs and the `Clang-CL` VS 2022 legs: xstd tracks the development channel deliberately and none of these are advisory. On a pull request each ladder builds only its floor and ceiling rungs, in Debug, while the single-purpose legs beside it run as they are; the weekly canary builds every rung and build type on `main`. [The CI matrix](#the-ci-matrix) says which legs run beyond the table, and which a pull request does not run.
- **`clang-tidy` is clean.** The [Clang-Tidy workflow](.github/workflows/clang-tidy.yml) runs the checks in [`.clang-tidy`](.clang-tidy) with `WarningsAsErrors: '*'` over the public headers, so any finding fails the job outright - there is no "advisory, fix later" mode. The Standard clauses under `test/src/spec/` run without the static analyzer, whose cost grows with every declaration a clause checks over every type; the library stays under it through `test/src/bits/`.
- **MSVC's `/analyze` is clean.** The [MSVC-Analyze workflow](.github/workflows/msvc-analyze.yml) fills the same role on the MSVC side, on the three rungs the `msvc` ladder covers.
- **Line and branch coverage stay at 100%, project-wide and for the PR's own diff.** [`codecov.yml`](.github/codecov.yml) sets both the `project` and `patch` Codecov status checks to a 100% target with zero tolerance, backed by the [Coverage workflow](.github/workflows/coverage.yml)'s own `gcovr --fail-under-line 100 --fail-under-branch 100` gate. New code needs a test that exercises every line and branch it adds; existing coverage may not regress.

  Excluded from that bar, by the shared workflow: `assert(...)` contract checks, whose failure path is undefined behavior by design; compiler-synthesized `= default;` members, to which gcov cannot attribute a hit counter however often they run; the exception-unwinding branches gcov attaches to any call that could throw; and a line holding nothing but a closing brace, which carries no code of yours, only the unwind resume for a function with a local to destroy.

  **Code that cannot be tested does not get an exemption; it gets commented out.** If you cannot reach a line from a test, comment it out and say why, so that whoever uncomments it has to write the test. One arm in the library is unreachable rather than untested: `bit_array<0>::is_valid`'s empty case, only ever called from an `assert` that a zero-size array has no member to reach, and not removable because MSVC's `/W4` rejects a bare `n < N` as always false when `N` is zero. It carries a trailing `// GCOVR_EXCL_LINE`, which drops that one line from the denominator rather than counting it as reached. A `GCOVR_EXCL_LINE` marker has to sit on the line it excludes, above or below it does nothing, and `grep -rn GCOVR_EXCL include/` is the whole list of such concessions. Keep it short.

  Keep an `assert` on a line of its own, as the library does. The workflow drops assert branches by matching the start of a line, so an assert sharing a line with real code keeps a branch no test can take.

  Write a conditional across lines rather than packing it onto one. gcov counts per line, so a single-line `if`/`else` can only read as wholly covered or wholly uncovered, and a half-tested one reads as covered.
- **No sanitizer failures.** The [Sanitizers workflow](.github/workflows/sanitizers.yml) runs ASan+LSan, UBSan and the implicit-conversion sanitizer, against both libstdc++ and libc++. Leak detection is on.
- **The block kernels compile to the instructions they exist for.** The [Codegen workflow](.github/workflows/codegen.yml) compiles [`test/codegen/`](test/codegen) to assembly with the stable rung's GCC and Clang and reads it with FileCheck - see [Codegen tests](#codegen-tests) below.
- **The standard libraries' own tests pass.** The `std_test_suites` legs of the [GCC](.github/workflows/gcc.yml), [Clang libc++](.github/workflows/clang-libc++.yml) and [MSVC](.github/workflows/msvc.yml) workflows run libstdc++'s, libc++'s and the MSVC STL's own tests of `vector<bool>`, `set` and the algorithms against the containers that generalize them - see [Standard library test suites](#standard-library-test-suites) below.
- **The public headers stay self-sufficient.** Each header is compiled as its own translation unit (see `test/CMakeLists.txt`); don't rely on include order from another header.
- **A public header's compile cost does not grow unremarked.** The [Compile budget workflow](.github/workflows/compile-budget.yml) compiles each public header on its own under Clang, on a pull request that changes `include/`, and compares it with the base: it fails when a header's preprocessed lines, class template instantiations or function template instantiations grow by more than 5%, and reports the frontend's time beside them without gating on it. It is not a required check: growth the change earns is said so in the pull request, and the table in the job's summary shows which header grew and by how much.
- **The documentation site builds.** The [Pages workflow](.github/workflows/pages.yml) runs `mkdocs build --strict` over the README and `doc/`, which fails on a link to a page or an anchor that does not exist, and deploys the site from `main`.
- **Every cited paragraph is inventoried, and every inventoried one is accounted for.** The [Audit workflow](.github/workflows/audit.yml) runs `python3 tools/audit.py`, which checks the paragraph inventories under [`doc/audit/`](doc/audit) against the citations under `test/`: an answered row needs a citation, a cited paragraph needs a row, and a paragraph not answered needs a note saying why.
- **Every name an include's comment lists is used.** The same job runs `python3 tools/include_comments.py`, which fails on a name in an include's trailing comment that the file's code does not use, over `include/`, `test/`, `benchmark/` and `examples/`. `misc-include-cleaner` checks the include itself, and only over the public headers. An `IWYU pragma: export` or `IWYU pragma: keep` line lists what the include provides rather than what the file spells, and is exempt.
- **Every `ranges::` says whose ranges it means.** The same job runs `python3 tools/qualified_ranges.py`, which fails on a `ranges::` in the code of those trees that is not written `std::ranges::`, `xstd::ranges::` or `::ranges::` (range-v3). Inside `namespace xstd`, an unqualified `ranges::` finds this library's `xstd::ranges` before either of the others.
- **The headers are layered.** The same job runs [rhalbersma/cpp-ci](https://github.com/rhalbersma/cpp-ci)'s layering action over [`tools/layering.toml`](tools/layering.toml), which names each folder's kind. It fails if the shared `include/xstd/bits/detail/` includes a public xstd-bits header, if two folders under `include/xstd/bits/` include each other's headers, directly or through others, or if one container family includes another, if any header but an umbrella or one under `ext/` includes a public header, or if a folder's own `detail/` header is included from another folder, and on a folder the configuration does not classify.
- **`clang-format` is clean.** The [Clang-Format workflow](.github/workflows/clang-format.yml) runs `clang-format --dry-run --Werror` over every header, test and benchmark source against [`.clang-format`](.clang-format), so any diff fails the job. Run `clang-format -i` on changed files before pushing, with **version 22 or newer**: before 22, clang-format reads `{ a * b }` in a requires-expression as a pointer declaration. The style file is the one xstd-ints, xstd-misc and xstd-bits share, byte for byte. The repository-wide reformats are listed in [`.git-blame-ignore-revs`](.git-blame-ignore-revs); `git config blame.ignoreRevsFile .git-blame-ignore-revs` makes a local `git blame` skip them, which GitHub's blame view does unasked.
- **Workflow files pass `actionlint`.** The [Actionlint workflow](.github/workflows/actionlint.yml) validates GitHub Actions syntax and expressions.
- **The documented consumption methods work.** The [Consumption workflow](.github/workflows/consumption.yml) builds a consumer using `find_package`, `add_subdirectory`, and `FetchContent`.
- **CodeQL analysis is clean.** The [CodeQL workflow](.github/workflows/codeql.yml) runs the C/C++ `security-extended` query suite.

Match the surrounding code's style by eye where `.clang-format` doesn't have an opinion, including the Boost Software License header comment at the top of every source and workflow file.

## The CI matrix

The matrix follows the channel model used by [apt.llvm.org](https://apt.llvm.org/): **stable** is the established
release, **qualification** the newest release still being qualified, and **development** the current development
branch. These are tested across the three main compiler families, the three main standard libraries and the three
main desktop platforms, with MinGW, Apple Clang and Clang-CL filling out the remaining combinations. The
[README](README.md#continuous-integration) records the versions assigned to each channel.

`Apple Clang` has no `Development` entry because Apple doesn't publish Apple Clang dev snapshots the way LLVM does; that row tests the latest stable Xcode release from each of the two supported series. `MinGW` has none either: WinLibs publishes no GCC trunk build between stable branches, and the shared workflow drops that rung with a notice rather than failing, so the row names the two that actually run.

The `s390x` row is the one big-endian leg: GCC 15's s390x cross compiler, in Debug, with the
tests run under QEMU's user-mode emulator. Emulation is several times slower than native, so
it is the slowest leg a pull request runs, and the weekly canary dispatches it on `main`.

The `Android` row builds with NDK r30 for arm64-v8a at API 35, 36 and 37, Android 15, 16 and 17, in Debug at
`-O1`: each level's bionic declarations and the NDK's libc++, with the tests statically linked and run under QEMU's
user-mode emulator rather than on a device. The `iOS` row builds for the iOS Simulator at the deployment targets of
iOS 18, 26 and 27, which turn libc++'s availability markup on, each with the newest Xcode on the macOS image that
carries that release's simulator, and runs the tests on that release's own runtime. Both run on every pull request,
and the weekly canary dispatches them on `main`.

The `Web` row runs one Emscripten release on the stable rung, in Debug: wasm32 under node,
where `size_t` is 32 bits but 64-bit integers keep their 8-byte alignment. The GCC workflow
adds a second 32-bit leg, i686 with GCC `-m32`, where `size_t` is 32 bits and there is no
`__int128`. The MSVC workflow adds a third, x86 with VS 2026 in Debug and Release, where `size_t` is
32 bits, 64-bit members keep their 8-byte alignment, and the MSVC STL's 128-bit integer is its portable class.

Three kinds of leg run beside the ladders' rungs. The C++26 legs, GCC 16 and 17-SVN in the GCC workflow and MinGW 16
in the MinGW one, build the tests at `-DXSTD_BITS_CXX_STANDARD=26`, the one standard at which libstdc++ carries
`<inplace_vector>`, so the inplace column stands on `std::inplace_vector` rather than on
`boost::container::static_vector`. The hardened legs build a release against libstdc++'s `_GLIBCXX_ASSERTIONS` and
libc++'s fast hardening mode, under which `XSTD_BITS_ASSERT` stays on. The BMI2 legs, GCC 15 and clang 22 at
`-march=x86-64-v3`, run the kernels through `PEXT` and `PDEP`, for which the portable kernels stand in everywhere
else.

`MSVC` has its `Stable` entry back, and what it cost is worth recording. Two things stood between MSVC 17 (VS 2022) and this library. The first was alias-template deduction: `bit_set_view`, `bit_span` and `bit_subspan` were aliases, and `error C2976: 'xstd::bit_set_view': too few template arguments` is what MSVC 17 made of that. Making the views class templates with their own deduction guides settled it, for reasons of its own. The second was a ledger the rung's absence had opened: with no MSVC 17 leg to answer to, `decay_copy` became `auto(x)` ([P0849R8](https://wg21.link/P0849R8), which MSVC 17 does not implement) and a `typename` came off a constrained type-parameter's default argument. Both are back — a three-line helper in each of two adaptors, and one keyword under a `NOLINT` — which is the whole price of the rung. [design.md#the-views-are-the-adaptors](doc/design.md#the-views-are-the-adaptors) records the trade.

Every leg above passes. The library no longer uses the C++23 range adaptors libc++ has not implemented (`views::cartesian_product`, `views::adjacent`, `views::pairwise_transform`, `views::stride`), and the tests probe for `<flat_set>` rather than assuming it, so the `Clang | libc++` and `Apple Clang` rows and the `Clang-CL` VS 2022 legs build and run like the rest.

## Test suite requirements

Keep a focused test source for each public header, mirroring its header path under `test/src/bits/`, and a source for
each Standard clause a type claims to meet under `test/src/spec/`. A source matching an umbrella header, such as
`test/src/bits/bit_ranges.cpp`, tests only identities that span several focused facilities.

The library itself needs only xstd-ints and xstd-misc, and its opt-in headers Boost.Hash2, Boost.Container and
Boost.DynamicBitset - see [README.md](README.md#requirements). Its test suite has more, and none of those are needed
to *use* xstd-bits:

| Tool | Needed for | Notes |
| :--- | :--------- | :---- |
| A conforming C++23 compiler | everything | Same requirement as the library; see the table in [README.md](README.md) for the versions under CI |
| [CMake](https://cmake.org/) 3.30+ | configuring and building | `cmake_minimum_required` in [`CMakeLists.txt`](CMakeLists.txt); CTest ships with it. Noble's is 3.28; `setup-toolchain.sh` installs the version the workflows pin, from [`tools/cmake-requirements.txt`](tools/cmake-requirements.txt) |
| [Boost.Test](https://www.boost.org/doc/libs/latest/libs/test/) | the unit tests under `test/src/` | Declared under the `test` feature of the checked-in [`vcpkg.json`](vcpkg.json) manifest, a default feature, which the `*-vcpkg` presets resolve from a `VCPKG_ROOT`-configured vcpkg, or install it with your system package manager |
| Boost.Container, Boost.DynamicBitset, Boost.Hash2, Boost.Iterator and Boost.Unordered | the tests of the opt-in headers and the columns they compare against | Under the same `test` feature; `test/CMakeLists.txt` requires Boost.Hash2 and Boost.Container, which the tests link as a consumer of those headers would |
| [range-v3](https://github.com/ericniebler/range-v3) | the unit tests | Required by `test/CMakeLists.txt`, and under the same `test` feature |
| [Google Benchmark](https://github.com/google/benchmark) | the benchmarks under `benchmark/` | Only with `XSTD_BITS_BUILD_BENCHMARKS`, which the GCC ladder turns on; under the same `test` feature |
| [Boost.Int128](https://github.com/cppalliance/int128) and [Abseil](https://github.com/abseil/abseil-cpp) | the 128-bit block types | Optional: an installed copy where `find_package` finds one, and otherwise a pinned commit or release tag fetched from GitHub; `-DXSTD_BITS_TEST_FETCH_BOOST_INT128=OFF` and `-DXSTD_BITS_TEST_FETCH_ABSL_INT128=OFF` build offline without them |
| [gcovr](https://gcovr.com/) | reproducing the coverage gate | Hash-pinned in [`tools/gcovr-requirements.txt`](tools/gcovr-requirements.txt), a copy of the one the coverage job installs; `setup-toolchain.sh` installs it |
| `clang-tidy` | reproducing the clang-tidy gate | Each clang's own, which `setup-toolchain.sh` installs |
| `clang-format` 22+ | the formatting gate | Run `clang-format -i` on changed files before pushing; older versions read `{ a * b }` in a requires-expression as a pointer declaration |
| [FileCheck](https://pypi.org/project/filecheck/) | the codegen tests | The pure-Python port of LLVM's, pinned by hash in [`tools/filecheck-requirements.txt`](tools/filecheck-requirements.txt), which `setup-toolchain.sh` installs |
| [MkDocs Material](https://squidfunk.github.io/mkdocs-material/) | building the documentation site | Hash-pinned in [`tools/mkdocs-requirements.txt`](tools/mkdocs-requirements.txt) |

### Layout and naming

The test tree mirrors the header tree, and `test/CMakeLists.txt` fails configuration if it ever stops doing so: `include/xstd/bits/bit_ranges/from_blocks.hpp` is answered by `test/src/bits/bit_ranges/from_blocks.cpp`. The rule runs one way — every public header needs a source, `detail/` excepted, being machinery rather than interface. It does not forbid a source that answers no header, and some directories are exactly that.

**A directory whose name is a header's is that header's tests. A `std_`-prefixed one is a contract's.** `bits/std_set/` holds a workload rather than a clause, the sieve, run over every set alike. The clauses themselves are in `spec/`, and are not tests of `std::set` or `std::vector<bool>`, nor tests of ours either: each runs one Standard clause's requirements over every type claiming to meet it, ours and the standard library's and Boost's alike, so the claim is checked against the same primitives on all of them.

**`spec/` is laid out by the Standard.** Its tree is the draft's table of contents: every clause with subclauses is a directory, every leaf clause a source, each named by its stable name. Where a name opens with its parent's stable name, that stutter is dropped; everywhere else the name stays whole. `[set.cons]` (23.4.6.2) is `spec/containers/associative/set/cons.cpp`, `[associative.reqmts.general]` (23.2.7.1) is `spec/containers/container.requirements/associative.reqmts/general.cpp`, and `[span.sub]`, under `[views.span]` under `[views.contiguous]`, is `spec/containers/views/contiguous/views.span/span.sub.cpp`. No shorter rule holds: `[vector.bool]` is a sibling of `[vector]`, and `[associative.reqmts]` sits under `[container.requirements]`. Every case runs over the one list of its reading: `test::spec::set::all` in `test/include/test/spec/set.hpp`, which puts the standard library's models first and then every column of ours: fixed, dynamic, inplace, small, a user's own storage through the set adaptor, and `xstd::bit_set_view` over a fixed and a growing set. No set view is standard, so the views answer to `[set]` less what owning implies: a case whose declaration a view lacks, a constructor, an assignment, a swap or a value-returning operator, takes `test::spec::set::owners`, the same list without them, and so does `[container.requirements]`, which is about containers. The sequence reading's take `test::spec::sequence::all` from `test/include/test/spec/sequence.hpp`, each column behind its model: `std::array<bool, N>` before the fixed sequences, `std::vector<bool>` before the dynamic and small ones, and `std::inplace_vector<bool, N>`, where the standard library has it, before the inplace ones. The span reading's clauses, under `spec/containers/views/contiguous/views.span/`, take `test::spec::span::all` from `test/include/test/spec/span.hpp`: `std::span<bool>` and `std::span<bool const>` at run-time and static extents first, then `xstd::bit_span` over the whole of an owner's bits and `xstd::bit_subspan` over a window of them, three positions short of a block boundary, at run-time and static extents, mutable and const. A clause that covers only some columns takes the list named after the one it describes: `[array.members]` as `spec/containers/sequences/array/members.cpp` takes `array_all`, `[vector.bool.pspc]` as `spec/containers/sequences/vector.bool/pspc.cpp` `vector_all`, `[inplace.vector.modifiers]` as `spec/containers/sequences/inplace.vector/modifiers.cpp` `inplace_vector_all`, and `[sequence.reqmts]`'s modifiers `growable_all`, which is the last two together. A leaf clause too heavy for one source becomes a directory of sources split by the clause's own operation groups: `[container.reqmts]` is `spec/containers/container.requirements/general/container.reqmts/`, with `types.cpp`, `construction.cpp`, `iterators.cpp`, `equality.cpp`, `swap.cpp` and `size.cpp`. A requirement the Standard does not state sits under `spec/xstd/`, as ours alone — a set's shifts, its hash, its `front` and `back`.

**A clause reads top to bottom like the clause.** It has one case per declaration, in the draft's order, each preceded by the single line `// [stable.name]/paragraphs: declaration` citing the paragraphs from [eel.is/c++draft](https://eel.is/c++draft/). A declaration the synopsis states and no paragraph describes cites `[set.overview]` without paragraphs, and one that ours alone declares names its interface instead, as `// xstd set: constexpr X operator<<(const X& lhs, size_t n);`. Declarations that one primitive checks together, such as a stream's extraction and insertion, share a case whose line cites both. The case is named after the declaration — `AndAssign`, `SetPos`, `ToUllong`, `LowerBound` — which is where a failure log should send the reader. It is a plain `BOOST_AUTO_TEST_CASE` whose body runs over every type of the list through `test::for_each_type` from `test/include/test/for_each_type.hpp`, each type under a context naming it, so a failure names the declaration, the type and the input. That keeps one registered case per declaration rather than one per declaration and type, which as `BOOST_AUTO_TEST_CASE_TEMPLATE` roughly doubles a clause's compile time; the price is that `--run_test` selects a declaration, not a declaration for one type.

**The inputs, not the lists, carry the cost.** A case body loops over one materialized input set from the reading's `inputs` namespace, each input its `origin` followed by its operands:

```cpp
// [associative.reqmts.except]/3: a.swap(b), swap(a, b)
BOOST_AUTO_TEST_CASE(Swap)
{
        test::for_each_type<test::spec::set::owners>([]<class T> -> void {
                for (auto const [from, a, b] : inputs::pairs<T>()) {
                        auto const on_failure = context(from, a, b);
                        mem_swap_nothrow()(a, b);
                }
        });
}
```

The builders — `sets`, `pairs`, `triples`, `keyed_sets`, `key_lists` and `listed_sets` for the set reading, `sequences`, `pairs`, `indexed`, `index_pairs`, `prefixes`, `positions` and `spans` for the sequence one, and `views`, `pairs`, `indexed` and `spans` for the span one — collect from the exhaustive generators of `test/include/test/set/exhaustive.hpp`, the sequence reading's own enumerations and the sampler of `test/include/test/spec/random.hpp`, over a carrier of keys, positions or bools that each type is then rebuilt from. The clauses of `[container.requirements]` that sets and sequences both meet run over `test::spec::container::all` from `test/include/test/spec/container.hpp`, whose builders hand each type its own reading's inputs. Edge cases, the empty and the full object and the ends of the width, run at every width. An exhaustive enumeration runs only where the width a type holds without growing is small enough for its order: for sets, linear and quadratic ones up to 24 keys and cubic and quartic ones up to 17; for sequences, linear ones up to 64 positions, quadratic ones up to 32 and cubic ones up to 17. A type that holds no width of its own runs each at the enumeration's own limit. A `_with_` builder adds the one costlier enumeration a declaration turns on, such as every pair of doubletons for an ordering. Each builder is a `fixed_` part, deterministic and callable in a constant expression where the type is a literal one, followed by a `random_` part. The `context` reports an input's origin and operands only if a check on it failed.

**A view is handed out with its owner.** A view cannot outlive what it views, so an input never holds one alone: a builder hands out a `test::spec::viewed<V>` from `test/include/test/spec/view.hpp`, which holds the owner built from the input's keys or bools in a base, built first, and derives from the view taken over it. Its copy copies what is viewed, so a case's scratch copy, `auto x = a;`, leaves the input as it was, exactly as for an owner; `a.view()` is the view's own copy, which shares the owner, and `test::spec::subject(a)` is the candidate itself wherever its type is asked something, such as its `std::hash`. A view takes its widths and enumerations from its owner, `test::spec::owner_t<V>`, and each reading says which owner and how to view it by specializing `test::spec::view_traits<V>` for the views in its list: the set reading views a whole set, and the span reading also a window, with every position around it set, so a read or a write that strays past the window shows.

The samples draw K of N keys by Floyd's algorithm from `std::mt19937_64`, reducing to a range by their own rejection rather than through a `std` distribution, so every standard library draws the same keys from the same seed, at every width. `XSTD_BITS_TEST_SEED` sets the seed and `XSTD_BITS_TEST_SAMPLES` the samples per density; a failing check reports the seed, width and densities it ran under, which is all a rerun needs.

`bits/block/` carries no prefix on purpose. Block is this library's own named requirement rather than a Standard clause, so there is no `std_` to claim.

**In a clause sweep no implementation gets a shorter name than another.** Every candidate is spelled with its namespace — `std::set`, `std::flat_set`, `xstd::bit_fixed_set`; `std::vector<bool>`, `xstd::bit_vector` — and these sources carry no `using namespace xstd;`. Ours is one implementation among those being checked and gets no name lookup it has not earned: an unqualified `bit_fixed_set` sitting in a list where `std::flat_set` had to be spelled out makes ours read as the local default, which is exactly the thing a conformance sweep must not assume. The harness directives (`test`, `test::set`, `test::sequence`) stay — they name the checking primitives, which are applied identically to every candidate, so they privilege nobody.

**The harness sits outside the library, on purpose.** It is a top-level `namespace test`, reached as `<test/...>`, with no `xstd` above it. Nested inside `xstd` — where it used to be — an unqualified name in a harness header falls back to the library and finds *our* overload for every candidate, `std::` ones included, at which point the sweep quietly stops comparing implementations and starts confirming ours. That is not a discipline to keep up; there is now no enclosing namespace to fall back to.

It was not hypothetical. `set/composable.hpp` wrote `ranges::views::set_union` meaning range-v3's, and got it only because that header happens to sort before the one declaring `xstd::ranges` in all three sources that include it. Re-order the includes and it would have found `xstd::ranges` instead and stopped compiling. It says `::ranges` now, the arrangement no longer depends on either, and `tools/qualified_ranges.py` fails on a `ranges::` that names no namespace.

Boost is worth knowing here, because it splits both ways: Boost.Unordered puts its harness in a top-level `namespace test` with no `using namespace boost` anywhere, while Boost.Container and Abseil nest theirs in the library namespace — and Boost.Container's tests show the cost, naming its own container unqualified 45 times against an always-spelled-out `std::`.

**Suites nest directory-wise.** One `BOOST_AUTO_TEST_SUITE` per path component under `test/src/`, the file stem included, each component PascalCased, the dots of a stable name splitting words as underscores do. That makes the suite path the CTest target id, spelled the other way round, so a failing target says where to look:

| source | target | suites |
| :--- | :--- | :--- |
| `test/src/bits/detail/owned_bit_blocks.cpp` | `test.bits.detail.owned_bit_blocks` | `Detail` / `OwnedBitBlocks` |
| `test/src/bits/detail/resizable_bit_blocks.cpp` | `test.bits.detail.resizable_bit_blocks` | `Detail` / `ResizableBitBlocks` |
| `test/src/spec/containers/associative/set/cons.cpp` | `test.spec.containers.associative.set.cons` | `Spec` / `Containers` / `Associative` / `Set` / `Cons` |

With one subtraction: `bits` is the first component of every source outside `spec/`, so as a suite it distinguishes nothing and is left out. `test/src/bits.cpp` is what remains — the umbrella over the whole library, and the one source whose cases sit in the master suite. `spec/` keeps its `Spec`, which is what tells a clause's suites from a header's.

An umbrella source takes the stem like any other, so `test/src/bits/bit_ranges.cpp` is `BitRanges`, alongside the `BitRanges` / `FromBlocks` of the directory beside it. Nothing else goes in a suite name: what a sweep covers belongs in its case or its inputs, not in place of the directory it lives in.

**Cases are declarative.** A case name is a sentence about what holds, with the thing under test as the implied subject — `TheOrderingsAgreeInsideASingleBlock`, `AWidthInTheTypeIsAStaticExtent`, `DefaultConstructionYieldsAnEmptySet`. A name that only says which members were exercised (`Observers`, `Operators`, `Constructors`) names where the test looked rather than what it claims, and reads as nothing at all in a failure log. A conformance check may be the predicate itself, since that already is the claim: `IsRegular`, `IsTrivial`, `IsABitSequence`. A clause under `spec/` is the exception: its cases are named after the declarations they check, whose citation line states the claim.

[xstd-ints](https://github.com/rhalbersma/xstd-ints) and [xstd-misc](https://github.com/rhalbersma/xstd-misc) nest their suites the same way, keeping their first component, `Ints` and `Misc`, and name their cases the same way, so the three libraries' test trees read alike.

## Getting a toolchain

Ubuntu 24.04 ships GCC 13, clang 18, CMake 3.28 and Boost 1.83, and none of them is what CI builds with: GCC 13
rejects `-std=c++2c`, [`CMakeLists.txt`](CMakeLists.txt) asks for CMake 3.30, clang-format before 22 reads `{ a * b }`
in a requires-expression as a pointer declaration, so it calls files dirty that are clean against
[`.clang-format`](.clang-format), and Boost 1.83 predates Boost.Hash2, which the library's headers include.
[`tools/setup-toolchain.sh`](tools/setup-toolchain.sh) brings a container as close to the GitHub Actions ladders as an
Ubuntu box gets, every rung of [README.md](README.md)'s matrix and the Boost CI resolves:

- GCC 15 and 16 from the Ubuntu toolchain PPA, and the GCC trunk snapshot the development rung uses, as `g++-17`;
- clang 22, 23 and trunk, as `clang++-24`, each with its clang-tidy, and clang-format 22 and libc++ 22, from apt.llvm.org;
- GCC 15's 32-bit multilib, for the i686 leg, and range-v3 and Google Benchmark, from apt;
- the same clang-format 22 as an unversioned `clang-format`, CMake, the coverage job's gcovr and the codegen tests'
  FileCheck, from PyPI, pinned by hash in [`tools/clang-format-requirements.txt`](tools/clang-format-requirements.txt),
  [`tools/cmake-requirements.txt`](tools/cmake-requirements.txt),
  [`tools/gcovr-requirements.txt`](tools/gcovr-requirements.txt), a copy of the one the job installs, and
  [`tools/filecheck-requirements.txt`](tools/filecheck-requirements.txt);
- Boost 1.92's Container, Dynamic Bitset, Hash2, Test and Unordered, the libraries [`vcpkg.json`](vcpkg.json) names,
  built by GCC 15 from Boost's CMake release tarball, checked against the SHA-256 Boost publishes, into `/usr/local`,
  and again at `-m32` into `/usr/local/i686` for the i686 leg, as CI's vcpkg builds them for its 32-bit triplet.

```sh
tools/setup-toolchain.sh
```

apt's libc++ packages exclude one another, so libc++ stays at 22; the script names the command that swaps in another
for a libc++ leg of a newer rung. The script is idempotent, so re-running it on a warm container is safe.

In a [Claude Code cloud](https://code.claude.com/docs/en/claude-code-on-the-web) environment, the environment's
setup script runs it, so every session starts with the rung already in place. That field holds a script rather than
a command, and it runs from outside the checkout, so it needs a shebang and an absolute path:

```sh
#!/usr/bin/env bash
set -euo pipefail
for dir in /home/user/*/; do
        script="${dir}tools/setup-toolchain.sh"
        if [ -x "$script" ]; then
                exec "$script"
        fi
done
echo "setup-toolchain.sh not found in any checkout under /home/user" >&2
exit 1
```

The field is configured on the environment, not in this repository, and one environment serves every repository it
opens — so each of them needs this script at this path.

## Building and testing locally

Two paths, and which one you want depends on whether you are developing xstd-bits or only checking that it configures,
installs and consumes. The library is header-only, so without the tests there is nothing to find and nothing to compile:

```sh
cmake --preset no-tests
cmake --build --preset no-tests
```

The full suite needs the test dependencies from the table above, and a compiler from the ladders. Name it: on Ubuntu
24.04 the default `c++` is GCC 13, which rejects `-std=c++2c`. With what `setup-toolchain.sh` installs, no vcpkg is
needed:

```sh
cmake -S . -B build -DCMAKE_CXX_COMPILER=g++-15
cmake --build build --parallel
ctest --test-dir build --output-on-failure --parallel
```

The repository also provides CMake presets for common local configurations. They name no compiler, so `CXX` picks it
on the first configure; `dev-cxx26` builds the tests at C++26, as the C++26 legs do:

```sh
CXX=g++-15 cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

The `*-vcpkg` presets additionally resolve the dependencies through vcpkg, using the toolchain at `VCPKG_ROOT`:

```sh
CXX=g++-15 cmake --preset dev-vcpkg
cmake --build --preset dev-vcpkg
ctest --preset dev-vcpkg
```

The Boost.Test that `setup-toolchain.sh` builds is GCC 15's, and serves GCC 15 and 16 and clang 22 and 23. A compiler on libc++ or on the
trunk snapshot's libstdc++ needs a Boost.Test built for it: linked with libc++ or with GCC 17's
libstdc++, GCC 15's fails before the first test, on a corrupted parameter. CI gets one from vcpkg, which builds Boost
with the compiler under test. Locally, [`tools/boost-test.sh`](tools/boost-test.sh) builds the framework from the
installed headers with the compiler and flags given, in about a minute, and prints the `-D` that makes the suite use
it:

```sh
cmake -S . -B build-libcxx -DCMAKE_CXX_COMPILER=clang++-22 -DCMAKE_CXX_FLAGS=-stdlib=libc++ -DCMAKE_EXE_LINKER_FLAGS=-stdlib=libc++ \
      "$(tools/boost-test.sh build-boost-test-libcxx clang++-22 -stdlib=libc++)"
```

Before a push, [`tools/ci-local.sh`](tools/ci-local.sh) runs the GitHub Actions ladders' Linux legs on what
`setup-toolchain.sh` installs, so a change is green here before it waits on CI's runners:

- the suite on GCC 15, 16 and 17-SVN, with the benchmark tree, and on clang 22, 23 and 24-SVN, each clang on its own
  rung's libstdc++;
- the C++26 legs on GCC 16 and 17-SVN, the libc++ 22 leg, the i686 leg, the BMI2 legs on GCC 15 and clang 22, and the
  two hardened legs, libstdc++'s assertions and libc++'s fast mode;
- clang-tidy 22, 23 and 24-SVN, through the clang-tidy job's own script;
- the coverage gate, on GCC 15 with the job's arguments, through its own gcovr script, failing below 100% of lines or
  branches;
- the codegen tests on both compilers' stable rungs;
- the format gate, and the Audit job's checks.

The clang-tidy and coverage scripts are rhalbersma/cpp-ci's, fetched at the commit the workflows pin, so a local verdict is the one CI
reaches. The runner takes a list of legs, or runs them all, one after another, with every core each; `--list` names
them. Each leg logs to `build/ci-local/<leg>.log`, and the run ends in one line per leg. The suite legs build in Debug,
or in `CI_LOCAL_BUILD_TYPE`; CI builds both. A suite leg's build tree is removed once it passes, and `CI_LOCAL_KEEP=1`
keeps it.

```sh
tools/ci-local.sh                  # every leg
tools/ci-local.sh gcc-17 tidy-24   # the ones a change is likeliest to break
```

MinGW, s390x, Android, Emscripten, Apple Clang, iOS, clang-cl and MSVC have no Linux equivalent, and libc++ 23 and
24-SVN would each need the libc++ swap above. The sanitizer, CodeQL, consumption, fuzzing and mutation jobs are not in
it either; the fuzzing and mutation commands are in the sections below, and actionlint is a separate binary that setup does not
install.

### Reproducing the coverage gate

```sh
tools/ci-local.sh coverage
```

The leg builds and runs the suite on GCC 15 with the coverage job's arguments, then runs cpp-ci's own gcovr script,
fetched at the commit the workflows pin, which fails below 100% of lines or branches. The exclusion patterns and bars
are therefore the Coverage workflow's, not a copy of them.

### Reproducing the clang-tidy gate

```sh
tools/ci-local.sh tidy-22
```

The leg runs the clang-tidy job's own script, fetched at the commit the workflows pin, on the stable rung; `tidy-23`
and `tidy-24` run the other two.

### Building the documentation

[`mkdocs.yml`](mkdocs.yml) serves the README as the site's index and the pages under `doc/` beside it, leaving out the
paragraph inventories under `doc/audit/`, `doc/mutation.md` and `doc/vendor.md`, and
[`tools/mkdocs_hooks.py`](tools/mkdocs_hooks.py) points each relative link, written for GitHub, at the page the site
serves for it, or at its file on GitHub. The hook also fails the build on a citation left unlinked in prose: a section
of the working draft, such as `[template.bitset]/1`, links to it at [eel.is/c++draft](https://eel.is/c++draft/), and a
WG21 paper or document, such as `P0843R14` or `N4950`, to its [cplusplus/papers](https://github.com/cplusplus/papers)
issue or to `wg21.link`. The hook warns, which `--strict` makes a failure, on a list item, or a block continuing one,
indented one to three spaces, which the site would render outside the list it belongs to. To preview the site as it is
edited:

```sh
python3 -m venv build/mkdocs && build/mkdocs/bin/pip install --require-hashes -r tools/mkdocs-requirements.txt
build/mkdocs/bin/mkdocs serve --strict
```

### Asking MSVC first

MSVC has no Linux equivalent, but [`tools/msvc-check.py`](tools/msvc-check.py) compiles test sources on Compiler
Explorer's MSVC, VS 2022 and the newest, with the ladder's flags; `--changed` takes the tests a branch touches and those
mirroring its headers. A pass there covers the tests it compiled, not the whole ladder.

## Fuzzing

The tests check each operation on its own; the libFuzzer targets under [`test/fuzz/`](test/fuzz) check *sequences* of them. Each target decodes its input bytes into operations, applies them to two owners of one type and to a model of each side by side, and after every step compares the two; on a divergence it prints the operation's index and name and aborts. Keys and positions are reduced into range, so every input is valid.

| Target | xstd owners | Model |
| :--- | :--- | :--- |
| `fuzz_set` | `bit_set`, `bit_fixed_set<N>`, `bit_inplace_set<N>`, `bit_small_set` | `std::set<std::size_t>` |
| `fuzz_vector` | `bit_vector`, `bit_array<N>`, `bit_inplace_vector<N>`, `bit_small_vector` | `std::vector<bool>` |
| `fuzz_valarray` | `bit_valarray`, `bit_fixed_valarray<N>`, `bit_inplace_valarray<N>`, `bit_small_valarray<N>`, with slices and masks | `std::vector<bool>`, operated on elementwise |

The first input byte picks the owner type, at widths on both sides of a block boundary. A set's left shift is modelled as what the library does for every owner: translate by `n` and keep the keys below `max_size()`.

They need clang, which is what ships libFuzzer. `XSTD_BITS_BUILD_FUZZERS` is off by default and independent of `BUILD_TESTING`:

```sh
cmake -S . -B build-fuzz -DCMAKE_CXX_COMPILER=clang++-22 -DBUILD_TESTING=OFF -DXSTD_BITS_BUILD_FUZZERS=ON
cmake --build build-fuzz --parallel 2
mkdir -p corpus && build-fuzz/test/fuzz/fuzz_set -max_total_time=120 corpus test/fuzz/corpus/fuzz_set
```

The targets are built with ASan and UBSan, and `XSTD_BITS_FUZZ_COMPILE_OPTIONS` and `XSTD_BITS_FUZZ_LINK_OPTIONS` replace those flags. The first directory on the command line receives what the run discovers; the checked-in seeds under `test/fuzz/corpus/<target>/` are read but left alone. A crash is written as `crash-<sha1>` in the working directory, and reproduces by passing that file to the target binary. With `BUILD_TESTING` on as well, CTest replays each seed corpus once as `fuzz.<target>`. A seed named `regression-...` is a minimized input that once found a bug, and stays to keep it found.

[ClusterFuzzLite](https://google.github.io/clusterfuzzlite/) runs the same targets in CI, built by [`.clusterfuzzlite/build.sh`](.clusterfuzzlite/build.sh) in the OSS-Fuzz builder image: [`cflite_pr.yml`](.github/workflows/cflite_pr.yml) for five minutes on every pull request, under ASan and UBSan, and [`cflite_batch.yml`](.github/workflows/cflite_batch.yml) weekly for half an hour, keeping the corpus it grows. A crash fails the job and is uploaded as an artifact.

## Codegen tests

The unit tests show that a kernel computes the right values, but not which instructions it takes to do so. A branch chosen by the preprocessor, such as the hash's expansion of a block into bools, is right on every leg whichever branch the build picked, so a detection that stops firing passes every test. [`test/codegen/`](test/codegen) compiles small `extern "C"` wrappers to assembly once per target and reads the result two ways:

- **FileCheck directives** above a wrapper, under a prefix per target configuration. They require the expansion's PDEP at `-march=x86-64-v3`, its single masked store at `-march=x86-64-v4`, and the byte table where PDEP is slow or absent, and they forbid a branch in the folded reductions and in taking a set's lowest key.
- **Pairs of wrappers** that must compile to the same instructions: each operation on one- and two-block `bit_fixed_set`s beside the same operation written by hand on the words it holds, and each algorithm's iterator form beside its range form over the window of the same positions. A pair that drifts apart is the library doing worse than hand-written code, or one shape doing worse than the other.

```bash
pip install --user --break-system-packages --require-hashes -r tools/filecheck-requirements.txt
cmake -S . -B build/codegen -DCMAKE_CXX_COMPILER=g++-15 -DBUILD_TESTING=OFF -DXSTD_BITS_BUILD_CODEGEN_TESTS=ON
ctest --test-dir build/codegen --output-on-failure
```

`tools/ci-local.sh codegen` runs both compilers' stable rungs, as the [Codegen workflow](.github/workflows/codegen.yml) does. The expectations are written for x86-64 under GCC and Clang. The unit tests compile with `-march=native`, so each leg executes the branch its runner's processor selects, which GitHub does not fix; the codegen tests are what pin every branch.

## Standard library test suites

libc++, libstdc++ and the MSVC STL each test their `vector<bool>` and `set` against the standard's paragraphs, written
by people with no stake in xstd-bits. With `-DXSTD_BITS_BUILD_STD_TEST_SUITES=ON`, [`test/std-test-suite/`](test/std-test-suite)
fetches those tests, and the ones elsewhere that use `vector<bool>`, at the stable rung's tags through cpp-ci's
`std_test_suite` adapter, at the commit [`clang-libc++.yml`](.github/workflows/clang-libc++.yml) pins, and rewrites
them onto this library's containers. A mapping per suite and directory, `<suite>-<directory>.toml`, names what is taken
and each departure from it, and a mapping per subject, `<subject>.toml`, the rewrites onto one of this library's
types. [doc/vendor.md](doc/vendor.md) records what became of each test against each subject, and a test in each suite
job fails when it no longer matches the build. They need git and Python 3.11:

```sh
cmake -S . -B build/suites -DCMAKE_CXX_COMPILER=g++-15 -DXSTD_BITS_BUILD_STD_TEST_SUITES=ON
cmake --build build/suites --parallel
ctest --test-dir build/suites --output-on-failure
```

The `std_test_suites` jobs of the GCC, Clang libc++ and MSVC workflows run them on every pull request, on the stable
rung in Debug, since what is under test is the mapping onto the subjects rather than the compiler. The
[Test-suite trunk workflow](.github/workflows/std-test-suite-trunk.yml) runs libstdc++'s at GCC trunk weekly, against
the same mappings, as an early warning of what the next release's tests change; it reports an entry trunk has edited
rather than failing configuration, and is no gate.

## Proofs

The tests check the block kernels on chosen and enumerated inputs, but a 64-bit block has 2^64 values and 64 offsets, and a bug that needs one pattern at one offset can sit outside every enumeration. [`test/proofs/`](test/proofs) proves the straight-line kernels equal to their specifications for every input, with [Z3](https://github.com/Z3Prover/z3)'s Python bindings, at every block width the library takes: 8, 16, 32, 64 and 128 bits. The method, layout and workflow are xstd-ints', whose `test/proofs/` proves its portable `<bit>` kernels:

- [`specifications.py`](test/proofs/specifications.py) states what each kernel computes as the obvious statement about each bit of its result: which bit of which input it is, or that it is clear.
- [`kernels.py`](test/proofs/kernels.py) transcribes each kernel statement by statement: `shl`, `shr` and `partial_block_mask`, `shr_up_to_width`, `block_at`'s read and masked write, `masked_block`, and `unary_table` and `binary_table`. Each records what the C++ needs there to be defined, a shift by a count below the promoted width: a block narrower than `int` is promoted before it shifts.
- [`blocks.py`](test/proofs/blocks.py) adds to the word operations of the pinned xstd-ints' `test/proofs/operations.py`, which it imports from the sources FetchContent fetched, the `std::size_t` counts these kernels shift by.
- [`prove.py`](test/proofs/prove.py) proves each kernel under its preconditions, with every shift it executes defined. Four mutants, each a kernel with one deliberate error, must be refuted. One, a `partial_block_mask` without its full-width branch, is refuted only from 32 bits: below that, the promotion to `int` makes its shift by the width defined and its answer right.
- [`drift.py`](test/proofs/drift.py) holds the models to the C++, since a proof is about the transcription: it runs the compiled kernels through [`drift.cpp`](test/proofs/drift.cpp) at every block width on edge values and pseudo-random blocks, and requires every output to equal the model's.

Z3 is pinned by hash in [`tools/z3-requirements.txt`](tools/z3-requirements.txt), as xstd-ints pins it:

```sh
pip install --user --require-hashes -r tools/z3-requirements.txt
cmake -S . -B build/proofs -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-15 -DBUILD_TESTING=OFF -DXSTD_BITS_BUILD_PROOFS=ON
cmake --build build/proofs
ctest --test-dir build/proofs --output-on-failure --verbose
```

`prove.py --widths 16 --jobs 4`, with `XSTD_INTS_PROOFS` naming xstd-ints' `test/proofs/`, is the quick check while editing a kernel or its model. The [Proofs workflow](.github/workflows/proofs.yml) runs every width weekly, by hand, and on a pull request touching a proved kernel or the proofs. It is not a required check, since its path filter would leave it pending on every pull request it does not cover. The loops above these kernels, the selects, the bit stream and the gathers, are the next step.

## Mutation tests

Coverage shows a line runs; [`tools/mutate.py`](tools/mutate.py) shows a test would fail if it were wrong. It changes one operator, literal or call at a time in a header, rebuilds the tests that include it, and runs them. A mutant every one of them passes is either a missing test or a change that cannot alter what the code computes, and [doc/mutation.md](doc/mutation.md) lists the second kind with the reason for each. A change to a header in its scope that leaves a new survivor needs a test that kills it, or a row there saying why none can.

[doc/mutation.md](doc/mutation.md) also gives the commands. The [Mutation workflow](.github/workflows/mutation.yml) reruns the scope weekly and by hand, and fails on a survivor the page does not list and on a listed one that a test now kills or the code no longer contains. It takes some three hours of a Linux runner, so it is not a required check.

## Benchmarks

[`benchmark/`](benchmark) holds [Google Benchmark](https://github.com/google/benchmark) executables, one per source
under `benchmark/src/`, for the sequences, sets, valarrays and views, with the workloads in `examples/include/` that the
tests share on their include path. `XSTD_BITS_BUILD_BENCHMARKS` is off by default:

```sh
cmake -S . -B build/benchmark -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++-15 -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build/benchmark --parallel
build/benchmark/benchmark/benchmark.set.sieve
```

Under CTest, in a build other than Debug, each benchmark is a smoke test, run with `--benchmark_min_time=1x`: that it
runs, not what it costs. The GCC ladder turns the option on, so its Release legs keep every benchmark compiling and
running against the current API; a number from a shared runner is worthless, so none is gated on.

## Required status checks

The names to tick under branch protection, exactly as GitHub reports them:

| Check | Covers |
| :--- | :--- |
| `actionlint / actionlint` | workflow syntax |
| `android / all` | NDK r30 at API 35, 36 and 37 |
| `apple_clang / all` | Xcode 16.4 and 26.6, Debug and Release |
| `audit` | `tools/audit.py` over `doc/audit/`, `tools/include_comments.py` and `tools/qualified_ranges.py` over the sources, and cpp-ci's layering check, at the commit the workflow pins, over `include/` |
| `clang / all` | Clang 22, 23, 24-SVN with libstdc++ |
| `clang_cl / all` | clang-cl on VS 2022, 2026, 2026-Preview |
| `clang_format / clang-format` | `clang-format --dry-run --Werror` against [`.clang-format`](.clang-format) |
| `clang_libcxx / all` | Clang 22, 23, 24-SVN with libc++ |
| `clang_tidy / all` | clang-tidy on all three rungs |
| `codegen / all` | the assembly of `test/codegen/` under GCC 15 and Clang 22 |
| `codeql / Analyze` | `security-extended` |
| `consumption / Consume` | the three CMake consumption models |
| `coverage / gcovr` | 100% of lines and branches |
| `gcc / all` | GCC 15, 16, 17-SVN |
| `ios / all` | the iOS Simulator at iOS 18, 26 and 27 |
| `mingw / all` | MinGW 15 and 16 |
| `msvc / all` | cl on VS 2022, 2026 and 2026-Preview |
| `msvc_analyze / all` | `/analyze` on the same three rungs |
| `s390x / all` | GCC 15's s390x cross compiler under QEMU |
| `sanitizers / all` | all fifteen sanitizer legs |
| `site` | `mkdocs build --strict`: every page and anchor a link names exists |
| `wasm32 / all` | Emscripten 6.0.12 under node |

Codecov posts two more, `codecov/project` and `codecov/patch`, which carry the same 100% bar for the whole
tree and for the diff.

The [Scorecard workflow](.github/workflows/scorecard.yml) cannot be required: it runs on pushes to `main` and
on a schedule, never on a pull request.

Nor can the [Claims workflow](.github/workflows/claims.yml), which runs on Thursdays and by hand. It checks what can
go false with nothing here changing: the README's CI matrix, against cpp-ci's toolchain table at the commit the
workflows call and at cpp-ci's `main`, through `tools/check-readme-matrix.py`. A scheduled run that fails opens an
issue titled "The weekly claims check failed", or comments on the open one.

Each ladder ends in an `all` job that is red unless every one of its legs succeeded, and that gate is what
branch protection requires: a leg name changes whenever a rung moves, the gate name does not.

The gate is this repository's own job, carrying the required name, beside the shared ladder it waits for. On a pull request, [`changes.yml`](.github/workflows/changes.yml) first compares the diff with the paths no ladder builds: prose, the README included, since no README example is compiled; `doc/`; `tools/`; `test/fuzz/`, which ClusterFuzzLite alone builds; `test/codegen/`, which its own workflow compiles to assembly; `mkdocs.yml`; and the workflows that are not ladders. `benchmark/` and `examples/` are not among them: the GCC ladder smoke-runs the one, and `test/` compiles against the other's `include/`. When every changed file is one of those, or Dependabot opened the pull request, the ladder is skipped and its gate passes: Dependabot's monthly bump opens on its own schedule, beside whatever holds the CI queue, and the weekly canary checks its pins once it merges. Any other file, a new directory included, runs the ladder, reduced for a compiler ladder as above, and the gate passes only if every leg did. Any other event, a manual run and the canary's weekly dispatch among them, always builds. The names under branch protection do not change.

## Releases

A release is a tag `vX.Y.Z` matching `project(VERSION)`, made after xstd-ints and xstd-misc have tagged the releases it pins. Before the tag, [CHANGELOG.md](CHANGELOG.md) has the release's entry, written from the pull requests merged since the previous tag and grouped by what a user meets, with its date in place of "unreleased". Consumers fetch a release by its tag, through CMake's FetchContent or a commit pin; the library goes to no package registry.

## License

By contributing, you agree that your contributions will be licensed under the [Boost Software License, Version 1.0](LICENSE_1_0.txt), the same license that covers the rest of this repository.
