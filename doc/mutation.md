# Mutation testing

Coverage shows every line runs and the audits show every paragraph is cited; neither shows that a test would fail if
the code were wrong. [`tools/mutate.py`](../tools/mutate.py) measures that. It changes one operator, literal or call
at one site of one header, builds the tests that depend on that header against the change, and runs them, the
header's own mirrored test first. A test that fails, times out, or rejects the change at compile time kills the
mutant. A mutant every dependent test passes survived: either a test is missing, or the change cannot alter what
the code does. This page records the second kind.

## Running it

The tool reads a configured and built Ninja tree of this repository, with `BUILD_TESTING` and
`CMAKE_EXPORT_COMPILE_COMMANDS` on, and leaves the checkout untouched: each mutant is compiled into a private copy of
`include/` with the build's own compile and link commands.

```sh
cmake -S . -B build/mutate -G Ninja -DCMAKE_CXX_COMPILER=clang++-22 -DCMAKE_CXX_FLAGS=--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15 \
      -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS_DEBUG=-O0 -DXSTD_BITS_WARNINGS_AS_ERRORS=OFF -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build/mutate
python3 tools/mutate.py $(cd include && find xstd/bits/bit_algorithm xstd/bits/bit_iterator -name '*.hpp') --build build/mutate --output mutants.json
```

`--list` prints the mutants without building anything. `--lines`, `--operators` and `--tests` narrow a run to one
site, one kind of change or some of the tests. `--resume` takes the verdicts an earlier `--output` reached and
decides the rest, and `--limit` decides only that many, so a long run can be split. `--max-targets` stops a mutant after
that many of the targets that depend on its header, the likeliest to catch it first. A survivor records how many it
passed, and a later `--resume` run with a higher cap, or none, widens it from there rather than from the start. Warnings are off as errors
because a mutant that only trips a warning has not been caught by a test.

Only executables CTest runs with no arguments and the default pass rule are run. The hardened preconditions, a
death test handed the violation to commit, are not.

## Scope

`include/xstd/bits/bit_algorithm/` and `include/xstd/bits/bit_iterator/`, 1080 mutants. Every dependent test was run
against each survivor.

The block kernels under `include/xstd/bits/detail/`, 330 mutants over 24 headers: the gathers, scatters and masks the
valarray's subscripts and the `[bit.permute]` functions build on, the block walks, shifts and intrinsics, and the
comparisons. [`tools/mutate-kernels.sh`](../tools/mutate-kernels.sh) runs them as the weekly workflow does. Two
things set them apart from the folders above:

- **They branch on the instruction set.** `intrinsic.hpp` expands a block into bools with one AVX-512BW store, a PDEP
  per byte where PDEP is fast, or a table, and `compressed.hpp` and `expanded.hpp` skip a full mask only where no
  instruction permutes bits. A build for the machine at hand compiles in one of those paths, so the kernels are built
  with `XSTD_BITS_TEST_ARCH` set to a level instead: `x86-64-v3` compiles in every path but the portable one, and
  `x86-64` compiles in that one. The AVX-512 store has no operator to mutate.
- **Each is run against the tests that call it.** A kernel header reaches some 200 tests, most of which only include
  it; run against all of them, a survivor costs hours. Each group of headers is run against the tests that killed one
  of its mutants, so a survivor there is a gap in those tests or a mutant listed below.

`include/xstd/bits/detail/bit_block_container.hpp`, the storage under every container, 623 mutants. It reaches some
150 tests, and its own test takes most of a minute to build, so like the kernels it is run against the 21 tests that
killed one of its mutants, in a weekly job of its own, `storage` in [`mutation.yml`](../.github/workflows/mutation.yml),
which names them. Most of those listed below change a branch that only the type selects, or a value no caller reads.

The algorithms over windows, `blit.hpp`, `mismatch_in_blocks.hpp` and `rotate.hpp` under `include/xstd/bits/detail/`,
474 mutants: what copies, swaps, shifts, turns and compares a run of whole blocks between two masked ends. They are run
against the 13 tests that killed one of their mutants, in the job `windows`, built for `x86-64-v3` as the kernels are.

## Equivalent mutants

Each row is a mutant that survived every dependent test because it cannot change what the code computes, and the
reason why. The tool fails on a survivor missing from this table, and on a row whose mutant a test now kills or that
the code no longer contains. A row names its mutant by the text of its line, which of the header's lines with that text it is, and its column
in that text, so an edit to the line, or a new line with the same text above it, brings the mutant back for review.

| header | line | occurrence | column | mutation | reason |
| :--- | :--- | ---: | ---: | :--- | :--- |
| `xstd/bits/bit_iterator/detail/bit_advance.hpp` | `auto const bound                 = 0 < n ? bits::detail::storage_access::iterated_bits(it).size() : bits::detail::first_key_position(it);` | 1 | 38 | `<` → `<=` | At `n == 0` only, where `advance_keys` returns `n` before it reads the bound. |
| `xstd/bits/bit_algorithm/bit_adjacent_find.hpp` | `auto const i  = bits::detail::match_bools(c, p, c, p + 1UZ, n - 1UZ);` | 1 | 65 | `1UZ` → `0UZ` | The extra position answers only where no earlier one does, and both its answers, `n - 1` and `n`, become the end. |
| `xstd/bits/bit_algorithm/bit_copy_n.hpp` | `if (n <= 0) {` | 1 | 7 | `<=` → `<` | At `n == 0` only, where the copy below copies nothing. |
| `xstd/bits/bit_algorithm/bit_count_if.hpp` | `bits::detail::walk<false>(r, tally);` | 1 | 20 | `false` → `true` | Walks the keys downward, and the count does not depend on their order. |
| `xstd/bits/bit_algorithm/bit_fill_n.hpp` | `if (n > 0) {` | 1 | 7 | `>` → `>=` | At `n == 0` only, where there is nothing to fill. |
| `xstd/bits/bit_algorithm/bit_find_end.hpp` | `for (auto k = n1 - n2, N = n1 - n2 + 1UZ; k < N; --k) {` | 1 | 31 | `-` → `+` | Raises the bound above every start; the countdown from `n1 - n2` still ends by wrapping to the maximum. |
| `xstd/bits/bit_algorithm/bit_generate_n.hpp` | `if (n > 0) {` | 1 | 7 | `>` → `>=` | At `n == 0` only, where there is nothing to generate. |
| `xstd/bits/bit_algorithm/bit_mismatch.hpp` | `return n1 <= n2 ? bits::detail::first_mismatch(storage_access::bits(r1), storage_access::bits(r2), n1) : bits::detail::first_mismatch(storage_access::bits(r2), storage_access::bits(r1), n2);` | 1 | 11 | `<=` → `<` | At `n1 == n2` only, where both arms call `first_mismatch` on storages of one size, which XORs them block by block and so does not depend on their order. |
| `xstd/bits/bit_algorithm/bit_mismatch.hpp` | `auto const [in1, in2] = xstd::ranges::bit_mismatch(first1, last1, first2, first2 + (last1 - first1));` | 1 | 82 | `+` → `-` | The second window's width wraps to more than the first's, which is the shorter and decides. |
| `xstd/bits/bit_algorithm/bit_pop_heap.hpp` | `if (n > 1UZ) {` | 1 | 7 | `>` → `>=` | At `n == 1` only, where the one element is swapped with itself. |
| `xstd/bits/bit_algorithm/bit_pop_heap.hpp` | `if (n > 1UZ) {` | 1 | 9 | `1UZ` → `0UZ` | At `n == 1` only, where the one element is swapped with itself. |
| `xstd/bits/bit_algorithm/bit_pop_heap.hpp` | `for (auto child = 1UZ; not value and child < len; child = (2UZ * hole) + 1UZ) {` | 1 | 19 | `1UZ` → `0UZ` | Starts at the root itself: a true root moves onto itself and the next child is 1, and a false root heads a heap of no trues. |
| `xstd/bits/bit_algorithm/bit_reverse.hpp` | `if (s == 0UZ and len == c.size()) {` | 1 | 7 | `==` → `!=` | Never holds, as `s + len` is at most the size, and `reverse_bools` writes what the storage's own reversal does. |
| `xstd/bits/bit_algorithm/bit_reverse.hpp` | `if (s == 0UZ and len == c.size()) {` | 1 | 10 | `0UZ` → `1UZ` | Never holds, as `s + len` is at most the size, and `reverse_bools` writes what the storage's own reversal does. |
| `xstd/bits/bit_algorithm/bit_sample.hpp` | `auto const need = n <= 0 ? 0UZ : std::ranges::min(static_cast<std::size_t>(n), len);` | 1 | 21 | `<=` → `<` | At `n == 0` only, where the minimum with `len` is zero too. |
| `xstd/bits/bit_algorithm/bit_swap_ranges.hpp` | `return xstd::ranges::bit_swap_ranges(first1, last1, first2, first2 + (last1 - first1)).in2;` | 1 | 68 | `+` → `-` | The second window's width wraps to more than the first's, which is the shorter and decides. |
| `xstd/bits/bit_algorithm/detail/heap.hpp` | `for (auto p = 0UZ; (2UZ * p) + 1UZ < len; p += parents) {` | 1 | 32 | `1UZ` → `0UZ` | Adds at most one chunk, of no children, whose mask is empty. |
| `xstd/bits/bit_algorithm/detail/heap.hpp` | `for (auto p = 0UZ; (2UZ * p) + 1UZ < len; p += parents) {` | 1 | 36 | `<` → `<=` | Adds at most one chunk, of no children, whose mask is empty. |
| `xstd/bits/bit_algorithm/detail/permutation.hpp` | `c.set(s, len - last - 1UZ, low);` | 1 | 23 | `1UZ` → `0UZ` | The one position more is set again by the next line. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `if (widest_pair < a or widest_pair < b) {` | 1 | 17 | `<` → `<=` | At the limit itself only, where the product still fits; one word or two draw as uniformly. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `if (widest_pair < a or widest_pair < b) {` | 1 | 21 | `or` → `and` | The two bounds differ by one, so only at the limit does one pass it alone, and that product still fits. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `if (widest_pair < a or widest_pair < b) {` | 1 | 36 | `<` → `<=` | At the limit itself only, where the product still fits; one word or two draw as uniformly. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `if (residue >= product or residue >= (std::uint64_t{0} - product) % product) {` | 1 | 13 | `>=` → `>` | At `residue == product` only, which is above the remainder modulo `product`, so the second test holds. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `auto const minority   = std::ranges::min(count, len - count);` | 1 | 38 | `min(` → `max(` | Places the majority and complements it: more draws, and each arrangement as likely. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `auto const minority   = std::ranges::min(count, len - count);` | 1 | 53 | `-` → `+` | Always places the ones themselves: perhaps more draws, and each arrangement as likely. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `auto const upper = K == 1UZ ? Block{} : static_cast<Block>(Block{} - static_cast<Block>(at / digits));` | 1 | 25 | `1UZ` → `0UZ` | At `K == 1` every position is in block zero, so the other arm gives zero as well. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `auto const minority = std::ranges::min(ones, len - ones);` | 1 | 36 | `min(` → `max(` | Places the majority in the other bool: more draws, and each arrangement as likely. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `auto const minority = std::ranges::min(ones, len - ones);` | 1 | 50 | `-` → `+` | Always places the ones themselves: perhaps more draws, and each arrangement as likely. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `auto spare     = 0UZ;` | 1 | 18 | `0UZ` → `1UZ` | Overwritten before its first use, as there is no spare at the start. |
| `xstd/bits/bit_algorithm/detail/random.hpp` | `} else if (left == 1UZ) {` | 1 | 20 | `1UZ` → `0UZ` | At the last position only, where draws below 1 and below 0 both give 0 and the spare is never used. |
| `xstd/bits/detail/blit.hpp` | `} else if constexpr (static_cast<std::size_t>(xstd::numeric_limits<Block>::digits) <= Bits::bits_per_block) {` | 1 | 84 | `<=` → `<` | At equal widths only, where the loop below runs once and shifts the one block by zero. |
| `xstd/bits/detail/blit.hpp` | `if (before(to.data(), from.data() + from.size()) and before(from.data(), to.data() + to.size())) {` | 1 | 35 | `+` → `-` | Both returns give the same address; the overlap test only picks the form the compiler sees through. |
| `xstd/bits/detail/blit.hpp` | `if (before(to.data(), from.data() + from.size()) and before(from.data(), to.data() + to.size())) {` | 1 | 50 | `and` → `or` | Both returns give the same address; the overlap test only picks the form the compiler sees through. |
| `xstd/bits/detail/blit.hpp` | `if (before(to.data(), from.data() + from.size()) and before(from.data(), to.data() + to.size())) {` | 1 | 84 | `+` → `-` | Both returns give the same address; the overlap test only picks the form the compiler sees through. |
| `xstd/bits/detail/blit.hpp` | `auto const to_ends = shift == 0UZ and rest != 0UZ and d + len == dst.size() and s + len == src.size();` | 1 | 44 | `!=` → `==` | Sends a rest of one bit, or none, the other way: the masked tail writes what the whole block does, and a rest of zero adds no block. |
| `xstd/bits/detail/blit.hpp` | `auto const to_ends = shift == 0UZ and rest != 0UZ and d + len == dst.size() and s + len == src.size();` | 1 | 47 | `0UZ` → `1UZ` | Sends a rest of one bit, or none, the other way: the masked tail writes what the whole block does, and a rest of zero adds no block. |
| `xstd/bits/detail/blit.hpp` | `auto const to_ends = shift == 0UZ and rest != 0UZ and d + len == dst.size() and s + len == src.size();` | 1 | 57 | `+` → `-` | The condition then never holds past a width, so the masked tail writes what the whole block would. |
| `xstd/bits/detail/blit.hpp` | `auto const to_ends = shift == 0UZ and rest != 0UZ and d + len == dst.size() and s + len == src.size();` | 1 | 83 | `+` → `-` | The condition then never holds past a width, so the masked tail writes what the whole block would. |
| `xstd/bits/detail/blit.hpp` | `auto const whole   = ((len - head) + (to_ends ? digits - 1UZ : 0UZ)) / digits;` | 1 | 58 | `1UZ` → `0UZ` | Read only where the rest is at least one bit, which rounds up with `digits` as with `digits - 1`. |
| `xstd/bits/detail/blit.hpp` | `auto const tail    = to_ends ? 0UZ : rest;` | 1 | 32 | `0UZ` → `1UZ` | Writes the last bit a second time, with the value it has. |
| `xstd/bits/detail/blit.hpp` | `copy_blocks<Backward, block_type>(dst.blocks().subspan((d + head) / digits, whole), src.blocks().subspan((s + head) / digits, whole + static_cast<std::size_t>(shift != 0UZ)), shift);` | 1 | 133 | `+` → `-` | The length of the source span serves only the overlap test, whose two returns give the same address. |
| `xstd/bits/detail/blit.hpp` | `if (std::remove_cvref_t<Dst>::bits_per_block < len) {` | 1 | 46 | `<` → `<=` | At exactly one block only, where both routes write the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (digits < len) {` | 1 | 12 | `<` → `<=` | At exactly one block only, where both routes write the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (len > 2UZ * digits) {` | 1 | 9 | `>` → `>=` | Moves the width from which whole blocks are reversed, a threshold between two routes to the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (len > 2UZ * digits) {` | 1 | 15 | `*` → `+` | Moves the width from which whole blocks are reversed, a threshold between two routes to the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (from < s) {` | 1 | 10 | `<` → `<=` | At `from == s` only, where the window is copied onto itself. |
| `xstd/bits/detail/blit.hpp` | `} else if (s < from) {` | 1 | 14 | `<` → `<=` | At `from == s` only, where the window is copied onto itself. |
| `xstd/bits/detail/blit.hpp` | `while (hi - lo > digits) {` | 1 | 16 | `>` → `>=` | At exactly one block only, which then trades its halves instead of reversing at once. |
| `xstd/bits/detail/blit.hpp` | `std::ranges::for_each(std::views::iota(0UZ, (whole + chunk - 1UZ) / chunk), [&](std::size_t c) -> void {` | 1 | 62 | `1UZ` → `0UZ` | An extra pass where `whole` is a multiple of `chunk`, of no blocks, which keeps `previous`. |
| `xstd/bits/detail/blit.hpp` | `if (step < len) {` | 1 | 10 | `<` → `<=` | At exactly one block only, where both routes write the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (s == 0UZ and len == c.size()) {` | 1 | 7 | `==` → `!=` | The storage's own shift is a shortcut for the whole window; the window's shift moves the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (s == 0UZ and len == c.size()) {` | 1 | 10 | `0UZ` → `1UZ` | The storage's own shift is a shortcut for the whole window; the window's shift moves the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (len <= bits_type::bits_per_block) {` | 1 | 9 | `<=` → `<` | At exactly one block only, where copying the window along itself and clearing the rest gives the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (s == 0UZ and len == c.size()) {` | 2 | 7 | `==` → `!=` | The storage's own shift is a shortcut for the whole window; the window's shift moves the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (s == 0UZ and len == c.size()) {` | 2 | 10 | `0UZ` → `1UZ` | The storage's own shift is a shortcut for the whole window; the window's shift moves the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (len <= bits_type::bits_per_block) {` | 2 | 9 | `<=` → `<` | At exactly one block only, where copying the window along itself and clearing the rest gives the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (bits_type::bits_per_block < len) {` | 1 | 31 | `<` → `<=` | At exactly one block only, where both routes write the same bits. |
| `xstd/bits/detail/blit.hpp` | `if (bits_type::bits_per_block < len) {` | 2 | 31 | `<` → `<=` | At exactly one block only, where both routes write the same bits. |
| `xstd/bits/detail/rotate.hpp` | `constexpr auto capacity = blocks * digits;` | 1 | 34 | `*` → `+` | A smaller buffer swaps more often before a side fits it, and ends in the same order. |
| `xstd/bits/detail/rotate.hpp` | `while (first < middle and middle < last) {` | 1 | 14 | `<` → `<=` | The loop is entered only with a turn of no bools on one side, which copies the other onto itself. |
| `xstd/bits/detail/rotate.hpp` | `while (first < middle and middle < last) {` | 1 | 23 | `and` → `or` | The loop is entered only with a turn of no bools on one side, which copies the other onto itself. |
| `xstd/bits/detail/rotate.hpp` | `while (first < middle and middle < last) {` | 1 | 34 | `<` → `<=` | The loop is entered only with a turn of no bools on one side, which copies the other onto itself. |
| `xstd/bits/detail/rotate.hpp` | `if (left <= right) {` | 1 | 10 | `<=` → `<` | At two sides alike only, where either may be the one that moves. |
| `xstd/bits/detail/rotate.hpp` | `if (left <= capacity) {` | 1 | 10 | `<=` → `<` | At a side that just fills the buffer only, which the swap route turns as well. |
| `xstd/bits/detail/rotate.hpp` | `if (right <= capacity) {` | 1 | 11 | `<=` → `<` | At a side that just fills the buffer only, which the swap route turns as well. |
| `xstd/bits/detail/mismatch_in_blocks.hpp` | `for (; k + group <= whole; k += group) {` | 1 | 18 | `<=` → `<` | Leaves a last full group to the loop over single blocks, which finds the same one. |
| `xstd/bits/detail/mismatch_in_blocks.hpp` | `if (digits < len) {` | 1 | 12 | `<` → `<=` | At exactly one block only, where both routes find the same position. |
| `xstd/bits/detail/mismatch_in_blocks.hpp` | `auto const to_ends = (len - head) % digits != 0UZ and i + len == x.size() and j + len == y.size();` | 1 | 57 | `+` → `-` | The condition then never holds past a width, so the masked tail compares what the whole block would. |
| `xstd/bits/detail/mismatch_in_blocks.hpp` | `auto const to_ends = (len - head) % digits != 0UZ and i + len == x.size() and j + len == y.size();` | 1 | 81 | `+` → `-` | The condition then never holds past a width, so the masked tail compares what the whole block would. |
| `xstd/bits/detail/mismatch_in_blocks.hpp` | `if (X::bits_per_block < len) {` | 1 | 23 | `<` → `<=` | At exactly one block only, where both routes compare the same bits. |
| `xstd/bits/detail/storage_compare.hpp` | `for (auto k = 0UZ; k < n; k += word_digits) {` | 1 | 22 | `<` → `<=` | An extra pass at `k == n`, reached when `n` is a multiple of 64, reads two words at or past both sizes, both zero, which compare equal. |
| `xstd/bits/detail/storage_compare.hpp` | `for (auto k = 0UZ; k < n; k += word_digits) {` | 2 | 22 | `<` → `<=` | An extra pass at `k == n`, reached when `n` is a multiple of 64, reads two words at or past both sizes, both zero, which compare equal. |
| `xstd/bits/detail/storage_compare.hpp` | `return p + 1UZ < c.size() and c.any(p + 1UZ, c.size() - p - 1UZ);` | 1 | 12 | `1UZ` → `0UZ` | The guard's new case is `p + 1 == c.size()`, where `c.any(c.size(), 0)` is false, as the guard was. |
| `xstd/bits/detail/storage_compare.hpp` | `return p + 1UZ < c.size() and c.any(p + 1UZ, c.size() - p - 1UZ);` | 1 | 16 | `<` → `<=` | The guard's new case is `p + 1 == c.size()`, where `c.any(c.size(), 0)` is false, as the guard was. |
| `xstd/bits/detail/storage_compare.hpp` | `auto const words = (std::ranges::max(x.size(), y.size()) + word_digits - 1UZ) / word_digits;` | 1 | 72 | `-` → `+` | One more word above both sizes, read as zero on both sides, which compare equal: the order is unchanged, only its cost. |
| `xstd/bits/detail/storage_compare.hpp` | `auto const words = (std::ranges::max(x.size(), y.size()) + word_digits - 1UZ) / word_digits;` | 1 | 74 | `1UZ` → `0UZ` | One more word above both sizes, read as zero on both sides, which compare equal: the order is unchanged, only its cost. |
| `xstd/bits/detail/storage_compare.hpp` | `auto const words = (std::ranges::max(x.size(), y.size()) + word_digits - 1UZ) / word_digits;` | 1 | 79 | `/` → `*` | Many more words above both sizes, all read as zero on both sides, which compare equal: the order is unchanged, only its cost. |
| `xstd/bits/detail/storage_compare.hpp` | `return xw < yw ? std::strong_ordering::less : std::strong_ordering::greater;` | 1 | 11 | `<` → `<=` | Inside `xw != yw`, where `<` and `<=` agree. |
| `xstd/bits/bit_iterator/detail/select.hpp` | `if (index == (last - 1UZ) / digits) {` | 1 | 22 | `1UZ` → `0UZ` | Differs only when `last` is a multiple of the block width, and there the mask it skips is `partial_block_mask(digits)`, all ones. |
| `xstd/bits/bit_iterator/detail/select.hpp` | `for (auto index = (last - 1UZ) / digits, N = index + 1UZ - lo; index - lo < N; --index) {` | 1 | 58 | `-` → `+` | `N` bounds the countdown from above only: for every `index >= lo`, `index - lo` is below both `index + 1 - lo` and `index + 1 + lo`, and below `lo` it wraps and stops the loop either way. |
| `xstd/bits/bit_iterator/detail/select.hpp` | `auto const m    = static_cast<std::size_t>(n < 0 ? -n : n);` | 1 | 46 | `<` → `<=` | At `n == 0` only, where `-n == n`; `advance_keys` has also returned by then. |
| `xstd/bits/bit_iterator/detail/select.hpp` | `auto const result = ((0 < n) != descends<typename std::iter_reference_t<I>::adaptor_type>)` | 1 | 25 | `<` → `<=` | At `n == 0` only, and `advance_keys` has returned before this line when `n == 0`. |
| `xstd/bits/bit_iterator/detail/select.hpp` | `return n < 0 ? -rest : rest;` | 1 | 10 | `<` → `<=` | At `n == 0` only, and `advance_keys` has returned before this line when `n == 0`. |
| `xstd/bits/detail/word_masks.hpp` | `if constexpr (digits <= word) {` | 1 | 22 | `<=` → `<` | At a 64-bit block only, where the wider-block loop runs once over the one word the first branch shifts by zero, at an index always below `m_words.size()`. |
| `xstd/bits/detail/slice_masks.hpp` | `, m_spans_end(m_first + 1UZ + (((m_last - m_first - std::ranges::min(m_last - m_first, 2UZ)) / m_span) * m_span))` | 1 | 25 | `1UZ` → `0UZ` | The period loop steps by `m_span` from `m_first + 1`, and `m_span` is at least 2 on that branch, so a bound one lower stops it at the same block. |
| `xstd/bits/detail/slice_masks.hpp` | `, m_spans_end(m_first + 1UZ + (((m_last - m_first - std::ranges::min(m_last - m_first, 2UZ)) / m_span) * m_span))` | 1 | 77 | `-` → `+` | `min` gives 2 for `m_last + m_first` as for `m_last - m_first` once the latter is 2 or more, and at 1 `for_each` returns after the first block before it reads `m_spans_end`. |
| `xstd/bits/detail/intrinsic.hpp` | `for (auto const byte : std::views::iota(0UZ, table.size())) {` | 1 | 41 | `0UZ` → `1UZ` | Byte 0's row is all zeros, the value the table starts with. |
| `xstd/bits/detail/bit_block_container.hpp` | `(alignof(std::size_t) >= alignof(Blocks)), std::size_t,` | 1 | 23 | `>=` → `>` | At equal alignments only, where the next arm picks `std::uint64_t`, which on every 64-bit target has the size and alignment of `std::size_t`. |
| `xstd/bits/detail/bit_block_container.hpp` | `std::conditional_t<(alignof(std::uint64_t) >= alignof(Blocks)), std::uint64_t, std::ranges::range_value_t<Blocks>>>;` | 1 | 44 | `>=` → `>` | Reached only where the blocks out-align `std::size_t`, whose alignment on every 64-bit target is `std::uint64_t`'s, so the two never tie here. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr auto static_num_blocks = has_static_size ? whole_blocks_width_v<block_type, N> / bits_per_block : 0UZ;` | 1 | 116 | `0UZ` → `1UZ` | Read only where `has_static_size` holds, directly or through `folds_blocks`, `exchanges_bits` and `static_last_block`. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr bool folds_blocks = has_static_size and 0UZ < static_num_blocks and static_num_blocks <= 8UZ;` | 1 | 54 | `and` → `or` | Folds also a static width of no block or of more than eight, where the fold computes what the loop does: the bound limits compile time, not the result. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr bool folds_blocks = has_static_size and 0UZ < static_num_blocks and static_num_blocks <= 8UZ;` | 1 | 58 | `0UZ` → `1UZ` | Leaves a static width of one block to the loop, which computes what the fold does. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr bool folds_blocks = has_static_size and 0UZ < static_num_blocks and static_num_blocks <= 8UZ;` | 1 | 62 | `<` → `<=` | Folds also a static width of no block, an empty fold that computes what the empty loop does. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr bool folds_blocks = has_static_size and 0UZ < static_num_blocks and static_num_blocks <= 8UZ;` | 1 | 104 | `<=` → `<` | Leaves a static width of eight blocks to the loop, which computes what the fold does. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr auto bit_extent = has_static_size ? N : 0UZ;` | 1 | 58 | `0UZ` → `1UZ` | Read only where `has_static_size` holds: by `exchanges_bits`, which requires it, and inside `assign_bits`, which `exchanges_bits` constrains. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr auto static_num_bits   = has_static_size ? whole_blocks_width_v<block_type, N> : 0UZ;` | 1 | 99 | `0UZ` → `1UZ` | Read only by `static_num_unused_bits`, in its `has_static_size` arm. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr auto static_num_unused_bits = has_static_size ? static_num_bits - N : 0UZ;` | 1 | 88 | `0UZ` → `1UZ` | `static_num_unused_bits` and the masks made from it are read only where `has_static_size` holds, directly or through `static_has_unused_bits`. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr bool can_permute = has_static_size ? N > 1UZ : not has_zero_capacity;` | 1 | 57 | `>` → `>=` | Adds a static width of one, whose one position every reordering leaves in place. |
| `xstd/bits/detail/bit_block_container.hpp` | `static constexpr bool can_permute = has_static_size ? N > 1UZ : not has_zero_capacity;` | 1 | 59 | `1UZ` → `0UZ` | Adds a static width of one, whose one position every reordering leaves in place. |
| `xstd/bits/detail/bit_block_container.hpp` | `: members_type(0UZ, blocks)` | 1 | 16 | `0UZ` → `1UZ` | A borrowed span stores no width: the member that would hold one is empty and discards its argument. |
| `xstd/bits/detail/bit_block_container.hpp` | `: members_type(is_resizable ? std::ranges::size(blocks) * bits_per_block : 0UZ, std::move(blocks))` | 1 | 76 | `0UZ` → `1UZ` | The `0UZ` arm runs only where no width is stored, and there the member that would hold one is empty and discards its argument. |
| `xstd/bits/detail/bit_block_container.hpp` | `return count > top - base ? top : base + count;` | 1 | 14 | `>` → `>=` | At `count == top - base` only, where `base + count` is `top` itself. |
| `xstd/bits/detail/bit_block_container.hpp` | `return std::ranges::min(m_blocks.max_size(), max_num_blocks) * bits_per_block;` | 1 | 21 | `min(` → `max(` | Every storage's `max_size()` is `2^k / sizeof(block) - 1` with `k` from 61 to 64, as `max_num_blocks` is with `k = 64`, so either times `bits_per_block` wraps to `2^64 - bits_per_block`. |
| `xstd/bits/detail/bit_block_container.hpp` | `if constexpr (static_num_blocks <= 2) {` | 1 | 33 | `<=` → `<` | Leaves a static width of two blocks to the copy, which writes what the fold does. |
| `xstd/bits/detail/bit_block_container.hpp` | `if constexpr (has_static_size and static_num_blocks == 1 and N == bits_per_block) {` | 1 | 53 | `==` → `!=` | `N == bits_per_block` already makes the block count one, so `!=` only sends that width to the general search, which returns the same position. |
| `xstd/bits/detail/bit_block_container.hpp` | `} else if constexpr (has_static_size and static_num_blocks == 2 and N == 2UZ * bits_per_block) {` | 1 | 60 | `==` → `!=` | `N == 2 * bits_per_block` already makes the block count two, so `!=` only sends that width to the general search, which returns the same position. |
| `xstd/bits/detail/bit_block_container.hpp` | `if constexpr (has_static_size and static_num_blocks == 1 and N == bits_per_block) {` | 2 | 53 | `==` → `!=` | `N == bits_per_block` already makes the block count one, so `!=` only sends that width to the general arm, which returns the same position. |
| `xstd/bits/detail/bit_block_container.hpp` | `if constexpr (has_static_size and static_num_blocks <= 2) {` | 1 | 53 | `<=` → `<` | Leaves a static width of two blocks to the fill arms below, which write the same blocks. |
| `xstd/bits/detail/bit_block_container.hpp` | `} else if constexpr (has_static_size and static_has_unused_bits) {` | 1 | 38 | `and` → `or` | `static_has_unused_bits` implies `has_static_size`, so `or` adds only static widths with no unused bits, where `static_used_bits` is all ones and this arm fills every block with ones, as the next one does. |
| `xstd/bits/detail/bit_block_container.hpp` | `if constexpr (has_static_size and static_num_blocks <= 2) {` | 2 | 53 | `<=` → `<` | Leaves a static width of two blocks to `fill`, which writes the same zeros. |
| `xstd/bits/detail/bit_block_container.hpp` | `resize_to(0UZ, false);` | 1 | 16 | `false` → `true` | Shrinking to zero adds no position, so the value given to new ones is never read. |
| `xstd/bits/detail/bit_block_container.hpp` | `resize_to(size() - 1UZ, false);` | 1 | 25 | `false` → `true` | Shrinking by one adds no position, so the value given to new ones is never read. |
| `xstd/bits/detail/bit_block_container.hpp` | `return {0UZ, zero};` | 1 | 9 | `0UZ` → `1UZ` | Every caller reads the index only when the difference is not zero, and here it is zero. |
| `xstd/bits/detail/bit_block_container.hpp` | `} else if constexpr (not has_static_size and not has_zero_capacity) {` | 1 | 42 | `and` → `or` | The only widths `or` adds hold no position, a static width of zero or a capacity of nought, where `combine_blocks` visits no block. |
| `xstd/bits/detail/bit_block_container.hpp` | `return false; // GCOVR_EXCL_LINE` | 1 | 8 | `false` → `true` | Only asserts call `is_valid`, and a width of zero has no position for a caller to name. |
| `xstd/bits/detail/bit_block_container.hpp` | `return n < size();` | 1 | 10 | `<` → `<=` | Only asserts call `is_valid`, and `n == size()` names no position, so no call a precondition allows tells `<` from `<=`. |
| `xstd/bits/detail/bit_block_container.hpp` | `if (value and n > size()) {` | 1 | 17 | `>` → `>=` | At `n == size()` only, where the blocks keep their number and the padding this arm sets is cleared again by `erase_unused`. |
| `xstd/bits/detail/bit_block_container.hpp` | `return 0UZ;` | 4 | 8 | `0UZ` → `1UZ` | Trimmed storage keeps no width, so whatever takes this value, `store_size` or the constructor of an empty member, discards it. |
| `xstd/bits/detail/bit_block_container.hpp` | `return 0UZ;` | 5 | 8 | `0UZ` → `1UZ` | Without a kept count, this value reaches only `store_count`, which then writes nothing. |
| `xstd/bits/detail/bit_block_container.hpp` | `return 0UZ;` | 6 | 8 | `0UZ` → `1UZ` | Without a kept count, this value reaches only `store_count` and `count_down`, which then write nothing. |
| `xstd/bits/detail/bit_block_container.hpp` | `inline constexpr bool propagates_on_copy_assignment_v = false;` | 1 | 57 | `false` → `true` | Read only in the assignment of storage that allocates, and every such storage names its allocator and so takes the partial specialization. |
| `xstd/bits/detail/bit_block_container.hpp` | `auto const kept = n - (size() <= n ? stored_count() : count(0UZ, n));` | 1 | 31 | `<=` → `<` | At `size() == n` only, where `count(0, n)` counts every key `stored_count()` holds. |
| `xstd/bits/detail/bit_block_container.hpp` | `if (auto const n = other.num_blocks(); num_blocks() < n) {` | 1 | 53 | `<` → `<=` | At equal block counts only, where `resize` to the current size changes nothing. |
| `xstd/bits/detail/bit_block_container.hpp` | `return xstd::ranges::countr_zero(blocks()) == num_blocks() * bits_per_block;` | 1 | 22 | `countr_zero` → `countl_zero` | A run of zeros as long as all the blocks is the same run from either end. |
| `xstd/bits/detail/bit_block_container.hpp` | `if (auto const [block, difference] = first_differing_block<true>(blocks().first(last), other.blocks().first(last), 0UZ); block != last) {` | 1 | 116 | `0UZ` → `1UZ` | The aligned search, which `true` asks for, never reads the shift. |
| `xstd/bits/detail/bit_block_container.hpp` | `return tail.size() < head.size() ? xstd::ranges::popcount(tail) : stored_count() - xstd::ranges::popcount(head);` | 1 | 20 | `<` → `<=` | At equal sizes only, where the two arms count the same keys. |
| `xstd/bits/detail/bit_block_container.hpp` | `return (value ? xstd::ranges::countr_zero(middle) : xstd::ranges::countr_one(middle)) != middle.size() * bits_per_block;` | 1 | 31 | `countr_zero` → `countl_zero` | A run of zeros as long as all of `middle` is the same run from either end. |
| `xstd/bits/detail/bit_block_container.hpp` | `if (auto const count = blocks_for(n); num_blocks() < count) {` | 1 | 52 | `<` → `<=` | At equal block counts only, where `resize` to the current size changes nothing. |
