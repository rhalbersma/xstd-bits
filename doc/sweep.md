# Every algorithm, timed

[Hinnant's benchmark](hinnant.md) times seven algorithms. This page times all 101 `bit_` algorithms, each against the
fastest other way to do the same work, and shows where this library is ahead and where it is not.

## What is timed

Each `bit_` algorithm runs over an `xstd::bit_vector`, or a `bit_set` for the set operations, beside its rivals:

| Rival | Algorithms |
| :-- | :-- |
| `std::vector<unsigned char>`, one byte a position | `std::ranges::` |
| `std::vector<bool>`, packed | `std::ranges::`, as the standard library ships them |
| `xstd::bit_vector` | `std::ranges::`, a proxy at a time through its iterators |
| `boost::dynamic_bitset<>`, packed | its own member, where it has one that does the same work |

Each runs over 64, 1,000 and 100,000 positions, from the start of a block and from three bits into one, under GCC with
libstdc++ and under Clang with libc++. The last tables time an `xstd::bit_array` of 64 and 128 bits beside a
`std::array<unsigned char, N>` of the same length, whose width the compiler knows.

A cell is the fastest rival's time divided by the `bit_` form's, for the worse of the two starting positions: `12×`
runs twelve times as fast as the best alternative, and `0.8×` takes a quarter longer. The rival is chosen anew for each
cell, so a column is a harder test than any one container sets.

## Where it is behind

- **A few nanoseconds at 64 bits.** A `bit_vector` learns its length and its first bit's offset at run time, and masks
  the blocks at either end. Over one block of 64 that costs more than a byte loop, and over 1,000 bits it still shows
  in the algorithms that take 10 to 30 ns. A `bit_array` knows both when it is compiled and pays neither.
- **The set operations.** A `bit_set` stores its count, so `size()` takes no time, and each operation ends by counting
  the bits it wrote. `dynamic_bitset` does not count until it is asked.
- **A function that costs nothing.** `for_each` hands every bool to a function, and `generate` takes every bool from
  one. Where that function only adds to a sum or a counter, the compiler vectorizes it over bytes, while bits must
  first be shifted out of a block or into one. With a function that does any work, such as the xorshift timed as
  `generate`, the two tie; `for_each` sums its bools, and `generate_counter` counts by threes.
- **`dynamic_bitset` at small widths.** Its members work on the whole bitset from its first bit, with no window to
  mask, so most of the 26 it has are a few nanoseconds ahead at 64 bits, and about half at 1,000.
- **`shuffle` over a `bit_array` of 128 bits.** Under GCC it runs from level with bytes to a fifth behind.
- **`push_heap`.** It reads one position and mostly stops there, and reading a bit takes a shift and a mask.

## The results

### Any width

| Algorithm | GCC, 64 | GCC, 1,000 | GCC, 100,000 | Clang, 64 | Clang, 1,000 | Clang, 100,000 |
| :-- | --: | --: | --: | --: | --: | --: |
| `bit_adjacent_find` | 2.5× | 11× | 10× | 1.7× | 8.8× | 17× |
| `bit_all_of` | 1.5× | 0.8× | 3.0× | 0.6× | 0.9× | 3.7× |
| `bit_any_of` | 0.6× | 0.9× | 3.6× | 0.6× | 0.8× | 6.1× |
| `bit_binary_search` | 12× | 16× | 23× | 6.6× | 8.9× | 16× |
| `bit_contains` | 0.7× | 0.8× | 5.3× | 0.5× | 1.0× | 5.6× |
| `bit_copy` | 0.3× | 0.6× | 1.3× | 0.2× | 0.3× | 0.9× |
| `bit_copy_backward` | 0.3× | 0.9× | 26× | 0.2× | 0.4× | 0.7× |
| `bit_copy_if` | 17× | 52× | 458× | 11× | 40× | 892× |
| `bit_copy_n` | 0.2× | 0.3× | 1.1× | 0.2× | 0.4× | 1.0× |
| `bit_count` | 0.5× | 0.8× | 0.9× | 0.4× | 0.8× | 0.8× |
| `bit_count_if` | 0.4× | 0.9× | 0.9× | 0.5× | 0.8× | 1.2× |
| `bit_disjoint` | 1.3× | 2.8× | 3.5× | 0.8× | 3.3× | 4.7× |
| `bit_ends_with` | 0.2× | 0.6× | 12× | 0.3× | 0.8× | 6.2× |
| `bit_equal` | 0.5× | 0.8× | 1.0× | 0.3× | 0.4× | 1.1× |
| `bit_equal_range` | 3.8× | 1.5× | 2.0× | 4.6× | 2.3× | 2.2× |
| `bit_fill` | 1.0× | 1.8× | 1.1× | 0.9× | 1.6× | 1.0× |
| `bit_fill_n` | 1.2× | 2.1× | 1.3× | 0.9× | 1.2× | 1.0× |
| `bit_find` | 0.3× | 1.0× | 8.5× | 0.4× | 1.0× | 3.6× |
| `bit_find_end` | 0.8× | 1.8× | 1.7× | 0.8× | 1.5× | 1.1× |
| `bit_find_first_of` | 3.0× | 3.5× | 27× | 2.6× | 18× | 202× |
| `bit_find_if` | 0.3× | 2.5× | 16× | 0.3× | 0.7× | 4.9× |
| `bit_find_if_not` | 3.7× | 4.6× | 23× | 4.7× | 28× | 212× |
| `bit_find_last` | 4.7× | 3.4× | 20× | 5.7× | 22× | 392× |
| `bit_find_last_if` | 4.3× | 3.8× | 29× | 5.3× | 40× | 377× |
| `bit_find_last_if_not` | 2.6× | 3.3× | 24× | 3.5× | 27× | 321× |
| `bit_fold_left` | 4.5× | 8.6× | 11× | 5.0× | 6.2× | 12× |
| `bit_fold_left_first` | 2.0× | 6.9× | 11× |  |  |  |
| `bit_fold_left_first_with_iter` | 0.8× | 3.5× | 11× |  |  |  |
| `bit_fold_left_with_iter` | 5.1× | 8.3× | 11× | 2.8× | 4.4× | 9.3× |
| `bit_fold_right` | 5.6× | 10.0× | 11× |  |  |  |
| `bit_fold_right_last` | 1.8× | 7.7× | 12× |  |  |  |
| `bit_for_each` | 1.3× | 1.6× | 1.8× | 0.6× | 1.1× | 0.9× |
| `bit_for_each_n` | 1.2× | 1.8× | 1.7× | 1.0× | 1.2× | 1.3× |
| `bit_generate` | 0.8× | 1.0× | 1.0× | 0.8× | 1.0× | 0.9× |
| `bit_generate_counter` | 0.6× | 0.6× | 0.6× | 0.5× | 0.5× | 0.5× |
| `bit_generate_n` | 0.9× | 0.9× | 1.0× | 0.9× | 0.9× | 0.9× |
| `bit_includes` | 0.3× | 2.0× | 3.5× | 0.6× | 3.2× | 4.8× |
| `bit_inplace_merge` | 3.4× | 16× | 44× | 10× | 43× | 221× |
| `bit_intersects` | 0.6× | 2.3× | 3.2× | 0.7× | 2.3× | 4.9× |
| `bit_is_heap` | 7.8× | 7.5× | 9.7× | 9.7× | 19× | 13× |
| `bit_is_heap_until` | 11× | 13× | 11× | 9.0× | 13× | 13× |
| `bit_is_partitioned` | 5.1× | 3.3× | 15× | 3.7× | 19× | 332× |
| `bit_is_permutation` | 9.4× | 31× | 50× | 9.2× | 34× | 83× |
| `bit_is_sorted` | 5.1× | 24× | 258× | 4.1× | 18× | 284× |
| `bit_is_sorted_until` | 5.4× | 25× | 268× | 3.6× | 20× | 219× |
| `bit_lexicographical_compare` | 0.3× | 0.7× | 7.9× | 0.2× | 0.9× | 8.0× |
| `bit_lexicographical_compare_three_way` | 0.5× | 1.1× | 11× | 2.0× | 21× | 198× |
| `bit_lower_bound` | 4.0× | 1.8× | 1.3× | 3.1× | 1.4× | 1.3× |
| `bit_make_heap` | 13× | 44× | 505× | 20× | 59× | 664× |
| `bit_max` | 0.6× | 2.6× | 6.4× | 0.8× | 4.7× | 7.5× |
| `bit_max_element` | 14× | 66× | 716× | 19× | 72× | 812× |
| `bit_merge` | 10× | 34× | 53× | 16× | 141× | 308× |
| `bit_min` | 1.3× | 0.7× | 2.6× | 0.6× | 0.8× | 5.0× |
| `bit_min_element` | 13× | 66× | 472× | 12× | 63× | 512× |
| `bit_minmax` | 7.7× | 39× | 398× | 1.4× | 1.7× | 7.5× |
| `bit_minmax_element` | 5.4× | 57× | 486× | 9.3× | 44× | 462× |
| `bit_mismatch` | 2.6× | 33× | 317× | 0.2× | 1.2× | 13× |
| `bit_move` | 0.4× | 1.0× | 25× | 0.2× | 0.5× | 0.9× |
| `bit_move_backward` | 0.4× | 1.0× | 31× | 0.3× | 0.6× | 1.0× |
| `bit_next_permutation` | 3.1× | 18× | 146× | 3.3× | 31× | 310× |
| `bit_none_of` | 0.5× | 0.7× | 5.0× | 0.4× | 0.8× | 8.8× |
| `bit_nth_element` | 9.4× | 40× | 679× | 8.1× | 31× | 802× |
| `bit_partial_sort` | 31× | 174× | 2,024× | 66× | 373× | 6,404× |
| `bit_partial_sort_copy` | 46× | 411× | 2,226× | 75× | 881× | 6,214× |
| `bit_partition` | 5.8× | 30× | 382× | 5.6× | 21× | 771× |
| `bit_partition_copy` | 7.5× | 52× | 540× | 11× | 52× | 254× |
| `bit_partition_point` | 5.0× | 1.7× | 1.6× | 2.9× | 1.5× | 1.5× |
| `bit_pop_heap` | 2.1× | 3.2× | 4.6× | 2.9× | 5.2× | 9.9× |
| `bit_prev_permutation` | 3.2× | 20× | 140× | 2.7× | 21× | 233× |
| `bit_push_heap` | 0.6× | 0.5× | 0.5× | 0.4× | 0.4× | 0.3× |
| `bit_remove` | 7.6× | 38× | 418× | 5.3× | 15× | 711× |
| `bit_remove_copy` | 16× | 57× | 598× | 13× | 55× | 1,009× |
| `bit_remove_copy_if` | 20× | 72× | 582× | 16× | 52× | 964× |
| `bit_remove_if` | 8.8× | 37× | 458× | 3.4× | 16× | 717× |
| `bit_replace` | 9.6× | 96× | 2,840× | 6.1× | 52× | 2,179× |
| `bit_replace_copy` | 0.5× | 2.6× | 32× | 0.2× | 0.7× | 9.8× |
| `bit_replace_copy_if` | 0.5× | 1.1× | 25× | 0.2× | 0.4× | 6.4× |
| `bit_replace_if` | 8.7× | 98× | 2,469× | 7.0× | 51× | 2,769× |
| `bit_reverse` | 0.4× | 0.6× | 2.0× | 0.7× | 0.8× | 1.8× |
| `bit_reverse_copy` | 0.2× | 0.5× | 2.0× | 0.3× | 0.8× | 4.9× |
| `bit_rotate` | 4.7× | 4.0× | 20× | 5.7× | 2.5× | 3.1× |
| `bit_rotate_copy` | 0.4× | 0.6× | 7.4× | 0.4× | 0.5× | 2.8× |
| `bit_sample` | 0.8× | 0.7× | 0.8× | 1.0× | 0.9× | 0.9× |
| `bit_search` | 2.7× | 6.3× | 16× | 1.4× | 3.7× | 14× |
| `bit_search_n` | 0.5× | 2.6× | 12× | 0.4× | 1.0× | 7.8× |
| `bit_set_difference` | 2.0× | 1.1× | 0.6× | 1.8× | 1.4× | 0.7× |
| `bit_set_intersection` | 1.9× | 1.1× | 0.5× | 1.6× | 1.2× | 0.8× |
| `bit_set_symmetric_difference` | 1.5× | 0.9× | 0.5× | 1.5× | 1.3× | 0.8× |
| `bit_set_union` | 1.5× | 0.9× | 0.5× | 1.8× | 1.0× | 0.6× |
| `bit_shift_left` | 0.7× | 0.5× | 1.0× | 0.8× | 0.9× | 1.1× |
| `bit_shift_right` | 0.4× | 0.4× | 1.0× | 0.5× | 0.7× | 1.4× |
| `bit_shuffle` | 0.9× | 0.8× | 0.9× | 3.4× | 3.1× | 2.9× |
| `bit_sort` | 27× | 150× | 1,446× | 27× | 68× | 1,341× |
| `bit_sort_heap` | 46× | 309× | 3,220× | 110× | 359× | 5,117× |
| `bit_stable_partition` | 8.1× | 32× | 432× | 6.5× | 12× | 714× |
| `bit_stable_sort` | 48× | 208× | 1,570× | 27× | 61× | 875× |
| `bit_starts_with` | 0.2× | 0.7× | 13× | 0.3× | 0.8× | 5.0× |
| `bit_swap_ranges` | 1.5× | 22× | 156× | 0.4× | 1.1× | 0.9× |
| `bit_transform` | 0.4× | 0.3× | 1.1× | 0.8× | 0.4× | 1.2× |
| `bit_unique` | 1.9× | 10.0× | 91× | 2.4× | 10× | 115× |
| `bit_unique_copy` | 5.2× | 21× | 149× | 4.4× | 17× | 129× |
| `bit_upper_bound` | 4.1× | 1.9× | 1.3× | 2.6× | 1.2× | 1.3× |

### `bit_array` beside `std::array<unsigned char, N>`

| Algorithm | GCC, 64 | GCC, 128 | Clang, 64 | Clang, 128 |
| :-- | --: | --: | --: | --: |
| `bit_adjacent_find` | 37× | 47× | 38× | 75× |
| `bit_all_of` | 3.3× | 3.9× | 75× | 143× |
| `bit_any_of` | 3.5× | 7.8× | 71× | 147× |
| `bit_binary_search` | 31× | 36× | 15× | 16× |
| `bit_contains` | 11× | 14× | 6.8× | 11× |
| `bit_copy_backward` | 1.0× | 1.0× | 4.3× | 7.2× |
| `bit_copy` | 1.0× | 1.1× | 4.5× | 6.9× |
| `bit_copy_if` | 190× | 277× | 79× | 146× |
| `bit_copy_n` | 1.0× | 1.0× | 3.6× | 5.9× |
| `bit_count` | 25× | 58× | 24× | 39× |
| `bit_count_if` | 29× | 54× | 23× | 55× |
| `bit_ends_with` | 3.3× | 6.7× | 2.1× | 11× |
| `bit_equal` | 3.9× | 2.1× | 3.4× | 12× |
| `bit_equal_range` | 43× | 37× | 32× | 37× |
| `bit_fill` | 2.7× | 4.5× | 4.1× | 6.2× |
| `bit_fill_n` | 3.0× | 4.5× | 3.6× | 5.9× |
| `bit_find_end` | 7.0× | 5.9× | 3.1× | 5.1× |
| `bit_find_first_of` | 21× | 10× | 32× | 0.7× |
| `bit_find` | 8.5× | 11× | 6.4× | 11× |
| `bit_find_if` | 37× | 22× | 43× | 25× |
| `bit_find_if_not` | 31× | 24× | 41× | 26× |
| `bit_find_last` | 35× | 41× | 36× | 123× |
| `bit_find_last_if` | 34× | 19× | 38× | 115× |
| `bit_find_last_if_not` | 2.0× | 2.8× | 37× | 70× |
| `bit_fold_left_first` | 17× | 22× |  |  |
| `bit_fold_left_first_with_iter` | 18× | 27× |  |  |
| `bit_fold_left` | 13× | 24× | 2.4× | 21× |
| `bit_fold_left_with_iter` | 18× | 30× | 3.0× | 20× |
| `bit_fold_right` | 16× | 28× |  |  |
| `bit_fold_right_last` | 18× | 29× |  |  |
| `bit_for_each` | 2.0× | 0.6× | 1.3× | 0.6× |
| `bit_for_each_n` | 2.0× | 0.6× | 0.1× | 0.6× |
| `bit_generate_counter` | 1.6× | 2.5× | 3.5× | 6.6× |
| `bit_generate` | 280× | 707× | 275× | 725× |
| `bit_generate_n` | 310× | 738× | 369× | 744× |
| `bit_inplace_merge` | 201× | 312× | 261× | 121× |
| `bit_is_heap` | 130× | 356× | 19× | 80× |
| `bit_is_heap_until` | 133× | 262× | 38× | 89× |
| `bit_is_partitioned` | 42× | 34× | 65× | 31× |
| `bit_is_permutation` | 133× | 178× | 44× | 156× |
| `bit_is_sorted` | 84× | 45× | 46× | 19× |
| `bit_is_sorted_until` | 116× | 53× | 44× | 19× |
| `bit_lexicographical_compare` | 6.7× | 4.3× | 7.8× | 10.0× |
| `bit_lower_bound` | 28× | 31× | 19× | 15× |
| `bit_make_heap` | 344× | 538× | 397× | 734× |
| `bit_max_element` | 191× | 346× | 210× | 310× |
| `bit_max` | 8.6× | 9.2× | 3.7× | 16× |
| `bit_min_element` | 160× | 354× | 92× | 273× |
| `bit_min` | 10× | 12× | 3.1× | 18× |
| `bit_minmax_element` | 46× | 91× | 40× | 69× |
| `bit_minmax` | 9.8× | 12× | 6.9× | 12× |
| `bit_mismatch` | 105× | 71× | 8.5× | 12× |
| `bit_move_backward` | 1.0× | 0.9× | 3.8× | 7.8× |
| `bit_move` | 1.0× | 1.0× | 3.5× | 6.5× |
| `bit_next_permutation` | 169× | 9.6× | 175× | 10× |
| `bit_none_of` | 3.9× | 6.3× | 64× | 129× |
| `bit_nth_element` | 287× | 529× | 159× | 60× |
| `bit_partial_sort_copy` | 802× | 2,169× | 1,593× | 3,527× |
| `bit_partial_sort` | 792× | 2,083× | 1,161× | 526× |
| `bit_partition_copy` | 103× | 213× | 135× | 320× |
| `bit_partition` | 125× | 153× | 114× | 260× |
| `bit_partition_point` | 37× | 33× | 19× | 19× |
| `bit_pop_heap` | 16× | 15× | 18× | 24× |
| `bit_prev_permutation` | 190× | 9.8× | 175× | 6.7× |
| `bit_push_heap` | 5.0× | 3.8× | 0.9× | 0.3× |
| `bit_remove_copy` | 190× | 409× | 82× | 167× |
| `bit_remove_copy_if` | 184× | 329× | 78× | 193× |
| `bit_remove` | 184× | 154× | 85× | 255× |
| `bit_remove_if` | 177× | 159× | 87× | 257× |
| `bit_replace_copy` | 3.0× | 5.3× | 3.1× | 5.1× |
| `bit_replace_copy_if` | 2.1× | 3.9× | 3.2× | 7.0× |
| `bit_replace` | 181× | 400× | 6.4× | 11× |
| `bit_replace_if` | 204× | 440× | 3.7× | 6.6× |
| `bit_reverse_copy` | 2.4× | 5.4× | 3.9× | 5.7× |
| `bit_reverse` | 9.7× | 11× | 11× | 11× |
| `bit_rotate_copy` | 4.5× | 7.0× | 4.9× | 8.1× |
| `bit_rotate` | 12× | 1.2× | 66× | 2.4× |
| `bit_sample` | 10× | 5.5× | 8.6× | 7.5× |
| `bit_search` | 4.7× | 5.7× | 4.2× | 3.2× |
| `bit_search_n` | 3.8× | 3.7× | 2.2× | 3.6× |
| `bit_shift_left` | 24× | 25× | 21× | 21× |
| `bit_shift_right` | 22× | 25× | 20× | 21× |
| `bit_shuffle` | 2.4× | 0.9× | 4.8× | 3.7× |
| `bit_sort` | 641× | 1,601× | 1,308× | 371× |
| `bit_sort_heap` | 866× | 2,185× | 2,945× | 1,253× |
| `bit_stable_partition` | 126× | 138× | 126× | 229× |
| `bit_stable_sort` | 1,146× | 2,293× | 571× | 600× |
| `bit_starts_with` | 3.2× | 6.1× | 2.7× | 12× |
| `bit_swap_ranges` | 154× | 303× | 8.6× | 15× |
| `bit_transform` | 75× | 185× | 3.7× | 6.1× |
| `bit_unique_copy` | 168× | 29× | 79× | 29× |
| `bit_unique` | 9.4× | 29× | 90× | 25× |
| `bit_upper_bound` | 22× | 34× | 15× | 17× |

## Running it

The benchmarks are the four `benchmark/src/sequence/sweep_*.cpp`, built with `-march=broadwell`. Build them in Release,
with GCC against libstdc++ and with Clang against libc++, run each with JSON output, and render the tables:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.sweep_{nonmodifying,modifying,sorting,sets}
for family in nonmodifying modifying sorting sets; do
        build/benchmark/benchmark.sequence.sweep_$family --benchmark_repetitions=3 --benchmark_out=gcc-$family.json --benchmark_out_format=json
done
# the same again with Clang and -DCMAKE_CXX_FLAGS=-stdlib=libc++, writing clang-*.json
python3 tools/sweep-table.py GCC=gcc-{nonmodifying,modifying,sorting,sets}.json \
        Clang=clang-{nonmodifying,modifying,sorting,sets}.json
```

`--behind` lists each timing that trails its fastest rival instead. Run it on an idle machine: most of these tests take
nanoseconds, and a build alongside them moves every number in the tables.
