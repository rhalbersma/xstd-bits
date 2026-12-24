# Standard library test suites

Each standard library's own tests of the containers this library generalizes, and what became of each one when it ran
against each of them. A section is one suite against one subject. `tools/vendor.py` writes it from the manifest that
rhalbersma/cpp-ci's adapter leaves in the build, and each suite job's `std-test-suite.<suite>-<subject>.table` test fails
when the section no longer matches it.

- **Mappings:** `test/std-test-suite/<suite>-<directory>.toml` name the directories a suite takes and each departure
  from their tests, and `<subject>.toml` the rewrites onto one of this library's types.
- **Hashes:** the first twelve hexadecimal digits of the test file's SHA-256 at the pinned commit.
- **Taken from:** each suite's own tests of `vector<bool>` and `set`, and its tests elsewhere that use `vector<bool>`: the
  algorithms, and libc++'s utilities or libstdc++'s iterators, range adaptors and hash.

The other containers this library generalizes have nothing at the pins for a subject to take. Neither suite tests
`inplace_vector`. Their `array` tests are over `int` and the like, and none over `bool`. Their `span` tests have no
`span<bool>` but libstdc++'s `span<const bool>` over a `bool` array, which no bit span views. Their `valarray` tests use
`valarray<bool>` only as the mask a `valarray<int>` is subscripted by or the result its comparisons answer. A pin that
brings such a test is reviewed when it moves.

A row's `outcome` is one of:

| outcome | meaning |
| :--- | :--- |
| `runs` | built and run as written, after the rewrite |
| `compiles` | a test of declarations alone, built as written |
| `runs, adapted` | built and run with the lines the note lists changed or dropped, each for the departure it names |
| `compiles, adapted` | as `compiles`, with lines changed as for `runs, adapted` |
| `builds` | built and linked as written, never run |
| `verified` | a test of diagnostics, compiled under Clang's `-verify`, which reports every diagnostic its markers expect |
| `rejected` | a test of diagnostics, which fails to compile with every error its `dg-error` markers name |
| `fails to compile` | expected not to compile, for the paragraph or reason the note gives |
| `fails at run time` | expected to fail when run, for the paragraph or reason the note gives |
| `not run` | left out, for the reason the note gives |

## libc++ against bit_vector

- **Pinned:** [https://github.com/llvm/llvm-project](https://github.com/llvm/llvm-project) at `834f1f315ce1aa5b6614c2fbb46eebbad461ad1c`.
- **Mappings:** the suite's `test/std-test-suite/libcxx-*.toml` for the directories it takes, and `bit-vector.toml` for the type.
- **Not selected:** 1880 files that do not match `vector<bool>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.copy/copy.pass.cpp` | `7bd9be9a55d6` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.copy/copy_backward.pass.cpp` | `ca6d59106db1` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.copy/copy_n.pass.cpp` | `3dc1b3b8d30e` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.copy/ranges.copy.pass.cpp` | `c63d01192620` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.copy/ranges.copy_backward.pass.cpp` | `2619633fd9c3` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.copy/ranges.copy_n.pass.cpp` | `733e78c89231` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.fill/fill.pass.cpp` | `f69fa4907d03` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.fill/fill_n.pass.cpp` | `8985d857b396` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.fill/ranges.fill.pass.cpp` | `a4925145de95` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.fill/ranges.fill_n.pass.cpp` | `30bd606d5996` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.move/move.pass.cpp` | `c5919acb10a6` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.move/move_backward.pass.cpp` | `356f48e081dc` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.move/ranges.move.pass.cpp` | `c6dde1649b8c` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.move/ranges.move_backward.pass.cpp` | `30d121905638` | runs |  |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.rotate/ranges_rotate.pass.cpp` | `c14ff24d631e` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.rotate/rotate.pass.cpp` | `dc5893911fb3` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.swap/ranges.swap_ranges.pass.cpp` | `fb0582f6d9ac` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.modifying.operations/alg.swap/swap_ranges.pass.cpp` | `31d6f02713da` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.contains/ranges.contains.pass.cpp` | `522a05997384` | runs |  |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.count/count.pass.cpp` | `1ac8db305ae4` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.count/ranges.count.pass.cpp` | `417e99545def` | runs, adapted | static_assert(test()); (libc++'s word-wise algorithms over its own __bit_iterator) |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.equal/equal.pass.cpp` | `ff8f07d91877` | runs |  |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.equal/ranges.equal.pass.cpp` | `8cfcc19fd854` | runs |  |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.find/find.pass.cpp` | `dc3fb84be843` | runs |  |
| `libcxx/test/std/algorithms/alg.nonmodifying/alg.find/ranges.find.pass.cpp` | `b60c54c8842b` | runs |  |
| `libcxx/test/std/algorithms/alg.sorting/alg.three.way/lexicographical_compare_three_way.pass.cpp` | `852950fb21d6` | runs |  |
| `libcxx/test/std/algorithms/alg.sorting/alg.three.way/lexicographical_compare_three_way_comp.pass.cpp` | `5538a26c6bbe` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/append_range.pass.cpp` | `a7bb6ff8b52a` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/assign_copy.pass.cpp` | `786caa6714a6` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/assign_initializer_list.pass.cpp` | `8ac695a13daf` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/assign_iter_iter.pass.cpp` | `bf33e7e26c13` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/assign_move.pass.cpp` | `a0d3785c2f48` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/assign_range.pass.cpp` | `2597e4d51293` | runs, adapted | assert(v == (std::vector{true, true, false})); (no == between a bit vector and std::vector<bool>) |
| `libcxx/test/std/containers/sequences/vector.bool/assign_size_value.pass.cpp` | `c1c029389fc2` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/at.pass.cpp` | `c16bb2a0fbe3` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/at_const.pass.cpp` | `1ad4a6be52c4` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/capacity.pass.cpp` | `bd0cdf5c5148` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/compare.pass.cpp` | `611e6f3d6591` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/compare.three_way.pass.cpp` | `84536e3f356e` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/const_reference.pass.cpp` | `b2c54fc371d8` | runs, adapted | ASSERT_SAME_TYPE(CRefT, std::__bit_const_reference<std::vector<bool> >); (const_reference is the bit vector's own proxy) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_default.pass.cpp` | `91e7235d968d` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()); LIBCPP_ASSERT(c1.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_from_range.pass.cpp` | `ae75de83eac2` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/construct_iter_iter.pass.cpp` | `c858cf3457f9` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_iter_iter_alloc.pass.cpp` | `20896f7a3a51` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_size.pass.cpp` | `77edfa17212e` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_size_value.pass.cpp` | `a95b41f6af6a` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_size_value_alloc.pass.cpp` | `239cc590980b` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/copy.pass.cpp` | `099b47ccca0a` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/copy_alloc.pass.cpp` | `85df1926257b` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()) |
| `libcxx/test/std/containers/sequences/vector.bool/ctor_exceptions.pass.cpp` | `9ca34bf93742` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/default_noexcept.pass.cpp` | `9322089620ca` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/dtor_noexcept.pass.cpp` | `6b7ff6d79584` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/emplace.pass.cpp` | `da74c7e0c7d2` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/emplace_back.pass.cpp` | `2114e98de894` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/empty.pass.cpp` | `c02fbea895f1` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/empty.verify.cpp` | `1782f8452118` | verified |  |
| `libcxx/test/std/containers/sequences/vector.bool/enabled_hash.pass.cpp` | `f3922952e6c6` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/erase_iter.pass.cpp` | `1626d6e39a3b` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/erase_iter_iter.pass.cpp` | `4308b6117e67` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/find.pass.cpp` | `ce82dff5fad1` | runs, adapted | static_assert(tests()); (libc++'s word-wise find over its own __bit_iterator) |
| `libcxx/test/std/containers/sequences/vector.bool/flip.pass.cpp` | `9d448c597d57` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/get_allocator.pass.cpp` | `a2c1f841bc86` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/initializer_list.pass.cpp` | `3925ac3909fe` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/initializer_list_alloc.pass.cpp` | `a1a77b5186d1` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_initializer_list.pass.cpp` | `8eac48e5232b` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_iter_iter.pass.cpp` | `fa5e3a732705` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_size_value.pass.cpp` | `c1141d3da82b` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_value.pass.cpp` | `9c67396f68b1` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/insert_range.pass.cpp` | `cfc17f671495` | runs, adapted | assert(v == (std::vector{true, true, false})); (no == between a bit vector and std::vector<bool>) |
| `libcxx/test/std/containers/sequences/vector.bool/iterator_concept_conformance.compile.pass.cpp` | `877d7324a1f2` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/iterators.pass.cpp` | `4b0f26352d9b` | runs, adapted | ASSERT_SAME_TYPE(ConstIterRefT, std::__bit_const_reference<std::vector<bool> >); (const_reference is the bit vector's own proxy) |
| `libcxx/test/std/containers/sequences/vector.bool/max_size.pass.cpp` | `54d60eacfd4e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/move.pass.cpp` | `2b5de716ce17` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/move_alloc.pass.cpp` | `c39401b2f483` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/move_assign_noexcept.pass.cpp` | `ff0e0c366b0a` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/move_noexcept.pass.cpp` | `a5e20790f775` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/op_equal_initializer_list.pass.cpp` | `13a3e3eb7f46` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/push_back.pass.cpp` | `11b111d47b14` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/range_concept_conformance.compile.pass.cpp` | `64bbf9b43b1b` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference.swap.deprecated.verify.cpp` | `1a45b9cbed91` | not run | REQUIRES: std-at-least-c++26 |
| `libcxx/test/std/containers/sequences/vector.bool/reference.swap.pass.cpp` | `e88c28c83278` | runs, adapted | ASSERT_NOEXCEPT(v.swap(r1, r2)); ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced); ASSERT_SAME_TYPE(void, decltype(v.swap(r1, r2))); ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced); v.swap(r1, r2); ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/assign_bool.pass.cpp` | `1345f2bbf123` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference/assign_copy.pass.cpp` | `2147006250fc` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference/builtin_address_of.pass.cpp` | `56223ce9e5be` | fails to compile | [vector.bool.pspc]: reference's operator& yields the iterator to its element, not a pointer to the proxy |
| `libcxx/test/std/containers/sequences/vector.bool/reference/ctor_copy.pass.cpp` | `3b5e218787b7` | runs, adapted | ref.flip(); ([vector.bool.pspc]/10: no reference::flip(); an element is negated by assignment) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/ctor_no_default.compile.pass.cpp` | `6046838b48bc` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference/flip.pass.cpp` | `14c46e44ed31` | fails to compile | [vector.bool.pspc]/10: no reference::flip(); an element is negated by assignment |
| `libcxx/test/std/containers/sequences/vector.bool/reference/operator_bool.pass.cpp` | `4ef15a3c29e8` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference/triviality.compile.pass.cpp` | `84c3f15dab61` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/reserve.pass.cpp` | `a8eceb876f60` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/resize_size.pass.cpp` | `de77f47f77c1` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/resize_size_value.pass.cpp` | `64ec1aac4726` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/shrink_to_fit.pass.cpp` | `0728d15aaa56` | runs, adapted | unsigned bits_per_word = static_cast<unsigned>(sizeof(C::__storage_type) * CHAR_BIT); (libc++'s internal __storage_type, which is the bit vector's block_container_type::value_type) |
| `libcxx/test/std/containers/sequences/vector.bool/size.pass.cpp` | `47bd59fb0f7f` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/small_allocator_size.pass.cpp` | `8d8e42571436` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/swap.pass.cpp` | `9f73f57ed3c4` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/swap_noexcept.pass.cpp` | `5a653ac42f5d` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/types.compile.pass.cpp` | `ff4fd5751114` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.functions.format.pass.cpp` | `17dea9b8044b` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.functions.tests.h` | `c4f78270d64f` | not run | not a test source |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.functions.vformat.pass.cpp` | `2cc492786004` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.pass.cpp` | `816e848537be` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/parse.pass.cpp` | `1e8daf4e26c8` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/types.compile.pass.cpp` | `22eeadf5632f` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/vector_bool.pass.cpp` | `7dd9a484a116` | runs |  |
| `libcxx/test/std/utilities/format/format.formattable/concept.formattable.compile.pass.cpp` | `77256003513a` | compiles |  |
| `libcxx/test/std/utilities/format/format.formatter/format.formatter.locking/enable_nonlocking_formatter_optimization.compile.pass.cpp` | `4f31cc88c669` | compiles |  |
| `libcxx/test/std/utilities/variant/variant.variant/variant.assign/T.pass.cpp` | `5fb4429ca96b` | runs |  |
| `libcxx/test/std/utilities/variant/variant.variant/variant.ctor/T.pass.cpp` | `28c308a17d14` | runs |  |

## libc++ against bit_small_vector

- **Pinned:** [https://github.com/llvm/llvm-project](https://github.com/llvm/llvm-project) at `834f1f315ce1aa5b6614c2fbb46eebbad461ad1c`.
- **Mappings:** the suite's `test/std-test-suite/libcxx-*.toml` for the directories it takes, and `bit-small-vector.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libcxx/test/std/containers/sequences/vector.bool/append_range.pass.cpp` | `a7bb6ff8b52a` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/assign_copy.pass.cpp` | `786caa6714a6` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/assign_initializer_list.pass.cpp` | `8ac695a13daf` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/assign_iter_iter.pass.cpp` | `bf33e7e26c13` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/assign_move.pass.cpp` | `a0d3785c2f48` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/assign_range.pass.cpp` | `2597e4d51293` | runs, adapted | assert(v == (std::vector{true, true, false})); (no == between a bit vector and std::vector<bool>); static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/assign_size_value.pass.cpp` | `c1c029389fc2` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/at.pass.cpp` | `c16bb2a0fbe3` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/at_const.pass.cpp` | `1ad4a6be52c4` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/capacity.pass.cpp` | `bd0cdf5c5148` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression); assert(v.capacity() == 0); (an empty small vector holds its first 64 bits inside it, so its capacity starts at 64) |
| `libcxx/test/std/containers/sequences/vector.bool/compare.pass.cpp` | `611e6f3d6591` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/compare.three_way.pass.cpp` | `84536e3f356e` | runs, adapted | static_assert(test_sequence_container_spaceship_vectorbool()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/const_reference.pass.cpp` | `b2c54fc371d8` | runs, adapted | ASSERT_SAME_TYPE(CRefT, std::__bit_const_reference<std::vector<bool> >); (const_reference is the bit vector's own proxy); static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_default.pass.cpp` | `91e7235d968d` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()); LIBCPP_ASSERT(c1.__invariants()); (libc++'s internal __invariants()); static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_from_range.pass.cpp` | `ae75de83eac2` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_iter_iter.pass.cpp` | `c858cf3457f9` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()); static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_iter_iter_alloc.pass.cpp` | `20896f7a3a51` | fails to compile | [container.alloc.reqmts]: the allocator is the storage's, Boost's small_vector allocator of blocks, and takes none of the test's allocators of bool |
| `libcxx/test/std/containers/sequences/vector.bool/construct_size.pass.cpp` | `77edfa17212e` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()); static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_size_value.pass.cpp` | `a95b41f6af6a` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()); static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/construct_size_value_alloc.pass.cpp` | `239cc590980b` | fails to compile | [container.alloc.reqmts]: the allocator is the storage's, Boost's small_vector allocator of blocks, and takes none of the test's allocators of bool |
| `libcxx/test/std/containers/sequences/vector.bool/copy.pass.cpp` | `099b47ccca0a` | runs, adapted | LIBCPP_ASSERT(c.__invariants()); (libc++'s internal __invariants()); static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/copy_alloc.pass.cpp` | `85df1926257b` | fails to compile | [container.alloc.reqmts]: the allocator is the storage's, Boost's small_vector allocator of blocks, and takes none of the test's allocators of bool |
| `libcxx/test/std/containers/sequences/vector.bool/ctor_exceptions.pass.cpp` | `9ca34bf93742` | fails to compile | [container.alloc.reqmts]: the allocator is the storage's, Boost's small_vector allocator of blocks, and takes none of the test's allocators of bool |
| `libcxx/test/std/containers/sequences/vector.bool/default_noexcept.pass.cpp` | `9322089620ca` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/dtor_noexcept.pass.cpp` | `6b7ff6d79584` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/emplace.pass.cpp` | `da74c7e0c7d2` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/emplace_back.pass.cpp` | `2114e98de894` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/empty.pass.cpp` | `c02fbea895f1` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/empty.verify.cpp` | `1782f8452118` | verified |  |
| `libcxx/test/std/containers/sequences/vector.bool/enabled_hash.pass.cpp` | `f3922952e6c6` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/erase_iter.pass.cpp` | `1626d6e39a3b` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/erase_iter_iter.pass.cpp` | `4308b6117e67` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/find.pass.cpp` | `ce82dff5fad1` | runs, adapted | static_assert(tests()); (libc++'s word-wise find over its own __bit_iterator) |
| `libcxx/test/std/containers/sequences/vector.bool/flip.pass.cpp` | `9d448c597d57` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/get_allocator.pass.cpp` | `a2c1f841bc86` | fails to compile | [container.alloc.reqmts]: the allocator is the storage's, Boost's small_vector allocator of blocks, and takes none of the test's allocators of bool |
| `libcxx/test/std/containers/sequences/vector.bool/initializer_list.pass.cpp` | `3925ac3909fe` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/initializer_list_alloc.pass.cpp` | `a1a77b5186d1` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_initializer_list.pass.cpp` | `8eac48e5232b` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_iter_iter.pass.cpp` | `fa5e3a732705` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_size_value.pass.cpp` | `c1141d3da82b` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/insert_iter_value.pass.cpp` | `9c67396f68b1` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/insert_range.pass.cpp` | `cfc17f671495` | runs, adapted | assert(v == (std::vector{true, true, false})); (no == between a bit vector and std::vector<bool>); static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/iterator_concept_conformance.compile.pass.cpp` | `877d7324a1f2` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/iterators.pass.cpp` | `4b0f26352d9b` | runs, adapted | ASSERT_SAME_TYPE(ConstIterRefT, std::__bit_const_reference<std::vector<bool> >); (const_reference is the bit vector's own proxy) |
| `libcxx/test/std/containers/sequences/vector.bool/max_size.pass.cpp` | `54d60eacfd4e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/move.pass.cpp` | `2b5de716ce17` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/move_alloc.pass.cpp` | `c39401b2f483` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/move_assign_noexcept.pass.cpp` | `ff0e0c366b0a` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/move_noexcept.pass.cpp` | `a5e20790f775` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/op_equal_initializer_list.pass.cpp` | `13a3e3eb7f46` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/push_back.pass.cpp` | `11b111d47b14` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/range_concept_conformance.compile.pass.cpp` | `64bbf9b43b1b` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference.swap.deprecated.verify.cpp` | `1a45b9cbed91` | not run | REQUIRES: std-at-least-c++26 |
| `libcxx/test/std/containers/sequences/vector.bool/reference.swap.pass.cpp` | `e88c28c83278` | runs, adapted | ASSERT_NOEXCEPT(v.swap(r1, r2)); ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced); ASSERT_SAME_TYPE(void, decltype(v.swap(r1, r2))); ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced); v.swap(r1, r2); ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced); static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/assign_bool.pass.cpp` | `1345f2bbf123` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/assign_copy.pass.cpp` | `2147006250fc` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/builtin_address_of.pass.cpp` | `56223ce9e5be` | fails to compile | [vector.bool.pspc]: reference's operator& yields the iterator to its element, not a pointer to the proxy |
| `libcxx/test/std/containers/sequences/vector.bool/reference/ctor_copy.pass.cpp` | `3b5e218787b7` | runs, adapted | ref.flip(); ([vector.bool.pspc]/10: no reference::flip(); an element is negated by assignment); static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/ctor_no_default.compile.pass.cpp` | `6046838b48bc` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/reference/flip.pass.cpp` | `14c46e44ed31` | fails to compile | [vector.bool.pspc]/10: no reference::flip(); an element is negated by assignment |
| `libcxx/test/std/containers/sequences/vector.bool/reference/operator_bool.pass.cpp` | `4ef15a3c29e8` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/reference/triviality.compile.pass.cpp` | `84c3f15dab61` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/reserve.pass.cpp` | `a8eceb876f60` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/resize_size.pass.cpp` | `de77f47f77c1` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/resize_size_value.pass.cpp` | `64ec1aac4726` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/shrink_to_fit.pass.cpp` | `0728d15aaa56` | runs, adapted | unsigned bits_per_word = static_cast<unsigned>(sizeof(C::__storage_type) * CHAR_BIT); (libc++'s internal __storage_type, which is the bit vector's block_container_type::value_type); static_assert(tests()); (Boost's small_vector is not usable in a constant expression); LIBCPP_ASSERT(v.capacity() == 0); // libc++ honors the shrink_to_fit request as a QOI matter (an empty small vector holds its first 64 bits inside it, so shrink_to_fit leaves it at 64) |
| `libcxx/test/std/containers/sequences/vector.bool/size.pass.cpp` | `47bd59fb0f7f` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/small_allocator_size.pass.cpp` | `8d8e42571436` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/swap.pass.cpp` | `9f73f57ed3c4` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |
| `libcxx/test/std/containers/sequences/vector.bool/swap_noexcept.pass.cpp` | `5a653ac42f5d` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/types.compile.pass.cpp` | `ff4fd5751114` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.functions.format.pass.cpp` | `17dea9b8044b` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.functions.tests.h` | `c4f78270d64f` | not run | not a test source |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.functions.vformat.pass.cpp` | `2cc492786004` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/format.pass.cpp` | `816e848537be` | runs |  |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/parse.pass.cpp` | `1e8daf4e26c8` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/sequences/vector.bool/vector.bool.fmt/types.compile.pass.cpp` | `22eeadf5632f` | compiles |  |
| `libcxx/test/std/containers/sequences/vector.bool/vector_bool.pass.cpp` | `7dd9a484a116` | runs, adapted | static_assert(tests()); (Boost's small_vector is not usable in a constant expression) |

## libc++ against bit_set

- **Pinned:** [https://github.com/llvm/llvm-project](https://github.com/llvm/llvm-project) at `834f1f315ce1aa5b6614c2fbb46eebbad461ad1c`.
- **Mappings:** the suite's `test/std-test-suite/libcxx-*.toml` for the directories it takes, and `bit-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libcxx/test/std/containers/associative/set/allocator_mismatch.verify.cpp` | `652e404d93f1` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/clear.pass.cpp` | `e9a2cf34333e` | runs |  |
| `libcxx/test/std/containers/associative/set/contains.pass.cpp` | `a6630713d750` | runs |  |
| `libcxx/test/std/containers/associative/set/contains_transparent.pass.cpp` | `271504ac0917` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/count.pass.cpp` | `07c0059d6778` | runs |  |
| `libcxx/test/std/containers/associative/set/count_transparent.pass.cpp` | `03897cb0f290` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/emplace.pass.cpp` | `b54ea7ffe17d` | runs |  |
| `libcxx/test/std/containers/associative/set/emplace_hint.pass.cpp` | `0aa86035ee1f` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.pass.cpp` | `08aae315742a` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.verify.cpp` | `41e7e25fd205` | verified |  |
| `libcxx/test/std/containers/associative/set/equal_range.pass.cpp` | `ad2df020f54c` | runs |  |
| `libcxx/test/std/containers/associative/set/equal_range_transparent.pass.cpp` | `b078c7b88528` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/erase_iter.pass.cpp` | `0f497001ba14` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_iter_iter.pass.cpp` | `fe3d3174d944` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_key.pass.cpp` | `928d2f59223e` | runs |  |
| `libcxx/test/std/containers/associative/set/extract_iterator.pass.cpp` | `bb59697fe3ad` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/extract_key.pass.cpp` | `67ae38cbfe2a` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/find.pass.cpp` | `2a4334c0a0d1` | runs |  |
| `libcxx/test/std/containers/associative/set/gcc_workaround.compile.pass.cpp` | `634150905da9` | compiles |  |
| `libcxx/test/std/containers/associative/set/get_allocator.pass.cpp` | `0cae593bb1d6` | runs |  |
| `libcxx/test/std/containers/associative/set/incomplete_type.pass.cpp` | `041445cd9093` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_and_emplace_allocator_requirements.pass.cpp` | `c30872880534` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_cv.pass.cpp` | `212c11d5cf77` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_initializer_list.pass.cpp` | `4be3ab7b764b` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_cv.pass.cpp` | `eddd952a3a76` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_iter.pass.cpp` | `40778f5603ec` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_iter_rv.pass.cpp` | `e9a486c79674` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_node_type.pass.cpp` | `ea869b0d9cd3` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_node_type_hint.pass.cpp` | `9139824fbffc` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_range.pass.cpp` | `a07df5a7e525` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_rv.pass.cpp` | `068c5f5eefbf` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/iterator.pass.cpp` | `c4812533585e` | runs |  |
| `libcxx/test/std/containers/associative/set/iterator_concept_conformance.compile.pass.cpp` | `a2025a27b5c2` | compiles |  |
| `libcxx/test/std/containers/associative/set/lower_bound.pass.cpp` | `30fc9d06e6df` | runs |  |
| `libcxx/test/std/containers/associative/set/max_size.pass.cpp` | `6b89edd79149` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/merge.pass.cpp` | `81122693eb1f` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libcxx/test/std/containers/associative/set/range_concept_conformance.compile.pass.cpp` | `44fbd721985e` | compiles |  |
| `libcxx/test/std/containers/associative/set/set.cons/alloc.pass.cpp` | `c5bf9b822931` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/assign_initializer_list.pass.cpp` | `600f96975a26` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/compare.pass.cpp` | `3b88cdb982f0` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_alloc.pass.cpp` | `0fb8e52062f9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_copy_constructible.compile.fail.cpp` | `ef04ba8973f2` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy.pass.cpp` | `fc74129be691` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_alloc.pass.cpp` | `703bd12f3580` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.addressof.compile.pass.cpp` | `eb877d77df74` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.pass.cpp` | `8d1ed9a6563f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.pass.cpp` | `6f3da03b5eca` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.verify.cpp` | `1bf1b172533f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/default.pass.cpp` | `3da3d7b5e0fd` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/default_noexcept.pass.cpp` | `468c7879afb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/dtor_noexcept.pass.cpp` | `c35016b9e85e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/from_range.pass.cpp` | `77fc838e72c3` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list.pass.cpp` | `5f8a207c51e6` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare.pass.cpp` | `02834349d888` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare_alloc.pass.cpp` | `aedb85bc5df6` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter.pass.cpp` | `bbc78b567f88` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_alloc.pass.cpp` | `dbbbe761e759` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_comp.pass.cpp` | `291272266b6e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move.pass.cpp` | `d98237f4844f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_alloc.pass.cpp` | `f8460a5b9067` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign.pass.cpp` | `477a34f04d4a` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign_noexcept.compile.pass.cpp` | `3a2b32c868d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_noexcept.pass.cpp` | `2232b4c899dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.erasure/erase_if.pass.cpp` | `b98edb82e3d6` | runs, adapted | ASSERT_SAME_TYPE(typename S::size_type, decltype(std::erase_if(s, p))); (erase_if is xstd's, found by argument-dependent lookup); assert(expected_erased_count == std::erase_if(s, p)); (erase_if is xstd's, found by argument-dependent lookup) |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.pass.cpp` | `1959ed1e1d3b` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.verify.cpp` | `5a78a712cc54` | verified |  |
| `libcxx/test/std/containers/associative/set/set.nonmember/op_compare.pass.cpp` | `9923ee559dba` | runs |  |
| `libcxx/test/std/containers/associative/set/set.observers/comp.pass.cpp` | `bde93a44c366` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/member_swap.pass.cpp` | `de4da34e5df8` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/non_member_swap.pass.cpp` | `c154d9accb49` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/swap_noexcept.pass.cpp` | `97d1c5ddfe22` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/size.pass.cpp` | `def4d4c679c0` | runs |  |
| `libcxx/test/std/containers/associative/set/types.compile.pass.cpp` | `7d6d843182b3` | compiles, adapted | static_assert((std::is_same<C::key_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::key_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::allocator_type, std::allocator<int> >::value), ""); (allocator_type is the block container's allocator); static_assert((std::is_same<C::reference, int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::const_reference, const int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::pointer, int*>::value), ""); (pointer is the set's own proxy); static_assert((std::is_same<C::const_pointer, const int*>::value), ""); (pointer is the set's own proxy) |
| `libcxx/test/std/containers/associative/set/upper_bound.pass.cpp` | `c1d91e5b2be7` | runs |  |

## libc++ against bit_fixed_set

- **Pinned:** [https://github.com/llvm/llvm-project](https://github.com/llvm/llvm-project) at `834f1f315ce1aa5b6614c2fbb46eebbad461ad1c`.
- **Mappings:** the suite's `test/std-test-suite/libcxx-*.toml` for the directories it takes, and `bit-fixed-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libcxx/test/std/containers/associative/set/allocator_mismatch.verify.cpp` | `652e404d93f1` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/clear.pass.cpp` | `e9a2cf34333e` | runs |  |
| `libcxx/test/std/containers/associative/set/contains.pass.cpp` | `a6630713d750` | runs |  |
| `libcxx/test/std/containers/associative/set/contains_transparent.pass.cpp` | `271504ac0917` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/count.pass.cpp` | `07c0059d6778` | runs |  |
| `libcxx/test/std/containers/associative/set/count_transparent.pass.cpp` | `03897cb0f290` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/emplace.pass.cpp` | `b54ea7ffe17d` | runs |  |
| `libcxx/test/std/containers/associative/set/emplace_hint.pass.cpp` | `0aa86035ee1f` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.pass.cpp` | `08aae315742a` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.verify.cpp` | `41e7e25fd205` | verified |  |
| `libcxx/test/std/containers/associative/set/equal_range.pass.cpp` | `ad2df020f54c` | runs |  |
| `libcxx/test/std/containers/associative/set/equal_range_transparent.pass.cpp` | `b078c7b88528` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/erase_iter.pass.cpp` | `0f497001ba14` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_iter_iter.pass.cpp` | `fe3d3174d944` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_key.pass.cpp` | `928d2f59223e` | runs |  |
| `libcxx/test/std/containers/associative/set/extract_iterator.pass.cpp` | `bb59697fe3ad` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/extract_key.pass.cpp` | `67ae38cbfe2a` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/find.pass.cpp` | `2a4334c0a0d1` | runs |  |
| `libcxx/test/std/containers/associative/set/gcc_workaround.compile.pass.cpp` | `634150905da9` | compiles |  |
| `libcxx/test/std/containers/associative/set/get_allocator.pass.cpp` | `0cae593bb1d6` | fails to compile | [container.alloc.reqmts]: a fixed set allocates nothing, so it has no allocator to return |
| `libcxx/test/std/containers/associative/set/incomplete_type.pass.cpp` | `041445cd9093` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_and_emplace_allocator_requirements.pass.cpp` | `c30872880534` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_cv.pass.cpp` | `212c11d5cf77` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_initializer_list.pass.cpp` | `4be3ab7b764b` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_cv.pass.cpp` | `eddd952a3a76` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_iter.pass.cpp` | `40778f5603ec` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_iter_rv.pass.cpp` | `e9a486c79674` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_node_type.pass.cpp` | `ea869b0d9cd3` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_node_type_hint.pass.cpp` | `9139824fbffc` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_range.pass.cpp` | `a07df5a7e525` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_rv.pass.cpp` | `068c5f5eefbf` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/iterator.pass.cpp` | `c4812533585e` | runs |  |
| `libcxx/test/std/containers/associative/set/iterator_concept_conformance.compile.pass.cpp` | `a2025a27b5c2` | compiles |  |
| `libcxx/test/std/containers/associative/set/lower_bound.pass.cpp` | `30fc9d06e6df` | runs |  |
| `libcxx/test/std/containers/associative/set/max_size.pass.cpp` | `6b89edd79149` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/merge.pass.cpp` | `81122693eb1f` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libcxx/test/std/containers/associative/set/range_concept_conformance.compile.pass.cpp` | `44fbd721985e` | compiles |  |
| `libcxx/test/std/containers/associative/set/set.cons/alloc.pass.cpp` | `c5bf9b822931` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/assign_initializer_list.pass.cpp` | `600f96975a26` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/compare.pass.cpp` | `3b88cdb982f0` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_alloc.pass.cpp` | `0fb8e52062f9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_copy_constructible.compile.fail.cpp` | `ef04ba8973f2` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy.pass.cpp` | `fc74129be691` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_alloc.pass.cpp` | `703bd12f3580` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.addressof.compile.pass.cpp` | `eb877d77df74` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.pass.cpp` | `8d1ed9a6563f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.pass.cpp` | `6f3da03b5eca` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.verify.cpp` | `1bf1b172533f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/default.pass.cpp` | `3da3d7b5e0fd` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/default_noexcept.pass.cpp` | `468c7879afb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/dtor_noexcept.pass.cpp` | `c35016b9e85e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/from_range.pass.cpp` | `77fc838e72c3` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list.pass.cpp` | `5f8a207c51e6` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare.pass.cpp` | `02834349d888` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare_alloc.pass.cpp` | `aedb85bc5df6` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter.pass.cpp` | `bbc78b567f88` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_alloc.pass.cpp` | `dbbbe761e759` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_comp.pass.cpp` | `291272266b6e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move.pass.cpp` | `d98237f4844f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_alloc.pass.cpp` | `f8460a5b9067` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign.pass.cpp` | `477a34f04d4a` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign_noexcept.compile.pass.cpp` | `3a2b32c868d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_noexcept.pass.cpp` | `2232b4c899dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.erasure/erase_if.pass.cpp` | `b98edb82e3d6` | runs, adapted | ASSERT_SAME_TYPE(typename S::size_type, decltype(std::erase_if(s, p))); (erase_if is xstd's, found by argument-dependent lookup); assert(expected_erased_count == std::erase_if(s, p)); (erase_if is xstd's, found by argument-dependent lookup) |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.pass.cpp` | `1959ed1e1d3b` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.verify.cpp` | `5a78a712cc54` | verified |  |
| `libcxx/test/std/containers/associative/set/set.nonmember/op_compare.pass.cpp` | `9923ee559dba` | runs |  |
| `libcxx/test/std/containers/associative/set/set.observers/comp.pass.cpp` | `bde93a44c366` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/member_swap.pass.cpp` | `de4da34e5df8` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/non_member_swap.pass.cpp` | `c154d9accb49` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/swap_noexcept.pass.cpp` | `97d1c5ddfe22` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/size.pass.cpp` | `def4d4c679c0` | runs |  |
| `libcxx/test/std/containers/associative/set/types.compile.pass.cpp` | `7d6d843182b3` | compiles, adapted | static_assert((std::is_same<C::key_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::key_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::allocator_type, std::allocator<int> >::value), ""); (allocator_type is the block container's allocator); static_assert((std::is_same<C::reference, int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::const_reference, const int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::pointer, int*>::value), ""); (pointer is the set's own proxy); static_assert((std::is_same<C::const_pointer, const int*>::value), ""); (pointer is the set's own proxy) |
| `libcxx/test/std/containers/associative/set/upper_bound.pass.cpp` | `c1d91e5b2be7` | runs |  |

## libc++ against bit_inplace_set

- **Pinned:** [https://github.com/llvm/llvm-project](https://github.com/llvm/llvm-project) at `834f1f315ce1aa5b6614c2fbb46eebbad461ad1c`.
- **Mappings:** the suite's `test/std-test-suite/libcxx-*.toml` for the directories it takes, and `bit-inplace-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libcxx/test/std/containers/associative/set/allocator_mismatch.verify.cpp` | `652e404d93f1` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/clear.pass.cpp` | `e9a2cf34333e` | runs |  |
| `libcxx/test/std/containers/associative/set/contains.pass.cpp` | `a6630713d750` | runs |  |
| `libcxx/test/std/containers/associative/set/contains_transparent.pass.cpp` | `271504ac0917` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/count.pass.cpp` | `07c0059d6778` | runs |  |
| `libcxx/test/std/containers/associative/set/count_transparent.pass.cpp` | `03897cb0f290` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/emplace.pass.cpp` | `b54ea7ffe17d` | runs |  |
| `libcxx/test/std/containers/associative/set/emplace_hint.pass.cpp` | `0aa86035ee1f` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.pass.cpp` | `08aae315742a` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.verify.cpp` | `41e7e25fd205` | verified |  |
| `libcxx/test/std/containers/associative/set/equal_range.pass.cpp` | `ad2df020f54c` | runs |  |
| `libcxx/test/std/containers/associative/set/equal_range_transparent.pass.cpp` | `b078c7b88528` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/erase_iter.pass.cpp` | `0f497001ba14` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_iter_iter.pass.cpp` | `fe3d3174d944` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_key.pass.cpp` | `928d2f59223e` | runs |  |
| `libcxx/test/std/containers/associative/set/extract_iterator.pass.cpp` | `bb59697fe3ad` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/extract_key.pass.cpp` | `67ae38cbfe2a` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/find.pass.cpp` | `2a4334c0a0d1` | runs |  |
| `libcxx/test/std/containers/associative/set/gcc_workaround.compile.pass.cpp` | `634150905da9` | compiles |  |
| `libcxx/test/std/containers/associative/set/get_allocator.pass.cpp` | `0cae593bb1d6` | fails to compile | [container.alloc.reqmts]: an inplace set allocates nothing, so it has no allocator to return |
| `libcxx/test/std/containers/associative/set/incomplete_type.pass.cpp` | `041445cd9093` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_and_emplace_allocator_requirements.pass.cpp` | `c30872880534` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_cv.pass.cpp` | `212c11d5cf77` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_initializer_list.pass.cpp` | `4be3ab7b764b` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_cv.pass.cpp` | `eddd952a3a76` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_iter.pass.cpp` | `40778f5603ec` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_iter_rv.pass.cpp` | `e9a486c79674` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_node_type.pass.cpp` | `ea869b0d9cd3` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_node_type_hint.pass.cpp` | `9139824fbffc` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_range.pass.cpp` | `a07df5a7e525` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_rv.pass.cpp` | `068c5f5eefbf` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/iterator.pass.cpp` | `c4812533585e` | runs |  |
| `libcxx/test/std/containers/associative/set/iterator_concept_conformance.compile.pass.cpp` | `a2025a27b5c2` | compiles |  |
| `libcxx/test/std/containers/associative/set/lower_bound.pass.cpp` | `30fc9d06e6df` | runs |  |
| `libcxx/test/std/containers/associative/set/max_size.pass.cpp` | `6b89edd79149` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/merge.pass.cpp` | `81122693eb1f` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libcxx/test/std/containers/associative/set/range_concept_conformance.compile.pass.cpp` | `44fbd721985e` | compiles |  |
| `libcxx/test/std/containers/associative/set/set.cons/alloc.pass.cpp` | `c5bf9b822931` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/assign_initializer_list.pass.cpp` | `600f96975a26` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/compare.pass.cpp` | `3b88cdb982f0` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_alloc.pass.cpp` | `0fb8e52062f9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_copy_constructible.compile.fail.cpp` | `ef04ba8973f2` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy.pass.cpp` | `fc74129be691` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_alloc.pass.cpp` | `703bd12f3580` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.addressof.compile.pass.cpp` | `eb877d77df74` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.pass.cpp` | `8d1ed9a6563f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.pass.cpp` | `6f3da03b5eca` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.verify.cpp` | `1bf1b172533f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/default.pass.cpp` | `3da3d7b5e0fd` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/default_noexcept.pass.cpp` | `468c7879afb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/dtor_noexcept.pass.cpp` | `c35016b9e85e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/from_range.pass.cpp` | `77fc838e72c3` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list.pass.cpp` | `5f8a207c51e6` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare.pass.cpp` | `02834349d888` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare_alloc.pass.cpp` | `aedb85bc5df6` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter.pass.cpp` | `bbc78b567f88` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_alloc.pass.cpp` | `dbbbe761e759` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_comp.pass.cpp` | `291272266b6e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move.pass.cpp` | `d98237f4844f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_alloc.pass.cpp` | `f8460a5b9067` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign.pass.cpp` | `477a34f04d4a` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign_noexcept.compile.pass.cpp` | `3a2b32c868d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_noexcept.pass.cpp` | `2232b4c899dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.erasure/erase_if.pass.cpp` | `b98edb82e3d6` | runs, adapted | ASSERT_SAME_TYPE(typename S::size_type, decltype(std::erase_if(s, p))); (erase_if is xstd's, found by argument-dependent lookup); assert(expected_erased_count == std::erase_if(s, p)); (erase_if is xstd's, found by argument-dependent lookup) |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.pass.cpp` | `1959ed1e1d3b` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.verify.cpp` | `5a78a712cc54` | verified |  |
| `libcxx/test/std/containers/associative/set/set.nonmember/op_compare.pass.cpp` | `9923ee559dba` | runs |  |
| `libcxx/test/std/containers/associative/set/set.observers/comp.pass.cpp` | `bde93a44c366` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/member_swap.pass.cpp` | `de4da34e5df8` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/non_member_swap.pass.cpp` | `c154d9accb49` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/swap_noexcept.pass.cpp` | `97d1c5ddfe22` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/size.pass.cpp` | `def4d4c679c0` | runs |  |
| `libcxx/test/std/containers/associative/set/types.compile.pass.cpp` | `7d6d843182b3` | compiles, adapted | static_assert((std::is_same<C::key_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::key_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::allocator_type, std::allocator<int> >::value), ""); (allocator_type is the block container's allocator); static_assert((std::is_same<C::reference, int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::const_reference, const int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::pointer, int*>::value), ""); (pointer is the set's own proxy); static_assert((std::is_same<C::const_pointer, const int*>::value), ""); (pointer is the set's own proxy) |
| `libcxx/test/std/containers/associative/set/upper_bound.pass.cpp` | `c1d91e5b2be7` | runs |  |

## libc++ against bit_small_set

- **Pinned:** [https://github.com/llvm/llvm-project](https://github.com/llvm/llvm-project) at `834f1f315ce1aa5b6614c2fbb46eebbad461ad1c`.
- **Mappings:** the suite's `test/std-test-suite/libcxx-*.toml` for the directories it takes, and `bit-small-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libcxx/test/std/containers/associative/set/allocator_mismatch.verify.cpp` | `652e404d93f1` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/clear.pass.cpp` | `e9a2cf34333e` | runs |  |
| `libcxx/test/std/containers/associative/set/contains.pass.cpp` | `a6630713d750` | runs |  |
| `libcxx/test/std/containers/associative/set/contains_transparent.pass.cpp` | `271504ac0917` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/count.pass.cpp` | `07c0059d6778` | runs |  |
| `libcxx/test/std/containers/associative/set/count_transparent.pass.cpp` | `03897cb0f290` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/emplace.pass.cpp` | `b54ea7ffe17d` | runs |  |
| `libcxx/test/std/containers/associative/set/emplace_hint.pass.cpp` | `0aa86035ee1f` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.pass.cpp` | `08aae315742a` | runs |  |
| `libcxx/test/std/containers/associative/set/empty.verify.cpp` | `41e7e25fd205` | verified |  |
| `libcxx/test/std/containers/associative/set/equal_range.pass.cpp` | `ad2df020f54c` | runs |  |
| `libcxx/test/std/containers/associative/set/equal_range_transparent.pass.cpp` | `b078c7b88528` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/erase_iter.pass.cpp` | `0f497001ba14` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_iter_iter.pass.cpp` | `fe3d3174d944` | runs |  |
| `libcxx/test/std/containers/associative/set/erase_key.pass.cpp` | `928d2f59223e` | runs |  |
| `libcxx/test/std/containers/associative/set/extract_iterator.pass.cpp` | `bb59697fe3ad` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/extract_key.pass.cpp` | `67ae38cbfe2a` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/find.pass.cpp` | `2a4334c0a0d1` | runs |  |
| `libcxx/test/std/containers/associative/set/gcc_workaround.compile.pass.cpp` | `634150905da9` | compiles |  |
| `libcxx/test/std/containers/associative/set/get_allocator.pass.cpp` | `0cae593bb1d6` | fails to compile | [container.alloc.reqmts]: the set's allocator is its storage's, Boost's small_vector allocator of blocks, not std::allocator<int> |
| `libcxx/test/std/containers/associative/set/incomplete_type.pass.cpp` | `041445cd9093` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_and_emplace_allocator_requirements.pass.cpp` | `c30872880534` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_cv.pass.cpp` | `212c11d5cf77` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_initializer_list.pass.cpp` | `4be3ab7b764b` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_cv.pass.cpp` | `eddd952a3a76` | runs |  |
| `libcxx/test/std/containers/associative/set/insert_iter_iter.pass.cpp` | `40778f5603ec` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_iter_rv.pass.cpp` | `e9a486c79674` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_node_type.pass.cpp` | `ea869b0d9cd3` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_node_type_hint.pass.cpp` | `9139824fbffc` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or insert |
| `libcxx/test/std/containers/associative/set/insert_range.pass.cpp` | `a07df5a7e525` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/insert_rv.pass.cpp` | `068c5f5eefbf` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/iterator.pass.cpp` | `c4812533585e` | runs |  |
| `libcxx/test/std/containers/associative/set/iterator_concept_conformance.compile.pass.cpp` | `a2025a27b5c2` | compiles |  |
| `libcxx/test/std/containers/associative/set/lower_bound.pass.cpp` | `30fc9d06e6df` | runs |  |
| `libcxx/test/std/containers/associative/set/max_size.pass.cpp` | `6b89edd79149` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/merge.pass.cpp` | `81122693eb1f` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libcxx/test/std/containers/associative/set/range_concept_conformance.compile.pass.cpp` | `44fbd721985e` | compiles |  |
| `libcxx/test/std/containers/associative/set/set.cons/alloc.pass.cpp` | `c5bf9b822931` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/assign_initializer_list.pass.cpp` | `600f96975a26` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/compare.pass.cpp` | `3b88cdb982f0` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_alloc.pass.cpp` | `0fb8e52062f9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/compare_copy_constructible.compile.fail.cpp` | `ef04ba8973f2` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy.pass.cpp` | `fc74129be691` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_alloc.pass.cpp` | `703bd12f3580` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.addressof.compile.pass.cpp` | `eb877d77df74` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/copy_assign.pass.cpp` | `8d1ed9a6563f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.pass.cpp` | `6f3da03b5eca` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libcxx/test/std/containers/associative/set/set.cons/deduct.verify.cpp` | `1bf1b172533f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/default.pass.cpp` | `3da3d7b5e0fd` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/default_noexcept.pass.cpp` | `468c7879afb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/dtor_noexcept.pass.cpp` | `c35016b9e85e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/from_range.pass.cpp` | `77fc838e72c3` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list.pass.cpp` | `5f8a207c51e6` | runs |  |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare.pass.cpp` | `02834349d888` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/initializer_list_compare_alloc.pass.cpp` | `aedb85bc5df6` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter.pass.cpp` | `bbc78b567f88` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_alloc.pass.cpp` | `dbbbe761e759` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/iter_iter_comp.pass.cpp` | `291272266b6e` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move.pass.cpp` | `d98237f4844f` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_alloc.pass.cpp` | `f8460a5b9067` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign.pass.cpp` | `477a34f04d4a` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_assign_noexcept.compile.pass.cpp` | `3a2b32c868d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.cons/move_noexcept.pass.cpp` | `2232b4c899dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.erasure/erase_if.pass.cpp` | `b98edb82e3d6` | runs, adapted | ASSERT_SAME_TYPE(typename S::size_type, decltype(std::erase_if(s, p))); (erase_if is xstd's, found by argument-dependent lookup); assert(expected_erased_count == std::erase_if(s, p)); (erase_if is xstd's, found by argument-dependent lookup) |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.pass.cpp` | `1959ed1e1d3b` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/set.nonmember/compare.three_way.verify.cpp` | `5a78a712cc54` | verified |  |
| `libcxx/test/std/containers/associative/set/set.nonmember/op_compare.pass.cpp` | `9923ee559dba` | runs |  |
| `libcxx/test/std/containers/associative/set/set.observers/comp.pass.cpp` | `bde93a44c366` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/member_swap.pass.cpp` | `de4da34e5df8` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/non_member_swap.pass.cpp` | `c154d9accb49` | runs |  |
| `libcxx/test/std/containers/associative/set/set.special/swap_noexcept.pass.cpp` | `97d1c5ddfe22` | not run | no rewrite reaches it, so it tests the standard library |
| `libcxx/test/std/containers/associative/set/size.pass.cpp` | `def4d4c679c0` | runs |  |
| `libcxx/test/std/containers/associative/set/types.compile.pass.cpp` | `7d6d843182b3` | compiles, adapted | static_assert((std::is_same<C::key_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_type, int>::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::key_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::value_compare, std::less<int> >::value), ""); (the key the rewrite reads std::set<int> as, std::size_t); static_assert((std::is_same<C::allocator_type, std::allocator<int> >::value), ""); (allocator_type is the block container's allocator); static_assert((std::is_same<C::reference, int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::const_reference, const int&>::value), ""); (reference is the set's own proxy); static_assert((std::is_same<C::pointer, int*>::value), ""); (pointer is the set's own proxy); static_assert((std::is_same<C::const_pointer, const int*>::value), ""); (pointer is the set's own proxy) |
| `libcxx/test/std/containers/associative/set/upper_bound.pass.cpp` | `c1d91e5b2be7` | runs |  |

## libstdc++ against bit_vector

- **Pinned:** [https://github.com/gcc-mirror/gcc](https://github.com/gcc-mirror/gcc) at `8d5ffdd47e35f8354d0ac3f883b555ba51bf8a6a`.
- **Mappings:** the suite's `test/std-test-suite/libstdcxx-*.toml` for the directories it takes, and `bit-vector.toml` for the type.
- **Not selected:** 1128 files that do not match `vector<bool>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libstdc++-v3/testsuite/20_util/hash/84998.cc` | `7f875900bce9` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/1.cc` | `e47833a4e700` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/110807.cc` | `be1300b70a53` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/115098.cc` | `269eaf59548f` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/21244.cc` | `54077e790fd7` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/23632.cc` | `6d011234cfe1` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/6886.cc` | `cd5c3fc085fa` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/72847.cc` | `fd51b2f51011` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/80893.cc` | `e7f4a0b2d20b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/82558.cc` | `32e0de260563` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/115854.cc` | `ae988fb519cc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/copy.cc` | `433408df0162` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/copy_assign.cc` | `1bdf160331ce` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/default_init.cc` | `e3eefabcaaaa` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/ext_ptr.cc` | `c22c62fcda54` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/minimal.cc` | `4e19617be44d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/move.cc` | `08272d329350` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/move_assign.cc` | `210e1799df17` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/noexcept.cc` | `95fb8bad9878` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/swap.cc` | `064daf6bc56f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/1.cc` | `0f6e7d0d749c` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/110498.cc` | `3e25b1ea157f` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/114758.cc` | `3e53f4132b5f` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/29134.cc` | `2efccc47ee46` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/constexpr.cc` | `f379b0056969` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/shrink_to_fit.cc` | `2abacbbcaff7` | runs, adapted | VERIFY( vb.capacity() < old_capacity ); ([vector.capacity] makes shrink_to_fit a non-binding request; the blocks' own vector may keep the room its allocator rounded up to); VERIFY( vb.size() == vb.capacity() ); ([vector.capacity] makes shrink_to_fit a non-binding request; the blocks' own vector may keep the room its allocator rounded up to) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/clear_allocator.cc` | `bb108788064d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cmp_c++20.cc` | `faf96611c3e0` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/1.cc` | `ca036fccaa25` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/2.cc` | `49e09d111123` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/87809.cc` | `f85fbc2b1a8f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/constexpr.cc` | `851108289086` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/from_range.cc` | `a19f8d1683d2` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/lwg3778.cc` | `bb08ee37faf0` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/noexcept_move_construct.cc` | `8ef444905729` | compiles, adapted | static_assert( std::is_nothrow_constructible<vbtype, ([vector.overview] declares the move constructor with an allocator without noexcept, which libstdc++ adds as an extension) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/1.cc` | `411c76dc9f86` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/constexpr.cc` | `a5004d73da49` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/range_proxy.cc` | `4df841b61dca` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/ref_swap.cc` | `9e47dee822ea` | runs, adapted | std::vector<bool>::swap(v[0], v[1]); // { dg-warning "deprecated" "::swap" { target { c++26 && { ! debug_mode } } } } ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/emplace.cc` | `ddbe7dccf46a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/emplace_cxx17_return.cc` | `901f55b22f07` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/emplace_rvalue.cc` | `ec86a3c0fdab` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/format.cc` | `c3c1de2d8a22` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/hash/1.cc` | `77059d0e8beb` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/iterator_c++20.cc` | `f1ba455837b0` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/assign/1.cc` | `7cb2b72d9bbb` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/assign/assign_range.cc` | `e35c7a9ae21a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/assign/constexpr.cc` | `5097184503d9` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/constexpr.cc` | `748b4a39e0bd` | compiles, adapted | v.flip(); ([vector.bool.pspc]/12: no flip(); the negation of every element is written element by element); v[2].flip(); ([vector.bool.pspc]/10: no reference::flip(); an element is negated by assignment); auto n = std::erase(e, false); ([vector.erasure]'s erase is std's for std::vector; a bit vector's is xstd's, found by argument-dependent lookup); n = std::erase_if(e, [](std::vector<bool>::reference val) { return !val; }); ([vector.erasure]'s erase_if is std's for std::vector; a bit vector's is xstd's, found by argument-dependent lookup) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/erase/1.cc` | `036aed29f640` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/erase/54577.cc` | `1196fd159942` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/1.cc` | `b2bf5e15f1b6` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/104559.cc` | `e8d165705405` | not run | dg-require-normal-mode |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/31370.cc` | `143f883ef72b` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/append_range.cc` | `83d5ad606016` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/const_iterator.cc` | `9bdc596f0575` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/insert_range.cc` | `1fcff64e1bb3` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/swap/1.cc` | `7cadc065703e` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/swap/2.cc` | `94a92546e678` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/swap/constexpr.cc` | `bb3761002509` | compiles, adapted | std::vector<bool>::swap(v1[0], v1[1]); // { dg-warning "deprecated" "::swap" { target { c++26 && { ! debug_mode } } } } ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/prX.cc` | `25f594d45194` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/requirements/citerators.cc` | `0852cdd15aa2` | fails to compile | none of the bit vector's: libstdc++'s __gnu_test::citerator reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/vector/bool/requirements/dr438/constructor.cc` | `8f0b3ccf476e` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/swap.cc` | `ba2dcf872a6e` | runs |  |
| `libstdc++-v3/testsuite/24_iterators/const_iterator/1.cc` | `18a86a14ca45` | runs, adapted | test01<std::vector<bool>::const_iterator, true>(); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); test02<std::vector<bool>, false, true>(); (const_reference is the bit vector's own proxy, so const_iterator_t is basic_const_iterator<const_iterator>, neither iterator_t<const R> nor basic_const_iterator<iterator>); test02<const std::vector<bool>, true>(); (const_reference is the bit vector's own proxy, so a const bit vector is no constant_range) |
| `libstdc++-v3/testsuite/24_iterators/contiguous/concept.cc` | `8bd706fdf9c3` | compiles |  |
| `libstdc++-v3/testsuite/24_iterators/move_iterator/dr2106.cc` | `ac3f4af6161d` | compiles, adapted | static_assert(std::is_same<MIt::reference, Ref>::value,""); (iter_move answers the bool, so a move_iterator's reference is bool rather than the proxy); static_assert(std::is_same<MCIt::reference, CRef>::value,""); (iter_move answers the bool, so a move_iterator's reference is bool rather than the proxy) |
| `libstdc++-v3/testsuite/25_algorithms/adjacent_find/vectorbool.cc` | `1e5cd9e9290e` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/fill/bvector/1.cc` | `1c6213c61a82` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/find/vectorbool.cc` | `aef4d404cf0e` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/find_end/vectorbool.cc` | `e5e62a258a0a` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/find_first_of/vectorbool.cc` | `6630e1ebd406` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/find_if/vectorbool.cc` | `aef4d404cf0e` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/find_if_not/vectorbool.cc` | `897fa56d19e6` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/heap/vectorbool.cc` | `c89445d436c4` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/is_permutation/vectorbool.cc` | `7c1cea8f0362` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/iter_swap/20577.cc` | `78cf1c1bc98a` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/sort/vectorbool.cc` | `9ed44d3b7e9e` | runs |  |
| `libstdc++-v3/testsuite/25_algorithms/stable_sort/3.cc` | `f49f600bb266` | runs |  |
| `libstdc++-v3/testsuite/std/ranges/adaptors/chunk_by/1.cc` | `e3dc711cf4a3` | runs |  |

## libstdc++ against bit_small_vector

- **Pinned:** [https://github.com/gcc-mirror/gcc](https://github.com/gcc-mirror/gcc) at `8d5ffdd47e35f8354d0ac3f883b555ba51bf8a6a`.
- **Mappings:** the suite's `test/std-test-suite/libstdcxx-*.toml` for the directories it takes, and `bit-small-vector.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libstdc++-v3/testsuite/23_containers/vector/bool/1.cc` | `e47833a4e700` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/110807.cc` | `be1300b70a53` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/115098.cc` | `269eaf59548f` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/21244.cc` | `54077e790fd7` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/23632.cc` | `6d011234cfe1` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/6886.cc` | `cd5c3fc085fa` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/72847.cc` | `fd51b2f51011` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/80893.cc` | `e7f4a0b2d20b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/82558.cc` | `32e0de260563` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/115854.cc` | `ae988fb519cc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/copy.cc` | `433408df0162` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/copy_assign.cc` | `1bdf160331ce` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/default_init.cc` | `e3eefabcaaaa` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/ext_ptr.cc` | `c22c62fcda54` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/minimal.cc` | `4e19617be44d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/move.cc` | `08272d329350` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/move_assign.cc` | `210e1799df17` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/noexcept.cc` | `95fb8bad9878` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/allocator/swap.cc` | `064daf6bc56f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/1.cc` | `0f6e7d0d749c` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/110498.cc` | `3e25b1ea157f` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/114758.cc` | `3e53f4132b5f` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/29134.cc` | `2efccc47ee46` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/constexpr.cc` | `f379b0056969` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/capacity/shrink_to_fit.cc` | `2abacbbcaff7` | runs, adapted | VERIFY( vb.capacity() < old_capacity ); ([vector.capacity] makes shrink_to_fit a non-binding request; the blocks' own vector may keep the room its allocator rounded up to); VERIFY( vb.size() == vb.capacity() ); ([vector.capacity] makes shrink_to_fit a non-binding request; the blocks' own vector may keep the room its allocator rounded up to) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/clear_allocator.cc` | `bb108788064d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cmp_c++20.cc` | `faf96611c3e0` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/1.cc` | `ca036fccaa25` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/2.cc` | `49e09d111123` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/87809.cc` | `f85fbc2b1a8f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/constexpr.cc` | `851108289086` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/from_range.cc` | `a19f8d1683d2` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/lwg3778.cc` | `bb08ee37faf0` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/cons/noexcept_move_construct.cc` | `8ef444905729` | compiles, adapted | static_assert( std::is_nothrow_constructible<vbtype, ([vector.overview] declares the move constructor with an allocator without noexcept, which libstdc++ adds as an extension) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/1.cc` | `411c76dc9f86` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/constexpr.cc` | `a5004d73da49` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/range_proxy.cc` | `4df841b61dca` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/element_access/ref_swap.cc` | `9e47dee822ea` | runs, adapted | std::vector<bool>::swap(v[0], v[1]); // { dg-warning "deprecated" "::swap" { target { c++26 && { ! debug_mode } } } } ([vector.bool.pspc]/11 swaps two references through a hidden friend of reference (P3612R1); the test calls the static member it replaced) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/emplace.cc` | `ddbe7dccf46a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/emplace_cxx17_return.cc` | `901f55b22f07` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/emplace_rvalue.cc` | `ec86a3c0fdab` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/format.cc` | `c3c1de2d8a22` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/hash/1.cc` | `77059d0e8beb` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/iterator_c++20.cc` | `f1ba455837b0` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/assign/1.cc` | `7cb2b72d9bbb` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/assign/assign_range.cc` | `e35c7a9ae21a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/assign/constexpr.cc` | `5097184503d9` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/constexpr.cc` | `748b4a39e0bd` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/erase/1.cc` | `036aed29f640` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/erase/54577.cc` | `1196fd159942` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/1.cc` | `b2bf5e15f1b6` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/104559.cc` | `e8d165705405` | not run | dg-require-normal-mode |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/31370.cc` | `143f883ef72b` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/append_range.cc` | `83d5ad606016` | runs, adapted | static_assert( test_constexpr() ); (Boost's small_vector is not usable in a constant expression) |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/const_iterator.cc` | `9bdc596f0575` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/insert/insert_range.cc` | `1fcff64e1bb3` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/swap/1.cc` | `7cadc065703e` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/swap/2.cc` | `94a92546e678` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/modifiers/swap/constexpr.cc` | `bb3761002509` | fails to compile | [containers]: Boost's small_vector is not usable in a constant expression, so neither is a bit vector over it |
| `libstdc++-v3/testsuite/23_containers/vector/bool/prX.cc` | `25f594d45194` | runs |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/requirements/citerators.cc` | `0852cdd15aa2` | fails to compile | none of the bit vector's: libstdc++'s __gnu_test::citerator reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/vector/bool/requirements/dr438/constructor.cc` | `8f0b3ccf476e` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/vector/bool/swap.cc` | `ba2dcf872a6e` | runs |  |

## libstdc++ against bit_set

- **Pinned:** [https://github.com/gcc-mirror/gcc](https://github.com/gcc-mirror/gcc) at `8d5ffdd47e35f8354d0ac3f883b555ba51bf8a6a`.
- **Mappings:** the suite's `test/std-test-suite/libstdcxx-*.toml` for the directories it takes, and `bit-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libstdc++-v3/testsuite/23_containers/set/14340.cc` | `e77457285068` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/18604.cc` | `4b3589887d84` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/23781_neg.cc` | `06b5a5c98496` | rejected |  |
| `libstdc++-v3/testsuite/23_containers/set/48101-2_neg.cc` | `becabc2fdfef` | not run | dg-add-options strict_std, which this adapter does not interpret |
| `libstdc++-v3/testsuite/23_containers/set/48101-3_neg.cc` | `d748ba4cced5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/48101_neg.cc` | `e3f4d87df607` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/58764.cc` | `d776dd2e8455` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/85965.cc` | `8030898f32b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/92124.cc` | `9263ac840c40` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/103501.cc` | `af062909f7f8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/71964.cc` | `be9f325e5be8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy.cc` | `a2af03faa085` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy_assign.cc` | `50e7a5760fb5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/default_init.cc` | `6a9c3dd714d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/ext_ptr.cc` | `ac3be6c483d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/init-list.cc` | `c7a013d719c2` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/minimal.cc` | `73777de4e13b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move.cc` | `3ccc1920f4b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_assign.cc` | `2327a7153daf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_cons.cc` | `6111df0decba` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/noexcept.cc` | `c62d7e97f887` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/swap.cc` | `42daefed6fd9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/capacity/29134.cc` | `69acf66f1460` | runs, adapted | VERIFY( s.max_size() == __gnu_test::max_size(a) ); (max_size(), which [container.reqmts] leaves to the implementation, is libstdc++'s tree node count here) |
| `libstdc++-v3/testsuite/23_containers/set/check_construct_destroy.cc` | `73d3adb2b27f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/61023.cc` | `e5f3315f40a5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/deduction.cc` | `31f823d5b496` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libstdc++-v3/testsuite/23_containers/set/cons/from_range.cc` | `57bb29a65a69` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/moveable.cc` | `d3bc4cc1739f` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_default_construct.cc` | `fb9835b02df9` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_move_construct.cc` | `3d7bcb8f456a` | compiles, adapted | static_assert( std::is_nothrow_constructible<stype, ([set.overview] declares the move constructor with an allocator without noexcept, which libstdc++ adds as an extension) |
| `libstdc++-v3/testsuite/23_containers/set/cons/self_move.cc` | `7d3b8b6f122a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/debug/114316.cc` | `38a5d4b4c86f` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/60499.cc` | `dca9942d31eb` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/90102.cc` | `3045a9dd362b` | fails to compile | none of the set's: a test of libstdc++'s debug-mode std::__debug::set |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct1_neg.cc` | `979b222a52d5` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct2_neg.cc` | `c62a5db987e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct3_neg.cc` | `83fc0b0384ea` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct4_neg.cc` | `8c3dd9db69bb` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct5_neg.cc` | `490d9cc499df` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/erase_if.cc` | `224829793c95` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert1_neg.cc` | `eee46736ccb9` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert2_neg.cc` | `9851ecdf65e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert3_neg.cc` | `02009dd20eaa` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert4_neg.cc` | `2c9731601a6c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/1.cc` | `ef173f6e5e69` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/2.cc` | `8553f7614b71` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/erase_if.cc` | `fbc11301a866` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_assign_neg.cc` | `dd47b112c2cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_neg.cc` | `811b2c91edec` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/erasure.cc` | `83e1869408fb` | runs, adapted | auto num = std::erase_if(s, is_odd); (erase_if is xstd's, found by argument-dependent lookup); std::erase_if(s, pred); (erase_if is xstd's, found by argument-dependent lookup) |
| `libstdc++-v3/testsuite/23_containers/set/init-list.cc` | `9677de2b2cc3` | runs, adapted | __gnu_test::set_memory_limits(); (none of the set's: the memory limit is set by libstdc++'s test support library, which no consumer links) |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/114401.cc` | `f52e0a46d3c9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/16728.cc` | `49ba19a2da8f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/17948.cc` | `c3a1415ec079` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/dr130.cc` | `8afa044fa002` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/1.cc` | `a35d4e68de02` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/92878_92947.cc` | `9352ab2e87bf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/51142.cc` | `7a9e59406f7b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/abi_tag.cc` | `c96a24fd522b` | not run | dg-require-normal-mode |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/dr130-linkage-check.cc` | `38a89e2a77b1` | not run | dg-require-effective-target ia32 |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/extract.cc` | `c256a2ae0d8e` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/erase.cc` | `5985ea2148ad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/insert.cc` | `92ca0e520eb4` | not run | dg-do run { target c++26 } |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/1.cc` | `4882db529509` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/2.cc` | `2d84bffcb766` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/3.cc` | `d4462dba263c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/87194.cc` | `260f068d5440` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/insert_range.cc` | `d627bab8eb3f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/merge.cc` | `caea2ffa78c5` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/node_swap.cc` | `54c1cd768c1d` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/1.cc` | `10a55492c2b0` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/2.cc` | `4e23a8147750` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/3.cc` | `302fe43d5a3d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/adl.cc` | `945cabfbddb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/move_comparison.cc` | `dfd2c063d24b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/1.cc` | `21838239761b` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/2.cc` | `089da3a5f1bf` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/contains.cc` | `02d0c42a41ec` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/count.cc` | `6b86356ae1b6` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/equal_range_adl.cc` | `91eae0255523` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/hetero/equal_range.cc` | `e71268f225a6` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/1_neg.cc` | `78a254b672dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/cmp_c++20.cc` | `10e40259249a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs.cc` | `902a23667752` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs_debug.cc` | `15e3b2753f78` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/range_access.cc` | `153f24101b5a` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/citerators.cc` | `b4db4e98e6b9` | fails to compile | none of the set's: libstdc++'s __gnu_test::citerator reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/basic.cc` | `fd85f1d446a7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/generation_prohibited.cc` | `fb900364074a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/propagation_consistent.cc` | `5880406b7aad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/1.cc` | `dd92bf0fde4c` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/2.cc` | `21bf1aa5e6cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/3.cc` | `cddd5dd8f8aa` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/4.cc` | `e678f578456b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/5.cc` | `e5b8d996e71f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr.cc` | `01619de7cecc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr_ignored.cc` | `8c9492ccfc61` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/partial_specialization/1.cc` | `65b5c13f4f0a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/typedefs.cc` | `664c256331ae` | fails to compile | none of the set's: libstdc++'s __gnu_test::types reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/version.cc` | `55ad5d0e4e12` | not run | dg-do preprocess, which builds no test |

## libstdc++ against bit_fixed_set

- **Pinned:** [https://github.com/gcc-mirror/gcc](https://github.com/gcc-mirror/gcc) at `8d5ffdd47e35f8354d0ac3f883b555ba51bf8a6a`.
- **Mappings:** the suite's `test/std-test-suite/libstdcxx-*.toml` for the directories it takes, and `bit-fixed-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libstdc++-v3/testsuite/23_containers/set/14340.cc` | `e77457285068` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/18604.cc` | `4b3589887d84` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/23781_neg.cc` | `06b5a5c98496` | rejected |  |
| `libstdc++-v3/testsuite/23_containers/set/48101-2_neg.cc` | `becabc2fdfef` | not run | dg-add-options strict_std, which this adapter does not interpret |
| `libstdc++-v3/testsuite/23_containers/set/48101-3_neg.cc` | `d748ba4cced5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/48101_neg.cc` | `e3f4d87df607` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/58764.cc` | `d776dd2e8455` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/85965.cc` | `8030898f32b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/92124.cc` | `9263ac840c40` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/103501.cc` | `af062909f7f8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/71964.cc` | `be9f325e5be8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy.cc` | `a2af03faa085` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy_assign.cc` | `50e7a5760fb5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/default_init.cc` | `6a9c3dd714d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/ext_ptr.cc` | `ac3be6c483d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/init-list.cc` | `c7a013d719c2` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/minimal.cc` | `73777de4e13b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move.cc` | `3ccc1920f4b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_assign.cc` | `2327a7153daf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_cons.cc` | `6111df0decba` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/noexcept.cc` | `c62d7e97f887` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/swap.cc` | `42daefed6fd9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/capacity/29134.cc` | `69acf66f1460` | runs, adapted | VERIFY( s.max_size() == __gnu_test::max_size(a) ); (max_size(), which [container.reqmts] leaves to the implementation, is libstdc++'s tree node count here) |
| `libstdc++-v3/testsuite/23_containers/set/check_construct_destroy.cc` | `73d3adb2b27f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/61023.cc` | `e5f3315f40a5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/deduction.cc` | `31f823d5b496` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libstdc++-v3/testsuite/23_containers/set/cons/from_range.cc` | `57bb29a65a69` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/moveable.cc` | `d3bc4cc1739f` | runs, adapted | VERIFY( b.find(2) == b.end()); ([container.reqmts] leaves a moved-from container's value unspecified: libstdc++'s nodes leave it empty, and a fixed set's array of blocks moves by copying) |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_default_construct.cc` | `fb9835b02df9` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_move_construct.cc` | `3d7bcb8f456a` | fails to compile | [container.alloc.reqmts]: a fixed set allocates nothing, so it has no allocator_type to move with |
| `libstdc++-v3/testsuite/23_containers/set/cons/self_move.cc` | `7d3b8b6f122a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/debug/114316.cc` | `38a5d4b4c86f` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/60499.cc` | `dca9942d31eb` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/90102.cc` | `3045a9dd362b` | fails to compile | none of the set's: a test of libstdc++'s debug-mode std::__debug::set |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct1_neg.cc` | `979b222a52d5` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct2_neg.cc` | `c62a5db987e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct3_neg.cc` | `83fc0b0384ea` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct4_neg.cc` | `8c3dd9db69bb` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct5_neg.cc` | `490d9cc499df` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/erase_if.cc` | `224829793c95` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert1_neg.cc` | `eee46736ccb9` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert2_neg.cc` | `9851ecdf65e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert3_neg.cc` | `02009dd20eaa` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert4_neg.cc` | `2c9731601a6c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/1.cc` | `ef173f6e5e69` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/2.cc` | `8553f7614b71` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/erase_if.cc` | `fbc11301a866` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_assign_neg.cc` | `dd47b112c2cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_neg.cc` | `811b2c91edec` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/erasure.cc` | `83e1869408fb` | runs, adapted | auto num = std::erase_if(s, is_odd); (erase_if is xstd's, found by argument-dependent lookup); std::erase_if(s, pred); (erase_if is xstd's, found by argument-dependent lookup) |
| `libstdc++-v3/testsuite/23_containers/set/init-list.cc` | `9677de2b2cc3` | runs, adapted | __gnu_test::set_memory_limits(); (none of the set's: the memory limit is set by libstdc++'s test support library, which no consumer links) |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/114401.cc` | `f52e0a46d3c9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/16728.cc` | `49ba19a2da8f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/17948.cc` | `c3a1415ec079` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/dr130.cc` | `8afa044fa002` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/1.cc` | `a35d4e68de02` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/92878_92947.cc` | `9352ab2e87bf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/51142.cc` | `7a9e59406f7b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/abi_tag.cc` | `c96a24fd522b` | not run | dg-require-normal-mode |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/dr130-linkage-check.cc` | `38a89e2a77b1` | not run | dg-require-effective-target ia32 |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/extract.cc` | `c256a2ae0d8e` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/erase.cc` | `5985ea2148ad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/insert.cc` | `92ca0e520eb4` | not run | dg-do run { target c++26 } |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/1.cc` | `4882db529509` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/2.cc` | `2d84bffcb766` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/3.cc` | `d4462dba263c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/87194.cc` | `260f068d5440` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/insert_range.cc` | `d627bab8eb3f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/merge.cc` | `caea2ffa78c5` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/node_swap.cc` | `54c1cd768c1d` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/1.cc` | `10a55492c2b0` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/2.cc` | `4e23a8147750` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/3.cc` | `302fe43d5a3d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/adl.cc` | `945cabfbddb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/move_comparison.cc` | `dfd2c063d24b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/1.cc` | `21838239761b` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/2.cc` | `089da3a5f1bf` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/contains.cc` | `02d0c42a41ec` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/count.cc` | `6b86356ae1b6` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/equal_range_adl.cc` | `91eae0255523` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/hetero/equal_range.cc` | `e71268f225a6` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/1_neg.cc` | `78a254b672dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/cmp_c++20.cc` | `10e40259249a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs.cc` | `902a23667752` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs_debug.cc` | `15e3b2753f78` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/range_access.cc` | `153f24101b5a` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/citerators.cc` | `b4db4e98e6b9` | fails to compile | none of the set's: libstdc++'s __gnu_test::citerator reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/basic.cc` | `fd85f1d446a7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/generation_prohibited.cc` | `fb900364074a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/propagation_consistent.cc` | `5880406b7aad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/1.cc` | `dd92bf0fde4c` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/2.cc` | `21bf1aa5e6cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/3.cc` | `cddd5dd8f8aa` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/4.cc` | `e678f578456b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/5.cc` | `e5b8d996e71f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr.cc` | `01619de7cecc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr_ignored.cc` | `8c9492ccfc61` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/partial_specialization/1.cc` | `65b5c13f4f0a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/typedefs.cc` | `664c256331ae` | fails to compile | none of the set's: libstdc++'s __gnu_test::types reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/version.cc` | `55ad5d0e4e12` | not run | dg-do preprocess, which builds no test |

## libstdc++ against bit_inplace_set

- **Pinned:** [https://github.com/gcc-mirror/gcc](https://github.com/gcc-mirror/gcc) at `8d5ffdd47e35f8354d0ac3f883b555ba51bf8a6a`.
- **Mappings:** the suite's `test/std-test-suite/libstdcxx-*.toml` for the directories it takes, and `bit-inplace-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libstdc++-v3/testsuite/23_containers/set/14340.cc` | `e77457285068` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/18604.cc` | `4b3589887d84` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/23781_neg.cc` | `06b5a5c98496` | rejected |  |
| `libstdc++-v3/testsuite/23_containers/set/48101-2_neg.cc` | `becabc2fdfef` | not run | dg-add-options strict_std, which this adapter does not interpret |
| `libstdc++-v3/testsuite/23_containers/set/48101-3_neg.cc` | `d748ba4cced5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/48101_neg.cc` | `e3f4d87df607` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/58764.cc` | `d776dd2e8455` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/85965.cc` | `8030898f32b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/92124.cc` | `9263ac840c40` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/103501.cc` | `af062909f7f8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/71964.cc` | `be9f325e5be8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy.cc` | `a2af03faa085` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy_assign.cc` | `50e7a5760fb5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/default_init.cc` | `6a9c3dd714d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/ext_ptr.cc` | `ac3be6c483d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/init-list.cc` | `c7a013d719c2` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/minimal.cc` | `73777de4e13b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move.cc` | `3ccc1920f4b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_assign.cc` | `2327a7153daf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_cons.cc` | `6111df0decba` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/noexcept.cc` | `c62d7e97f887` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/swap.cc` | `42daefed6fd9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/capacity/29134.cc` | `69acf66f1460` | runs, adapted | VERIFY( s.max_size() == __gnu_test::max_size(a) ); (max_size(), which [container.reqmts] leaves to the implementation, is libstdc++'s tree node count here) |
| `libstdc++-v3/testsuite/23_containers/set/check_construct_destroy.cc` | `73d3adb2b27f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/61023.cc` | `e5f3315f40a5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/deduction.cc` | `31f823d5b496` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libstdc++-v3/testsuite/23_containers/set/cons/from_range.cc` | `57bb29a65a69` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/moveable.cc` | `d3bc4cc1739f` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_default_construct.cc` | `fb9835b02df9` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_move_construct.cc` | `3d7bcb8f456a` | fails to compile | [container.alloc.reqmts]: an inplace set allocates nothing, so it has no allocator_type to move with |
| `libstdc++-v3/testsuite/23_containers/set/cons/self_move.cc` | `7d3b8b6f122a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/debug/114316.cc` | `38a5d4b4c86f` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/60499.cc` | `dca9942d31eb` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/90102.cc` | `3045a9dd362b` | fails to compile | none of the set's: a test of libstdc++'s debug-mode std::__debug::set |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct1_neg.cc` | `979b222a52d5` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct2_neg.cc` | `c62a5db987e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct3_neg.cc` | `83fc0b0384ea` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct4_neg.cc` | `8c3dd9db69bb` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct5_neg.cc` | `490d9cc499df` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/erase_if.cc` | `224829793c95` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert1_neg.cc` | `eee46736ccb9` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert2_neg.cc` | `9851ecdf65e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert3_neg.cc` | `02009dd20eaa` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert4_neg.cc` | `2c9731601a6c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/1.cc` | `ef173f6e5e69` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/2.cc` | `8553f7614b71` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/erase_if.cc` | `fbc11301a866` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_assign_neg.cc` | `dd47b112c2cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_neg.cc` | `811b2c91edec` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/erasure.cc` | `83e1869408fb` | runs, adapted | auto num = std::erase_if(s, is_odd); (erase_if is xstd's, found by argument-dependent lookup); std::erase_if(s, pred); (erase_if is xstd's, found by argument-dependent lookup) |
| `libstdc++-v3/testsuite/23_containers/set/init-list.cc` | `9677de2b2cc3` | runs, adapted | __gnu_test::set_memory_limits(); (none of the set's: the memory limit is set by libstdc++'s test support library, which no consumer links) |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/114401.cc` | `f52e0a46d3c9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/16728.cc` | `49ba19a2da8f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/17948.cc` | `c3a1415ec079` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/dr130.cc` | `8afa044fa002` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/1.cc` | `a35d4e68de02` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/92878_92947.cc` | `9352ab2e87bf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/51142.cc` | `7a9e59406f7b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/abi_tag.cc` | `c96a24fd522b` | not run | dg-require-normal-mode |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/dr130-linkage-check.cc` | `38a89e2a77b1` | not run | dg-require-effective-target ia32 |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/extract.cc` | `c256a2ae0d8e` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/erase.cc` | `5985ea2148ad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/insert.cc` | `92ca0e520eb4` | not run | dg-do run { target c++26 } |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/1.cc` | `4882db529509` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/2.cc` | `2d84bffcb766` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/3.cc` | `d4462dba263c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/87194.cc` | `260f068d5440` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/insert_range.cc` | `d627bab8eb3f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/merge.cc` | `caea2ffa78c5` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/node_swap.cc` | `54c1cd768c1d` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/1.cc` | `10a55492c2b0` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/2.cc` | `4e23a8147750` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/3.cc` | `302fe43d5a3d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/adl.cc` | `945cabfbddb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/move_comparison.cc` | `dfd2c063d24b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/1.cc` | `21838239761b` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/2.cc` | `089da3a5f1bf` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/contains.cc` | `02d0c42a41ec` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/count.cc` | `6b86356ae1b6` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/equal_range_adl.cc` | `91eae0255523` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/hetero/equal_range.cc` | `e71268f225a6` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/1_neg.cc` | `78a254b672dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/cmp_c++20.cc` | `10e40259249a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs.cc` | `902a23667752` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs_debug.cc` | `15e3b2753f78` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/range_access.cc` | `153f24101b5a` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/citerators.cc` | `b4db4e98e6b9` | fails to compile | none of the set's: libstdc++'s __gnu_test::citerator reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/basic.cc` | `fd85f1d446a7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/generation_prohibited.cc` | `fb900364074a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/propagation_consistent.cc` | `5880406b7aad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/1.cc` | `dd92bf0fde4c` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/2.cc` | `21bf1aa5e6cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/3.cc` | `cddd5dd8f8aa` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/4.cc` | `e678f578456b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/5.cc` | `e5b8d996e71f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr.cc` | `01619de7cecc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr_ignored.cc` | `8c9492ccfc61` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/partial_specialization/1.cc` | `65b5c13f4f0a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/typedefs.cc` | `664c256331ae` | fails to compile | none of the set's: libstdc++'s __gnu_test::types reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/version.cc` | `55ad5d0e4e12` | not run | dg-do preprocess, which builds no test |

## libstdc++ against bit_small_set

- **Pinned:** [https://github.com/gcc-mirror/gcc](https://github.com/gcc-mirror/gcc) at `8d5ffdd47e35f8354d0ac3f883b555ba51bf8a6a`.
- **Mappings:** the suite's `test/std-test-suite/libstdcxx-*.toml` for the directories it takes, and `bit-small-set.toml` for the type.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `libstdc++-v3/testsuite/23_containers/set/14340.cc` | `e77457285068` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/18604.cc` | `4b3589887d84` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/23781_neg.cc` | `06b5a5c98496` | rejected |  |
| `libstdc++-v3/testsuite/23_containers/set/48101-2_neg.cc` | `becabc2fdfef` | not run | dg-add-options strict_std, which this adapter does not interpret |
| `libstdc++-v3/testsuite/23_containers/set/48101-3_neg.cc` | `d748ba4cced5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/48101_neg.cc` | `e3f4d87df607` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/58764.cc` | `d776dd2e8455` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/85965.cc` | `8030898f32b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/92124.cc` | `9263ac840c40` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/103501.cc` | `af062909f7f8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/71964.cc` | `be9f325e5be8` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy.cc` | `a2af03faa085` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/copy_assign.cc` | `50e7a5760fb5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/default_init.cc` | `6a9c3dd714d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/ext_ptr.cc` | `ac3be6c483d9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/init-list.cc` | `c7a013d719c2` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/minimal.cc` | `73777de4e13b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move.cc` | `3ccc1920f4b1` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_assign.cc` | `2327a7153daf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/move_cons.cc` | `6111df0decba` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/noexcept.cc` | `c62d7e97f887` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/allocator/swap.cc` | `42daefed6fd9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/capacity/29134.cc` | `69acf66f1460` | runs, adapted | VERIFY( s.max_size() == __gnu_test::max_size(a) ); (max_size(), which [container.reqmts] leaves to the implementation, is libstdc++'s tree node count here) |
| `libstdc++-v3/testsuite/23_containers/set/check_construct_destroy.cc` | `73d3adb2b27f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/61023.cc` | `e5f3315f40a5` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/deduction.cc` | `31f823d5b496` | fails to compile | [associative.reqmts.general]/181: the rewrite names the subject where std::set has arguments; a deduced std::set stays std::set<int>, which the test compares with the subject |
| `libstdc++-v3/testsuite/23_containers/set/cons/from_range.cc` | `57bb29a65a69` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/cons/moveable.cc` | `d3bc4cc1739f` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_default_construct.cc` | `fb9835b02df9` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/cons/noexcept_move_construct.cc` | `3d7bcb8f456a` | compiles, adapted | static_assert( std::is_nothrow_constructible<stype, ([set.overview] declares the move constructor with an allocator without noexcept, which libstdc++ adds as an extension) |
| `libstdc++-v3/testsuite/23_containers/set/cons/self_move.cc` | `7d3b8b6f122a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/debug/114316.cc` | `38a5d4b4c86f` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/60499.cc` | `dca9942d31eb` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/90102.cc` | `3045a9dd362b` | fails to compile | none of the set's: a test of libstdc++'s debug-mode std::__debug::set |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct1_neg.cc` | `979b222a52d5` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct2_neg.cc` | `c62a5db987e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct3_neg.cc` | `83fc0b0384ea` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct4_neg.cc` | `8c3dd9db69bb` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/construct5_neg.cc` | `490d9cc499df` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/erase_if.cc` | `224829793c95` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert1_neg.cc` | `eee46736ccb9` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert2_neg.cc` | `9851ecdf65e1` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert3_neg.cc` | `02009dd20eaa` | not run | dg-require-debug-mode |
| `libstdc++-v3/testsuite/23_containers/set/debug/insert4_neg.cc` | `2c9731601a6c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/1.cc` | `ef173f6e5e69` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/2.cc` | `8553f7614b71` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/invalidation/erase_if.cc` | `fbc11301a866` | fails to compile | none of the set's: a test of libstdc++'s debug-mode iterator invalidation |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_assign_neg.cc` | `dd47b112c2cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/debug/move_neg.cc` | `811b2c91edec` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/erasure.cc` | `83e1869408fb` | runs, adapted | auto num = std::erase_if(s, is_odd); (erase_if is xstd's, found by argument-dependent lookup); std::erase_if(s, pred); (erase_if is xstd's, found by argument-dependent lookup) |
| `libstdc++-v3/testsuite/23_containers/set/init-list.cc` | `9677de2b2cc3` | runs, adapted | __gnu_test::set_memory_limits(); (none of the set's: the memory limit is set by libstdc++'s test support library, which no consumer links) |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/114401.cc` | `f52e0a46d3c9` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/16728.cc` | `49ba19a2da8f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/17948.cc` | `c3a1415ec079` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/dr130.cc` | `8afa044fa002` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/1.cc` | `a35d4e68de02` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/emplace/92878_92947.cc` | `9352ab2e87bf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/51142.cc` | `7a9e59406f7b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/abi_tag.cc` | `c96a24fd522b` | not run | dg-require-normal-mode |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/erase/dr130-linkage-check.cc` | `38a89e2a77b1` | not run | dg-require-effective-target ia32 |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/extract.cc` | `c256a2ae0d8e` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/erase.cc` | `5985ea2148ad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/hetero/insert.cc` | `92ca0e520eb4` | not run | dg-do run { target c++26 } |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/1.cc` | `4882db529509` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/2.cc` | `2d84bffcb766` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/3.cc` | `d4462dba263c` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/87194.cc` | `260f068d5440` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/insert/insert_range.cc` | `d627bab8eb3f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/merge.cc` | `caea2ffa78c5` | fails to compile | [associative.reqmts.general]/112-117: no nodes to splice; a \|= b inserts every key of b and leaves b unchanged |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/node_swap.cc` | `54c1cd768c1d` | fails to compile | [associative.reqmts.general]/17: no nodes; a key is a bit in a block, so there is no node_type to extract or swap |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/1.cc` | `10a55492c2b0` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/2.cc` | `4e23a8147750` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/3.cc` | `302fe43d5a3d` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/modifiers/swap/adl.cc` | `945cabfbddb7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/move_comparison.cc` | `dfd2c063d24b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/1.cc` | `21838239761b` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/2.cc` | `089da3a5f1bf` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/contains.cc` | `02d0c42a41ec` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/count.cc` | `6b86356ae1b6` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/operations/equal_range_adl.cc` | `91eae0255523` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operations/hetero/equal_range.cc` | `e71268f225a6` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/1_neg.cc` | `78a254b672dc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/operators/cmp_c++20.cc` | `10e40259249a` | runs |  |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs.cc` | `902a23667752` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/pmr_typedefs_debug.cc` | `15e3b2753f78` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/range_access.cc` | `153f24101b5a` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/citerators.cc` | `b4db4e98e6b9` | fails to compile | none of the set's: libstdc++'s __gnu_test::citerator reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/basic.cc` | `fd85f1d446a7` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/generation_prohibited.cc` | `fb900364074a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/exception/propagation_consistent.cc` | `5880406b7aad` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/1.cc` | `dd92bf0fde4c` | compiles |  |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/2.cc` | `21bf1aa5e6cf` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/3.cc` | `cddd5dd8f8aa` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/4.cc` | `e678f578456b` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/5.cc` | `e5b8d996e71f` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr.cc` | `01619de7cecc` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/explicit_instantiation/alloc_ptr_ignored.cc` | `8c9492ccfc61` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/partial_specialization/1.cc` | `65b5c13f4f0a` | not run | no rewrite reaches it, so it tests the standard library |
| `libstdc++-v3/testsuite/23_containers/set/requirements/typedefs.cc` | `664c256331ae` | fails to compile | none of the set's: libstdc++'s __gnu_test::types reads __gnu_test::traits, which describes the standard containers alone |
| `libstdc++-v3/testsuite/23_containers/set/version.cc` | `55ad5d0e4e12` | not run | dg-do preprocess, which builds no test |

## MSVC STL against bit_vector

- **Pinned:** [https://github.com/microsoft/STL](https://github.com/microsoft/STL) at `7581ffdf333eb8d85f5daf254687a0cc332f9336`.
- **Mappings:** the suite's `test/std-test-suite/msvc-stl-*.toml` for the directories it takes, and `bit-vector.toml` for the type.
- **Not selected:** 1766 files that do not match `vector<bool>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `tests/std/tests/Dev10_563443_empty_vector_begin_plus_zero/test.cpp` | `aa8374c89c38` | runs |  |
| `tests/std/tests/Dev10_567556_move_from_empty_list/test.cpp` | `542aa9329fd1` | runs |  |
| `tests/std/tests/Dev10_689595_back_inserter_vector_bool/test.cpp` | `925fd499ca3c` | runs |  |
| `tests/std/tests/Dev10_709168_marking_iterators_as_checked/test.compile.pass.cpp` | `f3e74ee9d94b` | compiles, adapted | STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::const_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::const_reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked) |
| `tests/std/tests/Dev10_816787_swap_vector_bool_elements/test.cpp` | `f577321d6a26` | runs |  |
| `tests/std/tests/Dev11_0000000_null_forward_iterators/test.cpp` | `ff84b4042960` | runs |  |
| `tests/std/tests/Dev11_0000000_user_defined_literals/test.cpp` | `1147e8aa2c1c` | runs |  |
| `tests/std/tests/Dev11_0135139_vector_bool_comparisons/test.cpp` | `7e586b4f2a2c` | runs, adapted | x.back().flip(); (no reference::flip()); y.back().flip(); (no reference::flip()) |
| `tests/std/tests/Dev11_0437519_container_requirements/test.compile.pass.cpp` | `048d9aaad9a7` | compiles |  |
| `tests/std/tests/Dev11_0483851_vector_debug_allocator_use/test.compile.pass.cpp` | `28ec0ef3a3e2` | compiles |  |
| `tests/std/tests/GH_000625_vector_bool_optimization/test.cpp` | `3198b18ff49e` | runs, adapted | static_assert(blockSize == _VBITS, "Invalid block size"); (the MSVC STL's internal _VBITS, the width of its words; the test's data crosses word boundaries at any width); input_true[length + 1].flip(); (no reference::flip()); input_false[length + 1].flip(); (no reference::flip()); input_true[0].flip(); (no reference::flip()); input_false[0].flip(); (no reference::flip()); void print_vec(const char* const name, const vector<T>& v) { (the test's diagnostic helper takes a std::vector<T>, which a bit vector is not, so it deduces the container instead) |
| `tests/std/tests/GH_001638_dllexport_derived_classes/test.compile.pass.cpp` | `8f5be5f6ee2b` | fails to compile | none of the bit vector's: MSVC rejects exporting a class whose base instantiates a static data member template, reported as rhalbersma/xstd-bits#529 |
| `tests/std/tests/GH_005090_stl_hardening/test.cpp` | `80b239fb6230` | runs |  |
| `tests/std/tests/GH_005315_destructor_tombstones/test.cpp` | `60086bed0724` | runs |  |
| `tests/std/tests/P0009R18_mdspan_mdspan/test.cpp` | `909d96250ae2` | runs, adapted | static_assert(same_as<decltype(mds3), mdspan<byte, extents<size_t, 6, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds4), mdspan<byte, extents<size_t, 2, 3, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds5), mdspan<byte, extents<size_t, 2, dynamic_extent, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds6), mdspan<byte, extents<size_t, dynamic_extent, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds7), mdspan<byte, extents<size_t, 6, dynamic_extent>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds8), mdspan<byte, extents<size_t, 6, dynamic_extent>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate) |
| `tests/std/tests/P0088R3_variant/test.cpp` | `1ae1bce10eb3` | not run | a copy of a libc++ test, whose msvc_stdlib_force_include.h lives in the STL's LLVM submodule, which this adapter does not fetch |
| `tests/std/tests/P0433R2_deduction_guides/test.cpp` | `6474805f4562` | runs, adapted | static_assert(is_same_v<decltype(vb1), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector); static_assert(is_same_v<decltype(vb3), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector); static_assert(is_same_v<decltype(vb5), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector); static_assert(is_same_v<decltype(vb8), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector) |
| `tests/std/tests/P0513R0_poisoning_the_hash/test.cpp` | `99db665d469e` | runs, adapted | STATIC_ASSERT(standard_hash_enabled<vector<bool>>()); (argument_type and result_type, deprecated in C++17 and removed in C++20; the rest of the check is kept) |
| `tests/std/tests/P0608R3_improved_variant_converting_constructor/test.cpp` | `396cb1f0662f` | runs |  |
| `tests/std/tests/P0896R4_ranges_range_machinery/test.cpp` | `8a21ea56d94b` | runs, adapted | static_assert(test_std_container<std::vector<bool>, std::random_access_iterator_tag>()); (const_reference is the bit vector's own proxy, so ranges::cbegin, cend, crbegin and crend wrap its iterators in basic_const_iterator; the container's other range accesses are kept) |
| `tests/std/tests/P1004R2_constexpr_vector_bool/test.cpp` | `5efb070d49bb` | runs |  |
| `tests/std/tests/P1206R7_vector_append_range/test.cpp` | `30d24c0a6778` | runs |  |
| `tests/std/tests/P1206R7_vector_assign_range/test.cpp` | `1f23ff2fc032` | runs |  |
| `tests/std/tests/P1206R7_vector_from_range/test.cpp` | `d009462ae64e` | runs |  |
| `tests/std/tests/P1206R7_vector_insert_range/test.cpp` | `97533ab694dc` | runs |  |
| `tests/std/tests/P1518R2_stop_overconstraining_allocators/test.compile.pass.cpp` | `730196c7f24c` | not run | no rewrite reaches it, so it tests the standard library |
| `tests/std/tests/P1614R2_spaceship/test.cpp` | `0abc9beae07c` | runs, adapted | static_assert(nan_s <=> nan_s == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(nan_tp <=> nan_tp == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept) |
| `tests/std/tests/P2165R4_tuple_like_pair/test.cpp` | `55d47615346e` | runs |  |
| `tests/std/tests/P2165R4_tuple_like_tuple_members/test.cpp` | `85226b2778e4` | runs |  |
| `tests/std/tests/P2278R4_ranges_const_iterator_machinery/test.compile.pass.cpp` | `d285f1178539` | compiles, adapted | static_assert(same_as<const_iterator<ConstIter>, ConstIter>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<const_sentinel<ConstIter>, ConstIter>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator) |
| `tests/std/tests/P2278R4_ranges_const_range_machinery/test.cpp` | `a6db4764729e` | runs, adapted | static_assert(same_as<ranges::const_iterator_t<Vb>, Vb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<ranges::const_sentinel_t<Vb>, Vb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<ranges::const_iterator_t<ConstVb>, ConstVb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<ranges::const_sentinel_t<ConstVb>, ConstVb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(ranges::constant_range<ConstVb>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator) |
| `tests/std/tests/P2286R8_text_formatting_formattable/test.compile.pass.cpp` | `8d9412e48940` | compiles |  |
| `tests/std/tests/P2286R8_text_formatting_header_vector/test.compile.pass.cpp` | `2ff1122b61e4` | compiles |  |
| `tests/std/tests/P2321R2_proxy_reference/test.cpp` | `9bc2bd6701e6` | runs |  |
| `tests/std/tests/P2502R2_generator_promise/test.cpp` | `9b9a0afcabc1` | runs |  |
| `tests/std/tests/P3107R5_enabled_specializations/test.compile.pass.cpp` | `24b7f6f5e6d2` | compiles |  |
| `tests/std/tests/VSO_0000000_instantiate_containers/test.compile.pass.cpp` | `a622586e867b` | compiles, adapted | std::erase(vb, true); (erase is xstd's, called qualified as the test calls std's); std::erase_if(value, pr1); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); std::erase_if(value, validating_falsity{}); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type) |
| `tests/std/tests/VSO_0429900_fast_debug_range_based_for/test.cpp` | `2fa0a72f5030` | runs |  |
| `tests/std/tests/VSO_0830211_container_debugging_range_checks/test.cpp` | `f37d5e2a0797` | runs, adapted | TestCases<VectorBoolTestCaseTraits>::add_cases(exec); (the MSVC STL's iterator debugging, which tracks each of its own iterators' container to stop value-initialized, incompatible and out-of-range iterator operations that the standard leaves undefined); TestCases<ConstVectorBoolTestCaseTraits>::add_cases(exec); (the MSVC STL's iterator debugging, which tracks each of its own iterators' container to stop value-initialized, incompatible and out-of-range iterator operations that the standard leaves undefined) |
| `tests/std/tests/VSO_2252142_wrong_C5046/test.compile.pass.cpp` | `ee27bef91f1b` | compiles |  |

## MSVC STL against bit_small_vector

- **Pinned:** [https://github.com/microsoft/STL](https://github.com/microsoft/STL) at `7581ffdf333eb8d85f5daf254687a0cc332f9336`.
- **Mappings:** the suite's `test/std-test-suite/msvc-stl-*.toml` for the directories it takes, and `bit-small-vector.toml` for the type.
- **Not selected:** 1766 files that do not match `vector<bool>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `tests/std/tests/Dev10_563443_empty_vector_begin_plus_zero/test.cpp` | `aa8374c89c38` | runs |  |
| `tests/std/tests/Dev10_567556_move_from_empty_list/test.cpp` | `542aa9329fd1` | runs |  |
| `tests/std/tests/Dev10_689595_back_inserter_vector_bool/test.cpp` | `925fd499ca3c` | runs |  |
| `tests/std/tests/Dev10_709168_marking_iterators_as_checked/test.compile.pass.cpp` | `f3e74ee9d94b` | compiles, adapted | STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::const_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked == _Range_verifiable_v<vector<bool>::const_reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked) |
| `tests/std/tests/Dev10_816787_swap_vector_bool_elements/test.cpp` | `f577321d6a26` | runs |  |
| `tests/std/tests/Dev11_0000000_null_forward_iterators/test.cpp` | `ff84b4042960` | runs |  |
| `tests/std/tests/Dev11_0000000_user_defined_literals/test.cpp` | `1147e8aa2c1c` | runs |  |
| `tests/std/tests/Dev11_0135139_vector_bool_comparisons/test.cpp` | `7e586b4f2a2c` | runs, adapted | x.back().flip(); (no reference::flip()); y.back().flip(); (no reference::flip()); vector<bool> v(47, allocator<bool>()); (the allocator is the storage's, Boost's small_vector allocator of blocks, not std::allocator<bool>) |
| `tests/std/tests/Dev11_0437519_container_requirements/test.compile.pass.cpp` | `048d9aaad9a7` | compiles |  |
| `tests/std/tests/Dev11_0483851_vector_debug_allocator_use/test.compile.pass.cpp` | `28ec0ef3a3e2` | compiles |  |
| `tests/std/tests/GH_000625_vector_bool_optimization/test.cpp` | `3198b18ff49e` | runs, adapted | static_assert(blockSize == _VBITS, "Invalid block size"); (the MSVC STL's internal _VBITS, the width of its words; the test's data crosses word boundaries at any width); input_true[length + 1].flip(); (no reference::flip()); input_false[length + 1].flip(); (no reference::flip()); input_true[0].flip(); (no reference::flip()); input_false[0].flip(); (no reference::flip()); void print_vec(const char* const name, const vector<T>& v) { (the test's diagnostic helper takes a std::vector<T>, which a bit vector is not, so it deduces the container instead); static_assert(test_gh_5345<17>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<17, 1>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<32>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<32, 5>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<43>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<43, 10>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<64>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<64, 16>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<120>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_gh_5345<120, 31>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_fill()); (Boost's small_vector is not usable in a constant expression); static_assert(test_find()); (Boost's small_vector is not usable in a constant expression); static_assert(test_count()); (Boost's small_vector is not usable in a constant expression); static_assert(test_transform()); (Boost's small_vector is not usable in a constant expression); static_assert(test_meow_of()); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/GH_001638_dllexport_derived_classes/test.compile.pass.cpp` | `8f5be5f6ee2b` | fails to compile | none of the bit vector's: MSVC rejects exporting a class whose base instantiates a static data member template, reported as rhalbersma/xstd-bits#529 |
| `tests/std/tests/GH_005090_stl_hardening/test.cpp` | `80b239fb6230` | runs |  |
| `tests/std/tests/GH_005315_destructor_tombstones/test.cpp` | `60086bed0724` | runs, adapted | static_assert(test_constexpr()); (Boost's small_vector is not usable in a constant expression); test_vector_bool, (the MSVC STL's destructor tombstones are its own containers'; Boost's small_vector writes none, and keeps the first 64 bits inside the object) |
| `tests/std/tests/P0009R18_mdspan_mdspan/test.cpp` | `909d96250ae2` | runs, adapted | static_assert(same_as<decltype(mds3), mdspan<byte, extents<size_t, 6, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds4), mdspan<byte, extents<size_t, 2, 3, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds5), mdspan<byte, extents<size_t, 2, dynamic_extent, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds6), mdspan<byte, extents<size_t, dynamic_extent, 5>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds7), mdspan<byte, extents<size_t, 6, dynamic_extent>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(same_as<decltype(mds8), mdspan<byte, extents<size_t, 6, dynamic_extent>>>); (none of ours: P3029R1's deduction of static extents from integral constants, which the compiler's own <mdspan> can predate); static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P0088R3_variant/test.cpp` | `1ae1bce10eb3` | not run | a copy of a libc++ test, whose msvc_stdlib_force_include.h lives in the STL's LLVM submodule, which this adapter does not fetch |
| `tests/std/tests/P0433R2_deduction_guides/test.cpp` | `6474805f4562` | runs, adapted | static_assert(is_same_v<decltype(vb1), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector); static_assert(is_same_v<decltype(vb3), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector); static_assert(is_same_v<decltype(vb5), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector); static_assert(is_same_v<decltype(vb8), vector<bool>>); (class template argument deduction names std::vector, which deduces std::vector<bool> where the rewrite names the bit vector) |
| `tests/std/tests/P0513R0_poisoning_the_hash/test.cpp` | `99db665d469e` | runs, adapted | STATIC_ASSERT(standard_hash_enabled<vector<bool>>()); (argument_type and result_type, deprecated in C++17 and removed in C++20; the rest of the check is kept) |
| `tests/std/tests/P0608R3_improved_variant_converting_constructor/test.cpp` | `396cb1f0662f` | runs |  |
| `tests/std/tests/P0896R4_ranges_range_machinery/test.cpp` | `8a21ea56d94b` | runs, adapted | static_assert(test_std_container<std::vector<bool>, std::random_access_iterator_tag>()); (const_reference is the bit vector's own proxy, so ranges::cbegin, cend, crbegin and crend wrap its iterators in basic_const_iterator; the container's other range accesses are kept) |
| `tests/std/tests/P1004R2_constexpr_vector_bool/test.cpp` | `5efb070d49bb` | runs, adapted | static_assert(test_interface()); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P1206R7_vector_append_range/test.cpp` | `30d24c0a6778` | runs, adapted | static_assert(test_copyable_view()); (Boost's small_vector is not usable in a constant expression); static_assert(test_move_only_view()); (Boost's small_vector is not usable in a constant expression); static_assert(test_c_array()); (Boost's small_vector is not usable in a constant expression); static_assert(test_lvalue_vector()); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool<R>(other_ints)); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P1206R7_vector_assign_range/test.cpp` | `1f23ff2fc032` | runs, adapted | static_assert(test_copyable_views()); (Boost's small_vector is not usable in a constant expression); static_assert(test_move_only_views()); (Boost's small_vector is not usable in a constant expression); static_assert(test_c_array()); (Boost's small_vector is not usable in a constant expression); static_assert(test_lvalue_vector()); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(0, R{other_ints}, other_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(40, R{other_ints}, other_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(ranges::size(other_ints), R{other_ints}, other_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(0, R{first64_ints}, first64_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(40, R{first64_ints}, first64_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(64, R{first64_ints}, first64_ints)); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P1206R7_vector_from_range/test.cpp` | `d009462ae64e` | runs, adapted | static_assert(test_copyable_views()); (Boost's small_vector is not usable in a constant expression); static_assert(test_move_only_views()); (Boost's small_vector is not usable in a constant expression); static_assert(test_c_array()); (Boost's small_vector is not usable in a constant expression); static_assert(test_lvalue_vector()); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(R{other_ints}, other_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(R{first64_ints}, first64_ints)); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P1206R7_vector_insert_range/test.cpp` | `97533ab694dc` | runs, adapted | static_assert(test_copyable_views()); (Boost's small_vector is not usable in a constant expression); static_assert(test_move_only_views()); (Boost's small_vector is not usable in a constant expression); static_assert(test_c_array()); (Boost's small_vector is not usable in a constant expression); static_assert(test_lvalue_vector()); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(0, R{some_ints}, some_ints)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(5, R{some_ints}, other_short_result)); (Boost's small_vector is not usable in a constant expression); static_assert(test_vector_bool(11, R{some_ints}, other_long_result)); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P1518R2_stop_overconstraining_allocators/test.compile.pass.cpp` | `730196c7f24c` | not run | no rewrite reaches it, so it tests the standard library |
| `tests/std/tests/P1614R2_spaceship/test.cpp` | `0abc9beae07c` | runs, adapted | static_assert(nan_s <=> nan_s == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(nan_tp <=> nan_tp == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(test_vector()); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P2165R4_tuple_like_pair/test.cpp` | `55d47615346e` | runs, adapted | static_assert(test_pair_like_const_assignment<BinaryArray>()); (Boost's small_vector is not usable in a constant expression); static_assert(test_pair_like_const_assignment<BinaryTuple>()); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P2165R4_tuple_like_tuple_members/test.cpp` | `85226b2778e4` | runs, adapted | static_assert(test_pair_like_const_assignment(Seq{})); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P2278R4_ranges_const_iterator_machinery/test.compile.pass.cpp` | `d285f1178539` | compiles, adapted | static_assert(same_as<const_iterator<ConstIter>, ConstIter>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<const_sentinel<ConstIter>, ConstIter>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator) |
| `tests/std/tests/P2278R4_ranges_const_range_machinery/test.cpp` | `a6db4764729e` | runs, adapted | static_assert(same_as<ranges::const_iterator_t<Vb>, Vb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<ranges::const_sentinel_t<Vb>, Vb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<ranges::const_iterator_t<ConstVb>, ConstVb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(same_as<ranges::const_sentinel_t<ConstVb>, ConstVb::const_iterator>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator); static_assert(ranges::constant_range<ConstVb>); (const_reference is the bit vector's own proxy, so const_iterator is no constant iterator) |
| `tests/std/tests/P2286R8_text_formatting_formattable/test.compile.pass.cpp` | `8d9412e48940` | compiles |  |
| `tests/std/tests/P2286R8_text_formatting_header_vector/test.compile.pass.cpp` | `2ff1122b61e4` | compiles |  |
| `tests/std/tests/P2321R2_proxy_reference/test.cpp` | `9bc2bd6701e6` | runs, adapted | static_assert(test()); (Boost's small_vector is not usable in a constant expression) |
| `tests/std/tests/P2502R2_generator_promise/test.cpp` | `9b9a0afcabc1` | runs |  |
| `tests/std/tests/P3107R5_enabled_specializations/test.compile.pass.cpp` | `24b7f6f5e6d2` | compiles |  |
| `tests/std/tests/VSO_0000000_instantiate_containers/test.compile.pass.cpp` | `a622586e867b` | compiles, adapted | std::erase(vb, true); (erase is xstd's, called qualified as the test calls std's); std::erase_if(value, pr1); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); std::erase_if(value, validating_falsity{}); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type) |
| `tests/std/tests/VSO_0429900_fast_debug_range_based_for/test.cpp` | `2fa0a72f5030` | runs |  |
| `tests/std/tests/VSO_0830211_container_debugging_range_checks/test.cpp` | `f37d5e2a0797` | runs, adapted | TestCases<VectorBoolTestCaseTraits>::add_cases(exec); (the MSVC STL's iterator debugging, which tracks each of its own iterators' container to stop value-initialized, incompatible and out-of-range iterator operations that the standard leaves undefined); TestCases<ConstVectorBoolTestCaseTraits>::add_cases(exec); (the MSVC STL's iterator debugging, which tracks each of its own iterators' container to stop value-initialized, incompatible and out-of-range iterator operations that the standard leaves undefined) |
| `tests/std/tests/VSO_2252142_wrong_C5046/test.compile.pass.cpp` | `ee27bef91f1b` | compiles |  |

## MSVC STL against bit_set

- **Pinned:** [https://github.com/microsoft/STL](https://github.com/microsoft/STL) at `7581ffdf333eb8d85f5daf254687a0cc332f9336`.
- **Mappings:** the suite's `test/std-test-suite/msvc-stl-*.toml` for the directories it takes, and `bit-set.toml` for the type.
- **Not selected:** 1783 files that do not match `(?<![\\w:])set<int>\|std::set<int>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `tests/std/tests/Dev09_012361_vector_swap/test.cpp` | `74e51a6c4dfd` | runs |  |
| `tests/std/tests/Dev09_155328_tr1_vector_of_set/test.cpp` | `9916cbb13766` | runs |  |
| `tests/std/tests/Dev10_567556_move_from_empty_list/test.cpp` | `542aa9329fd1` | runs |  |
| `tests/std/tests/Dev10_709168_marking_iterators_as_checked/test.compile.pass.cpp` | `f3e74ee9d94b` | compiles, adapted | STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(test_unwrappable<set<int>::iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps) |
| `tests/std/tests/Dev10_766948_insert_ambiguity/test.cpp` | `b3b8db5cf157` | runs |  |
| `tests/std/tests/Dev11_0000000_null_forward_iterators/test.cpp` | `ff84b4042960` | runs |  |
| `tests/std/tests/Dev11_0000000_user_defined_literals/test.cpp` | `1147e8aa2c1c` | runs |  |
| `tests/std/tests/Dev11_0019127_singular_iterators/test.cpp` | `9a85688d9936` | runs |  |
| `tests/std/tests/Dev11_0732166_unordered_strong_guarantee/test.cpp` | `f6a41b24cd22` | runs |  |
| `tests/std/tests/GH_001638_dllexport_derived_classes/test.compile.pass.cpp` | `8f5be5f6ee2b` | fails to compile | none of the bit set's: MSVC rejects exporting a class whose base instantiates a static data member template, reported as rhalbersma/xstd-bits#529 |
| `tests/std/tests/GH_002058_debug_iterator_race/test.cpp` | `e3b0bfaffc91` | runs |  |
| `tests/std/tests/GH_002992_unwrappable_iter_sent_pairs/test.compile.pass.cpp` | `d21c02ed734f` | fails to compile | the MSVC STL's internal unwrapping, _Unwrapped and _Unwrappable_sentinel_for, in which only its own iterators take part |
| `tests/std/tests/GH_005968_headers_provide_begin_end/test_set.cpp` | `9591e70ee6af` | not run | not a test source |
| `tests/std/tests/P0896R4_ranges_range_machinery/test.cpp` | `8a21ea56d94b` | runs, adapted | static_assert(test_std_container<std::set<int>, std::bidirectional_iterator_tag>()); (const_reference is the bit set's own proxy, so ranges::cbegin, cend, crbegin and crend wrap its iterators in basic_const_iterator; the container's other range accesses are kept) |
| `tests/std/tests/P1206R7_set_from_range/test.cpp` | `60dcf98bbb82` | runs |  |
| `tests/std/tests/P1206R7_set_insert_range/test.cpp` | `b202f774df73` | runs |  |
| `tests/std/tests/P1209R0_erase_if_erase/test.cpp` | `41746f995666` | runs, adapted | const auto s_removed = std::erase_if(s, is_odd{}); (erase_if is xstd's, called qualified as the test calls std's, and the set's keys are std::size_t, which is_odd takes as int; it is still never copied) |
| `tests/std/tests/P1425R4_queue_stack_constructors/test.cpp` | `ec8d6979cbf1` | fails to compile | [set.overview]: the bit set's value_type is its key, std::size_t, so the stacks and queues its iterators deduce hold std::size_t where the test asserts int, and its allocator-extended ones are ill-formed |
| `tests/std/tests/P1614R2_spaceship/test.cpp` | `0abc9beae07c` | runs, adapted | static_assert(nan_s <=> nan_s == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(nan_tp <=> nan_tp == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept) |
| `tests/std/tests/P2286R8_text_formatting_formattable/test.compile.pass.cpp` | `8d9412e48940` | compiles |  |
| `tests/std/tests/P2286R8_text_formatting_range_set/test.cpp` | `1236b0b4932c` | runs, adapted | test_int<CharT>(check, check_exception, adaptor{set{1, 42, 2, -42}}); (the bit set's keys are std::size_t, which -42 is not, and set{...} deduces the standard set, which the adaptor no longer holds) |
| `tests/std/tests/VSO_0000000_instantiate_containers/test.compile.pass.cpp` | `a622586e867b` | compiles, adapted | std::erase_if(value, pr1); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); std::erase_if(value, validating_falsity{}); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type) |
| `tests/std/tests/VSO_0131167_associative_emplacement_allocations/test.cpp` | `a4ebb2efe195` | runs |  |

## MSVC STL against bit_fixed_set

- **Pinned:** [https://github.com/microsoft/STL](https://github.com/microsoft/STL) at `7581ffdf333eb8d85f5daf254687a0cc332f9336`.
- **Mappings:** the suite's `test/std-test-suite/msvc-stl-*.toml` for the directories it takes, and `bit-fixed-set.toml` for the type.
- **Not selected:** 1783 files that do not match `(?<![\\w:])set<int>\|std::set<int>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `tests/std/tests/Dev09_012361_vector_swap/test.cpp` | `74e51a6c4dfd` | runs |  |
| `tests/std/tests/Dev09_155328_tr1_vector_of_set/test.cpp` | `9916cbb13766` | runs |  |
| `tests/std/tests/Dev10_567556_move_from_empty_list/test.cpp` | `542aa9329fd1` | runs |  |
| `tests/std/tests/Dev10_709168_marking_iterators_as_checked/test.compile.pass.cpp` | `f3e74ee9d94b` | compiles, adapted | STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(test_unwrappable<set<int>::iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps) |
| `tests/std/tests/Dev10_766948_insert_ambiguity/test.cpp` | `b3b8db5cf157` | runs |  |
| `tests/std/tests/Dev11_0000000_null_forward_iterators/test.cpp` | `ff84b4042960` | runs |  |
| `tests/std/tests/Dev11_0000000_user_defined_literals/test.cpp` | `1147e8aa2c1c` | runs |  |
| `tests/std/tests/Dev11_0019127_singular_iterators/test.cpp` | `9a85688d9936` | runs |  |
| `tests/std/tests/Dev11_0732166_unordered_strong_guarantee/test.cpp` | `f6a41b24cd22` | runs |  |
| `tests/std/tests/GH_001638_dllexport_derived_classes/test.compile.pass.cpp` | `8f5be5f6ee2b` | fails to compile | none of the bit set's: MSVC rejects exporting a class whose base instantiates a static data member template, reported as rhalbersma/xstd-bits#529 |
| `tests/std/tests/GH_002058_debug_iterator_race/test.cpp` | `e3b0bfaffc91` | runs |  |
| `tests/std/tests/GH_002992_unwrappable_iter_sent_pairs/test.compile.pass.cpp` | `d21c02ed734f` | fails to compile | the MSVC STL's internal unwrapping, _Unwrapped and _Unwrappable_sentinel_for, in which only its own iterators take part |
| `tests/std/tests/GH_005968_headers_provide_begin_end/test_set.cpp` | `9591e70ee6af` | not run | not a test source |
| `tests/std/tests/P0896R4_ranges_range_machinery/test.cpp` | `8a21ea56d94b` | runs, adapted | static_assert(test_std_container<std::set<int>, std::bidirectional_iterator_tag>()); (const_reference is the bit set's own proxy, so ranges::cbegin, cend, crbegin and crend wrap its iterators in basic_const_iterator; the container's other range accesses are kept) |
| `tests/std/tests/P1206R7_set_from_range/test.cpp` | `60dcf98bbb82` | runs |  |
| `tests/std/tests/P1206R7_set_insert_range/test.cpp` | `b202f774df73` | runs |  |
| `tests/std/tests/P1209R0_erase_if_erase/test.cpp` | `41746f995666` | runs, adapted | const auto s_removed = std::erase_if(s, is_odd{}); (erase_if is xstd's, called qualified as the test calls std's, and the set's keys are std::size_t, which is_odd takes as int; it is still never copied) |
| `tests/std/tests/P1425R4_queue_stack_constructors/test.cpp` | `ec8d6979cbf1` | fails to compile | [set.overview]: the bit set's value_type is its key, std::size_t, so the stacks and queues its iterators deduce hold std::size_t where the test asserts int, and its allocator-extended ones are ill-formed |
| `tests/std/tests/P1614R2_spaceship/test.cpp` | `0abc9beae07c` | runs, adapted | static_assert(nan_s <=> nan_s == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(nan_tp <=> nan_tp == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept) |
| `tests/std/tests/P2286R8_text_formatting_formattable/test.compile.pass.cpp` | `8d9412e48940` | compiles |  |
| `tests/std/tests/P2286R8_text_formatting_range_set/test.cpp` | `1236b0b4932c` | runs, adapted | test_int<CharT>(check, check_exception, adaptor{set{1, 42, 2, -42}}); (the bit set's keys are std::size_t, which -42 is not, and set{...} deduces the standard set, which the adaptor no longer holds) |
| `tests/std/tests/VSO_0000000_instantiate_containers/test.compile.pass.cpp` | `a622586e867b` | compiles, adapted | std::erase_if(value, pr1); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); std::erase_if(value, validating_falsity{}); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); T another3(begin(c), end(c), value.key_comp(), value.get_allocator()); (a fixed set allocates nothing, so it has no allocator to construct another from); T another_no_adl3(+arr, +arr, value.key_comp(), value.get_allocator()); (a fixed set allocates nothing, so it has no allocator to construct another from) |
| `tests/std/tests/VSO_0131167_associative_emplacement_allocations/test.cpp` | `a4ebb2efe195` | runs |  |

## MSVC STL against bit_inplace_set

- **Pinned:** [https://github.com/microsoft/STL](https://github.com/microsoft/STL) at `7581ffdf333eb8d85f5daf254687a0cc332f9336`.
- **Mappings:** the suite's `test/std-test-suite/msvc-stl-*.toml` for the directories it takes, and `bit-inplace-set.toml` for the type.
- **Not selected:** 1783 files that do not match `(?<![\\w:])set<int>\|std::set<int>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `tests/std/tests/Dev09_012361_vector_swap/test.cpp` | `74e51a6c4dfd` | runs |  |
| `tests/std/tests/Dev09_155328_tr1_vector_of_set/test.cpp` | `9916cbb13766` | runs |  |
| `tests/std/tests/Dev10_567556_move_from_empty_list/test.cpp` | `542aa9329fd1` | runs |  |
| `tests/std/tests/Dev10_709168_marking_iterators_as_checked/test.compile.pass.cpp` | `f3e74ee9d94b` | compiles, adapted | STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(test_unwrappable<set<int>::iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps) |
| `tests/std/tests/Dev10_766948_insert_ambiguity/test.cpp` | `b3b8db5cf157` | runs |  |
| `tests/std/tests/Dev11_0000000_null_forward_iterators/test.cpp` | `ff84b4042960` | runs |  |
| `tests/std/tests/Dev11_0000000_user_defined_literals/test.cpp` | `1147e8aa2c1c` | runs |  |
| `tests/std/tests/Dev11_0019127_singular_iterators/test.cpp` | `9a85688d9936` | runs |  |
| `tests/std/tests/Dev11_0732166_unordered_strong_guarantee/test.cpp` | `f6a41b24cd22` | runs |  |
| `tests/std/tests/GH_001638_dllexport_derived_classes/test.compile.pass.cpp` | `8f5be5f6ee2b` | fails to compile | none of the bit set's: MSVC rejects exporting a class whose base instantiates a static data member template, reported as rhalbersma/xstd-bits#529 |
| `tests/std/tests/GH_002058_debug_iterator_race/test.cpp` | `e3b0bfaffc91` | runs |  |
| `tests/std/tests/GH_002992_unwrappable_iter_sent_pairs/test.compile.pass.cpp` | `d21c02ed734f` | fails to compile | the MSVC STL's internal unwrapping, _Unwrapped and _Unwrappable_sentinel_for, in which only its own iterators take part |
| `tests/std/tests/GH_005968_headers_provide_begin_end/test_set.cpp` | `9591e70ee6af` | not run | not a test source |
| `tests/std/tests/P0896R4_ranges_range_machinery/test.cpp` | `8a21ea56d94b` | runs, adapted | static_assert(test_std_container<std::set<int>, std::bidirectional_iterator_tag>()); (const_reference is the bit set's own proxy, so ranges::cbegin, cend, crbegin and crend wrap its iterators in basic_const_iterator; the container's other range accesses are kept) |
| `tests/std/tests/P1206R7_set_from_range/test.cpp` | `60dcf98bbb82` | runs |  |
| `tests/std/tests/P1206R7_set_insert_range/test.cpp` | `b202f774df73` | runs |  |
| `tests/std/tests/P1209R0_erase_if_erase/test.cpp` | `41746f995666` | runs, adapted | const auto s_removed = std::erase_if(s, is_odd{}); (erase_if is xstd's, called qualified as the test calls std's, and the set's keys are std::size_t, which is_odd takes as int; it is still never copied) |
| `tests/std/tests/P1425R4_queue_stack_constructors/test.cpp` | `ec8d6979cbf1` | fails to compile | [set.overview]: the bit set's value_type is its key, std::size_t, so the stacks and queues its iterators deduce hold std::size_t where the test asserts int, and its allocator-extended ones are ill-formed |
| `tests/std/tests/P1614R2_spaceship/test.cpp` | `0abc9beae07c` | runs, adapted | static_assert(nan_s <=> nan_s == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(nan_tp <=> nan_tp == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept) |
| `tests/std/tests/P2286R8_text_formatting_formattable/test.compile.pass.cpp` | `8d9412e48940` | compiles |  |
| `tests/std/tests/P2286R8_text_formatting_range_set/test.cpp` | `1236b0b4932c` | runs, adapted | test_int<CharT>(check, check_exception, adaptor{set{1, 42, 2, -42}}); (the bit set's keys are std::size_t, which -42 is not, and set{...} deduces the standard set, which the adaptor no longer holds) |
| `tests/std/tests/VSO_0000000_instantiate_containers/test.compile.pass.cpp` | `a622586e867b` | compiles, adapted | std::erase_if(value, pr1); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); std::erase_if(value, validating_falsity{}); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); T another3(begin(c), end(c), value.key_comp(), value.get_allocator()); (an inplace set allocates nothing, so it has no allocator to construct another from); T another_no_adl3(+arr, +arr, value.key_comp(), value.get_allocator()); (an inplace set allocates nothing, so it has no allocator to construct another from) |
| `tests/std/tests/VSO_0131167_associative_emplacement_allocations/test.cpp` | `a4ebb2efe195` | runs |  |

## MSVC STL against bit_small_set

- **Pinned:** [https://github.com/microsoft/STL](https://github.com/microsoft/STL) at `7581ffdf333eb8d85f5daf254687a0cc332f9336`.
- **Mappings:** the suite's `test/std-test-suite/msvc-stl-*.toml` for the directories it takes, and `bit-small-set.toml` for the type.
- **Not selected:** 1783 files that do not match `(?<![\\w:])set<int>\|std::set<int>`, left to the standard library.

| test | sha256 | outcome | note |
| :--- | :--- | :--- | :--- |
| `tests/std/tests/Dev09_012361_vector_swap/test.cpp` | `74e51a6c4dfd` | runs |  |
| `tests/std/tests/Dev09_155328_tr1_vector_of_set/test.cpp` | `9916cbb13766` | runs |  |
| `tests/std/tests/Dev10_567556_move_from_empty_list/test.cpp` | `542aa9329fd1` | runs |  |
| `tests/std/tests/Dev10_709168_marking_iterators_as_checked/test.compile.pass.cpp` | `f3e74ee9d94b` | compiles, adapted | STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(stl_checked2 == _Range_verifiable_v<set<int>::const_reverse_iterator>); (the MSVC STL's internal _Range_verifiable_v, true only for the iterators it marks as checked); STATIC_ASSERT(test_unwrappable<set<int>::iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps); STATIC_ASSERT(test_unwrappable<set<int>::const_reverse_iterator, true>()); (the MSVC STL's internal _Unwrappable_v, true only for the iterators it unwraps) |
| `tests/std/tests/Dev10_766948_insert_ambiguity/test.cpp` | `b3b8db5cf157` | runs |  |
| `tests/std/tests/Dev11_0000000_null_forward_iterators/test.cpp` | `ff84b4042960` | runs |  |
| `tests/std/tests/Dev11_0000000_user_defined_literals/test.cpp` | `1147e8aa2c1c` | runs |  |
| `tests/std/tests/Dev11_0019127_singular_iterators/test.cpp` | `9a85688d9936` | runs |  |
| `tests/std/tests/Dev11_0732166_unordered_strong_guarantee/test.cpp` | `f6a41b24cd22` | runs |  |
| `tests/std/tests/GH_001638_dllexport_derived_classes/test.compile.pass.cpp` | `8f5be5f6ee2b` | fails to compile | none of the bit set's: MSVC rejects exporting a class whose base instantiates a static data member template, reported as rhalbersma/xstd-bits#529 |
| `tests/std/tests/GH_002058_debug_iterator_race/test.cpp` | `e3b0bfaffc91` | runs |  |
| `tests/std/tests/GH_002992_unwrappable_iter_sent_pairs/test.compile.pass.cpp` | `d21c02ed734f` | fails to compile | the MSVC STL's internal unwrapping, _Unwrapped and _Unwrappable_sentinel_for, in which only its own iterators take part |
| `tests/std/tests/GH_005968_headers_provide_begin_end/test_set.cpp` | `9591e70ee6af` | not run | not a test source |
| `tests/std/tests/P0896R4_ranges_range_machinery/test.cpp` | `8a21ea56d94b` | runs, adapted | static_assert(test_std_container<std::set<int>, std::bidirectional_iterator_tag>()); (const_reference is the bit set's own proxy, so ranges::cbegin, cend, crbegin and crend wrap its iterators in basic_const_iterator; the container's other range accesses are kept) |
| `tests/std/tests/P1206R7_set_from_range/test.cpp` | `60dcf98bbb82` | runs |  |
| `tests/std/tests/P1206R7_set_insert_range/test.cpp` | `b202f774df73` | runs |  |
| `tests/std/tests/P1209R0_erase_if_erase/test.cpp` | `41746f995666` | runs, adapted | const auto s_removed = std::erase_if(s, is_odd{}); (erase_if is xstd's, called qualified as the test calls std's, and the set's keys are std::size_t, which is_odd takes as int; it is still never copied) |
| `tests/std/tests/P1425R4_queue_stack_constructors/test.cpp` | `ec8d6979cbf1` | fails to compile | [set.overview]: the bit set's value_type is its key, std::size_t, so the stacks and queues its iterators deduce hold std::size_t where the test asserts int, and its allocator-extended ones are ill-formed |
| `tests/std/tests/P1614R2_spaceship/test.cpp` | `0abc9beae07c` | runs, adapted | static_assert(nan_s <=> nan_s == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept); static_assert(nan_tp <=> nan_tp == std::partial_ordering::unordered); (none of ours: MSVC's constant evaluation of a comparison with NaN, DevCom-445462, in the test's std::chrono half; the run-time half is kept) |
| `tests/std/tests/P2286R8_text_formatting_formattable/test.compile.pass.cpp` | `8d9412e48940` | compiles |  |
| `tests/std/tests/P2286R8_text_formatting_range_set/test.cpp` | `1236b0b4932c` | runs, adapted | test_int<CharT>(check, check_exception, adaptor{set{1, 42, 2, -42}}); (the bit set's keys are std::size_t, which -42 is not, and set{...} deduces the standard set, which the adaptor no longer holds) |
| `tests/std/tests/VSO_0000000_instantiate_containers/test.compile.pass.cpp` | `a622586e867b` | compiles, adapted | std::erase_if(value, pr1); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type); std::erase_if(value, validating_falsity{}); (erase_if is xstd's, called qualified as the test calls std's, so that no argument-dependent lookup completes its predicate's type) |
| `tests/std/tests/VSO_0131167_associative_emplacement_allocations/test.cpp` | `a4ebb2efe195` | runs |  |
