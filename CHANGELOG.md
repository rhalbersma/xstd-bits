# Changelog

Each release of xstd-bits, newest first. A version is a tag `vX.Y.Z` matching `project(VERSION)` in
[CMakeLists.txt](CMakeLists.txt); an entry is written from the pull requests merged since the previous tag, grouped
by what a user of the library meets. The numbers are this repository's pull requests.

## 0.5.0 (2026-12-29)

### The sets

- `bit_set`, `bit_small_set` and `bit_inplace_set` store no width: their last block is never empty, so a `bit_set` is a
  count and a `vector`, 32 bytes where it was 40, `==` is defaulted, and `empty()` is no blocks. `end()` stays the end
  through insertions and erasures, as `set`'s does. `extract` gives back no empty blocks past the highest key,
  and `bit_convert` to a sequence takes the set's blocks up to that key (#584).
- `complement(x, n)` returns the keys below `n` that a set does not hold, and `bit_inplace_set<N>` gains `~x`, which
  does the same up to `N`. `bit_set` names no universe, so it has no `~` (#584).
- `pop_front` and `pop_back` are gone from every set, as `std::set` has neither. `front()` and `back()` stay, and
  `bit_for_each` visits the keys as fast as a loop over `front()` and `pop_front()` did (#584).

### Dependencies

- xstd-bits requires xstd-ints 0.6.1, in place of 0.6.0, and xstd-misc 0.5.2, in place of 0.5.1.

### How it is checked

- CI runs on rhalbersma/cpp-ci v0.28.0.

## 0.4.1 (2026-12-28)

- A `bit_vector` built from a measured range wider than `max_size()` throws `std::length_error` before reading an
  element, as libstdc++'s trunk test of `vector<bool>` asks, where it went on reading.
- `bit_lower_bound`, `bit_upper_bound`, `bit_equal_range` and `bit_partition_point` halve the blocks where they scanned
  them: over 100,000 bits they are up to 23 times as fast.
- `bit_transform`, the containers' compound operators and the set operations combine whole blocks through
  `std::transform`, which GCC vectorizes: a transform of 100,000 bits drops from 2.0 to 0.25 µs under GCC.
- `bit_disjoint`, `bit_intersects`, `bit_includes`, `bit_all_of`, `bit_any_of`, `bit_none_of`, `bit_contains` and the
  searches test sixteen blocks at a time, which GCC and Clang vectorize.
- A fold by `std::plus` or `std::bit_xor` is a count.
- `bit_sample` and `bit_shuffle` draw one random number for every two decisions and all but never divide, and
  `bit_sample` over a range takes no branch per `bool`: a sample from 100,000 bits takes about 0.4 ms under GCC, where
  libstdc++'s takes 0.65 ms, and 0.6 ms under Clang, where libc++'s takes 3.1 ms.
- One- and two-block arrays run every algorithm a block at a time in straight-line code.
- A window of at most one block, of any container, takes a short path in the algorithms, with no loop over blocks.
- [Every algorithm, timed](doc/sweep.md) times each of the 101 against the fastest standard form.
- `bit_rotate` turns bits as libc++ turns `vector<bool>`: the shorter side swaps into place, or waits in a 64-block
  buffer while the longer side moves over it, and a range within one block turns by two shifts. Hinnant's rotate of
  100,000 bits by a quarter drops from 9.85 to 0.58 µs under Clang, against libc++'s 1.91 µs, and to 0.71 µs under
  GCC. `bit_valarray`'s `cshift` turns the same way.
- `xstd::ranges::bit_equal` and `bit_mismatch` over two whole containers, and the containers' `<=>`, find their first
  differing block with `memcmp` and grouped scans rather than one block at a time: over 100,000 bits each drops from
  0.36–0.50 to 0.12–0.14 µs, level with `memcmp`.
- `bit_find`, `bit_find_last` and `bit_count` over a window read its blocks as stored, and the searches test eight
  blocks at a time, so the compiler vectorizes them: a find over 100,000 bits drops from 0.84 to 0.11 µs.
- `bit_swap_ranges` trades whole blocks as stored, and where each block of one side straddles two of the other,
  combines a chunk of them at a time: 3.2 µs falls to 0.34 µs where the blocks line up and to 0.68 µs where they
  straddle.
- `bit_copy`, `bit_copy_backward`, `bit_move`, `bit_move_backward`, `bit_shift_left` and `bit_shift_right` write whole
  blocks in one pass, each built from the two source blocks it straddles, and pass overlapping blocks through a chunk
  read whole first. `bit_reverse` and `bit_reverse_copy` reverse whole blocks: a reverse of 100,000 bits drops from
  5.6 to 1.4 µs.
- `bit_equal`, `bit_mismatch` and `bit_lexicographical_compare_three_way` over windows compare blocks as stored, eight
  at a time: an equal over 100,000 bits drops from 3.6 to 0.17 µs under Clang.
- `bit_search` tests a block's worth of starting positions at once, from 311 to 12.5 µs, and `bit_search_n` skips the
  blocks with no aligned lane a run would need, from 209 to 0.19 µs.
- Where whole blocks line up, the copies hand the middle to `std::ranges::copy` and the comparisons to
  `std::ranges::equal`, over stretches that double, so the standard libraries' `memmove` and `memcmp` run it: a copy of
  100,000 bits drops from 0.19 to 0.09 µs and an equal from 0.18 to 0.13 µs, level with `boost::dynamic_bitset`.
- A copy or shift within one container by less than a word moves its blocks in one loop at a constant offset, which
  vectorizes: `bit_shift_right` by 37 of 100,000 bits drops from 0.82 to 0.21 µs under Clang. Insertion and erasure
  move their gaps, and `bit_for_each` and its kin walk their windows, a whole block at a time between masked ends.
- The bit sets' `<<=` and `>>=` by less than a word build each block from itself and its neighbour, which vectorizes:
  `<<= 37` over 100,000 bits drops from 0.57 to 0.31 µs under Clang.
- `any`, `all` and `none` over a window mask its two end blocks and hand the blocks between to `std::ranges::any_of`:
  over 100,000 bits, from 1.2–2.2 to 0.33–0.50 µs.
- `bit_equal` over aligned windows compares every whole block in one `std::ranges::equal`, and a copy or comparison
  that ends where both containers end takes the last block as stored, its unused bits being clear on both sides: over
  100,000 bits, `bit_equal` drops from 125 to 110 ns and `bit_copy` from 88 to 80 ns, level with `boost::dynamic_bitset`.
- Hinnant's benchmark reports median times at x86-64-v4, libstdc++ built by GCC and libc++ by Clang, and
  retests his two claims at x86-64-v2, his 2012 machine's level, and at x86-64-v4: the generic algorithms pessimize
  libstdc++'s packed `vector<bool>`, and libc++'s, which carries his word-wise algorithms, exploits it. His 2012 ratios
  stand beside today's, and `bit_vector` is retested through the standard algorithms and through the `bit_` ones.
- Hinnant's benchmark gains a `boost::dynamic_bitset` column, its tests translated to the members that do their work.
- CI runs cpp-ci v0.27.1, which leaves out a test whose every input is what it was when the test last passed. The
  weekly run on `main` still builds and runs them all.

## 0.4.0 (2026-12-25)

### The sets

- A set has `<<`, `>>`, `<<=` and `>>=` only where its key takes a count, `key + n` giving a key again. Sets of
  integers keep them. A set of enumerators or of strong indices without that sum loses them, and shifts by name with
  `xstd::shl` and `xstd::shr`, which take every key type as before.

### Dependencies

- xstd-bits requires xstd-ints 0.6.0, in place of 0.5.1, and xstd-misc 0.5.1, in place of 0.3.0.
- CMake 4.2 is the oldest version that builds it, in place of 3.28.

### How it is checked

- The standard libraries' own suites run at their trunk (#577).
- The tests take Boost.Int128 as Boost 1.93.0 ships it.
- CI runs on rhalbersma/cpp-ci v0.26.0, whose GCC legs run in a Debian testing container.

## 0.3.0 (2026-12-19)

### The algorithms: `<xstd/bits/bit_algorithm.hpp>`

- `bit_for_each`, `bit_find_if`, `bit_equal`, `bit_lexicographical_compare_three_way`, `bit_includes`,
  `bit_intersects` and `bit_disjoint` take ranges of a set's iterators, in the `ranges::` iterator-sentinel shape and
  the classic one, read 64 positions at a time (#574).
- The four set operations write through an output iterator, as their counterparts do, over two ranges of keys or two
  whole sets, returning `set_union_result` and its siblings, or the output iterator from the classic form. The forms
  returning a set stay (#574).
- `bit_includes`, `bit_intersects` and `bit_disjoint` compare two sets over different blocks or storages, under the
  rule `bit_equal` has (#574).
- **[alg.nonmodifying] complete:** `bit_contains`, `bit_for_each_n`, `bit_find_if_not`, `bit_find_last_if`,
  `bit_find_last_if_not`, `bit_find_end`, `bit_find_first_of`, `bit_adjacent_find`, `bit_count_if`,
  `bit_is_permutation`, `bit_search`, `bit_search_n`, `bit_starts_with`, `bit_ends_with` and the six folds, each in
  every shape the standard gives it (#574). A predicate over a sequence is asked about each `bool` once and the answer
  found a block at a time; over a set it, and a fold, take each key.
- **[alg.modifying.operations] complete:** `bit_copy_n`, `bit_copy_if`, `bit_move_backward`, `bit_replace`,
  `bit_replace_if`, `bit_replace_copy`, `bit_replace_copy_if`, `bit_fill_n`, `bit_generate`, `bit_generate_n`,
  `bit_remove`, `bit_remove_if`, `bit_remove_copy`, `bit_remove_copy_if`, `bit_unique`, `bit_unique_copy`,
  `bit_sample` and `bit_shuffle`, each in every shape the standard gives it (#574). A predicate is asked about each
  `bool` once, and what remains of a removal or a `unique` is counted and written a block at a time. `bit_sample` and
  `bit_shuffle` give every outcome the same chance, but not the draws `std::ranges::sample` and `std::ranges::shuffle`
  make from the same generator.
- **The rest of `[alg.sorting]` over a sequence,** a block at a time where the work allows, each in the range, the
  iterator-sentinel and the classic shape:
  - `bit_partial_sort_copy`, `bit_is_sorted_until`, `bit_partition_copy` and `bit_merge`;
  - the binary searches `bit_lower_bound`, `bit_upper_bound`, `bit_equal_range` and `bit_binary_search`, each a
    search for the first `true`;
  - the heap operations `bit_push_heap`, `bit_pop_heap`, `bit_is_heap` and `bit_is_heap_until`;
  - `bit_min_element`, `bit_max_element` and `bit_minmax_element`, and `bit_min`, `bit_max` and `bit_minmax`, which
    take a range alone;
  - `bit_next_permutation` and `bit_prev_permutation` (#574).
- **[alg.sorting] complete:** `bit_stable_sort`, `bit_partial_sort`, `bit_nth_element`, `bit_inplace_merge` and
  `bit_sort_heap` sort, `bit_stable_partition` and `bit_make_heap` partition, and `bit_lexicographical_compare` asks
  the three-way comparison, each in every shape the standard gives it (#574). Over bools a sort or a partition meets
  each one's postcondition, at O(`N`/`D`) whatever the middle.

### Dependencies

- xstd-bits requires xstd-ints 0.5.1, whose `uabs` takes over from `unsigned_abs` in the shifts by a signed count (#572).

## 0.2.0 (2026-12-16)

- **Breaking:** xstd-bits requires xstd-ints 0.4.0 and xstd-misc 0.3.0, and the supplied project fetches them at
  those tags (#569). The kernels count, rank and select bits through xstd-ints' `xstd::ranges` overloads, which
  answer in `std::size_t`, so a set's positions stay unsigned throughout.
- **Breaking:** a `std::span` of dynamic extent reports `std::dynamic_extent` as its width, and the `blocks_extent`
  constant is gone. `static_capacity()` is declared only by the owners that have a static capacity (#566).
- On a big-endian target, `bit_convert` to a word wider than a block reads the blocks as the word's value, as on a
  little-endian one (#557).
- Android, iOS and s390x run, and the canary runs weekly (#551). CI runs on rhalbersma/cpp-ci v0.22.0 (#568, #569).

## 0.1.1 (2026-12-11)

- **Boost.Container and ContainerHash are opt-in,** as Boost.Hash2 is (#549). The target links neither. Below C++26,
  the inplace column holds its blocks in Boost's `static_vector` only for a consumer who includes its headers and links
  `Boost::container`, and the umbrellas include the column under `__cpp_lib_inplace_vector`. The ContainerHash traits
  move into each family's opt-in `container_hash.hpp`.
- **A set's one-key operators take any key no integer passes for,** such as a strong index over a position, not
  enumerations alone (#548). Integer keys still meet no key as a set.
- The supplied project fetches xstd-ints and xstd-misc at their v0.2.4 and v0.2.2 tags (#550).
- The nightly canary reports how its dispatched runs ended, in one issue labelled `canary` kept open while any of them
  fails (#550).
- CI runs on rhalbersma/cpp-ci v0.18.0 (#550).

## 0.1.0 (2026-12-09)

The first release: packed bit containers that each speak the vocabulary of the standard container they pack. There
are three readings of a block of bits, and each comes at a fixed width, within an inline capacity and at a run-time
width:
- the set, read as `std::set<std::size_t>`;
- the sequence, read as `std::vector<bool>`;
- the valarray, read as `std::valarray<bool>`.

Views read bits someone else owns, and the `std::ranges` algorithms over them run a block at a time.

It needs a C++23 compiler, and CMake 3.30 or later for the supplied CMake project. It also needs:
- xstd-ints 0.2.2 or later and xstd-misc 0.2.0 or later. The supplied project fetches their v0.2.3 and v0.2.1 tags
  (#531, #544, #545);
- Boost.Hash2, only for the opt-in hash headers, which no umbrella includes;
- Boost.Container, where the standard library has no `std::inplace_vector`.

### The sequences: `<xstd/bits/bit_array.hpp>`, `<xstd/bits/bit_inplace_vector.hpp>` and `<xstd/bits/bit_vector.hpp>`

- `bit_array<N>`, `bit_inplace_vector<N>` and `bit_vector` answer `std::array<bool, N>`'s,
  `std::inplace_vector<bool, N>`'s and `std::vector<bool>`'s synopses line for line. Each has the standard's
  constructors and deduction guides (#231, #260, #501). They depart only where a bit forces it: no nodes, a proxy
  reference, and iterators that outlive a reallocation (#183).
- **Exception guarantees:** an inplace vector gives the standard's overflow guarantees (#276). Erasing never allocates
  (#306). Copy and move assignment and `append` give the strong guarantee (#315, #316). Insertion happens in place
  where the capacity holds the growth (#445), and growth goes through the storage's own `resize` (#450).
- `basic_bit_vector<Blocks>` takes any `bit_storage` as its block container, as `std::flat_set` takes its container:
  a `std::pmr::vector`, Boost's `small_vector` or one of your own (#497).
- `bit_array` is a structural type at widths its blocks fill, so it can be a template argument (#288, #289). Size-like
  members that the type fixes are `static` `integral_constant`s (#335).
- Each family has erasure and hashing, and `bit_array` the tuple interface and `to_bit_array` (#472).

### The sets: `<xstd/bits/bit_set.hpp>`

- `bit_fixed_set<N>`, `bit_inplace_set<N>` and `bit_set` answer `std::set<std::size_t>`'s synopsis, with its
  comparators (#259, #336).
  - Lookups are total over the key type, as they are on `std::set` (#90).
  - Inserting a value that is no key is refused, at every width (#361).
  - A shift truncates at `max_size()` (#303).
- **Keys of your own:** any unsigned integer, or a signed range through an offset mapping, can be the key, through a
  `bit_key_mapping` and the `basic_` forms (#344, #351).
  - `bit_enum_set<Enum>` is keyed by an enumeration's listed values (#346).
  - `bit_flag_set<Mask, N>` is keyed by a bitmask type's one-bit values and converts to and from the mask (#347,
    #350, #355, #356). It is checked against every bitmask type the standard defines (#358).
- **Set algebra:** the sets have an integer's bitwise operators, with checked named members beside them (#505).
  Containment and overlap are algorithms, below.
- A fixed-width set is packed with one PEXT per block (#514).
- `basic_bit_set` takes any `bit_storage`, as the vectors do (#497).

### The valarrays: `<xstd/bits/bit_valarray.hpp>`

- `bit_fixed_valarray<N>`, `bit_inplace_valarray<N>` and `bit_valarray` answer `std::valarray<bool>`: the
  elementwise operators `std::bitset`'s were, a row combined whole (#391).
- `[valarray.sub]`'s four subscripts and their helper arrays are here (#418). Selectors and masks also reach a
  `std::valarray` (#526).

### The views: `<xstd/bits/bit_span.hpp>` and `bit_set_view`

- `bit_span` and `bit_subspan` read bits another object holds as a sequence, whole or from any bit offset. A width can
  be carried in the type: `first<Count>`, `last<Count>` and `subspan<Offset, Count>` (#221, #226).
- `bit_set_view` reads them as a set (#221, #243).
- The views convert, combine and compare as `std::span` and `std::string_view` do (#384).

### The algorithms and iterator operations: `<xstd/bits/bit_algorithm.hpp>` and `<xstd/bits/bit_iterator.hpp>`

- The algorithms sit outside the containers and work a block at a time, each named after the `std::ranges` algorithm
  whose arguments and result it takes, in `xstd::ranges` with a `bit_` prefix (#387, #471). That covers:
  - the searches and quantifiers;
  - the copy family, `bit_fill`, `bit_sort` and `bit_partition`;
  - `bit_rotate`, `bit_reverse` and the shifts (#352, #417);
  - `bit_equal` and the three-way comparison, across block types and storages (#381);
  - `bit_find_if` (#512).
- **Every shape:** each sequence algorithm also takes an iterator and a sentinel in `xstd::ranges`, and has the classic
  `<algorithm>` form in `xstd`, as `xstd::bit_copy(first, last, out)`. `bit_reverse`, `bit_rotate` and the shifts take
  a window, and `bit_mismatch` compares any two sequences a block at a time (#535). Every walk over a window reads
  and writes whole aligned blocks between a masked head and tail (#537).
- **Over two sets:** `bit_includes`, `bit_intersects` and `bit_disjoint`, and the four set operations, which return a
  set (#394, #395).
- **Iterator operations:** `bit_advance`, `bit_next`, `bit_prev` and `bit_distance` step a sequence by offset, and a
  set by select and rank, a block at a time (#417, #469).

### Conversions: `<xstd/bits/bit.hpp>` and `<xstd/bits/ext/boost/dynamic_bitset.hpp>`

- `bit_convert` moves the positions of any bit storage into any other, at any two widths (#326, #419). Narrowing a
  run-time width into a fixed one throws `std::overflow_error` for a position that does not fit.
- `std::bitset` and `boost::dynamic_bitset` interoperate through `bit_convert` rather than being read in place (#321).
- `bit_compress`, `bit_expand` and `has_single_bit` work over owners of any width, as `[bit.permute]` and
  `[bit.pow.two]` have them (#510).

### Concepts, type traits, function objects and tags

- `<xstd/bits/bit_concepts.hpp>` and `<xstd/bits/bit_type_traits.hpp>` give every concept and transformation a header
  of its own (#363). `bit_convertible_to` is the one public conversion concept (#370).
- **Choosing the block:** `bit_least`, `bit_fast` and `bit_align` choose it by type transformation (#354).
  `bit_rebind` and `bit_resize` change an owner's block and a fixed owner's width (#372).
- Every concept and type trait is cv-transparent, as xstd-ints' are, and volatile storage is refused at the constraint
  (#443, #447).
- **`<xstd/bits/bit_functional.hpp>`:**
  - `<functional>`'s comparisons work across block types and storages (#461).
  - `xstd::hash` hashes a container as its standard model, through Boost.Hash2, and `std::hash` is built on it (#365,
    #366, #368).
  - `bit_hash` and `bit_digest` hash the packed bits, and avalanche as `xstd::hash` does (#463).
  - Hashing is opt-in: `std::hash` and the `hash_append` hooks come with each family's `hash.hpp`, and `bit_hash` and
    `bit_digest` with their own headers. No umbrella includes them, and only they need Boost.Hash2 (#542).
- **Tags:** `from_blocks` reads an argument's blocks as bits. `indeterminate` leaves a fixed owner's blocks unwritten
  for a later assignment (#505).

### `<xstd/bits/ext/boost.hpp>`

- `bit_small_set<N>`, `bit_small_vector<N>` and `bit_small_valarray<N>` keep up to `N` bits inline in Boost's
  `small_vector` and the rest on the heap (#214, #472).

### Platforms

GCC 15, 16 and trunk; Clang 22, 23 and trunk, with libstdc++ and with libc++; Apple Clang from Xcode 16.4 and 26.6; MSVC
and clang-cl on Visual Studio 2022, 2026 and 2026 Preview. Also MinGW 15 and 16, Emscripten for wasm32, i686 (#398),
and big-endian s390x under QEMU (#495). A test builds the library under `-fno-exceptions`, where every throw aborts
(#511), and a hardened release keeps the preconditions a hardened standard library checks (#446). The README's matrix gives the exact versions.

### How it is checked

- **Spec and audit:** each counterpart's clauses are read one declaration at a time into spec tests, including the
  uses that must be rejected (#269–#278, #308). The paragraphs are audited in CI (#279–#282).
- **Standard library suites:** libc++'s, libstdc++'s and the MSVC STL's own tests run against the vectors and the sets
  (#501, #519–#527, #531, #533).
  - They found three library bugs, each fixed where it was found.
  - GCC trunk's tests run weekly as an early warning (#525).
- **Mutation testing:** every mutant of `bit_algorithm/` and of the block storage is killed or listed with its reason
  (#455, #516, #518).
- **Fuzzing and allocation failure:** differential fuzzing against the standard models (#304), and every modifier's
  exception guarantee tested with a refusing allocator (#295).
- **Codegen:** the assembly the block kernels compile to is checked (#509).
- **Layering and coverage:** every public header builds alone (#514, #517), and line and branch coverage holds at 100%
  (#60).
- **Reference:** every public entity is specified in a reference, published as a site (#475–#477).
- **CI:** runs on rhalbersma/cpp-ci v0.17.0, whose CodeQL analyses each public header on its own (#545).
