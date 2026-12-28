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

Of the 1,504 timings, 1,350 are first or tied, a tie being within a tenth or 0.7 ns. Of the 154 others, six are on a
`bit_array`.

- **Copies, reversals and shifts of 1,000 bits.** Sixteen blocks are too few to repay the masks at either end, while a
  byte loop or `dynamic_bitset` starts at once. The gap runs from 1 to 19 ns, and at 100,000 bits it is gone.
- **A few nanoseconds at 64 bits.** A `bit_vector` learns its length and its first bit's offset at run time. A window
  within one block takes a short path, which mostly ties the byte loop or trails it by 1 to 3 ns. `reverse` and
  `rotate_copy` trail by 3 to 6 ns, and `search_n` by up to 10. A `bit_array` knows both when it is compiled and pays
  neither.
- **`dynamic_bitset` at small widths.** Its members work on the whole bitset from its first bit, with no window to
  mask, so `find`, `count`, `any` and their kin are 1 to 3 ns ahead at 64 bits, and up to 9 ns at 1,000.
- **The set operations at 100,000 bits.** A `bit_set` stores its count, so `size()` takes no time, and each operation
  ends by counting the bits it wrote. `dynamic_bitset` does not count until it is asked, and the bitwise assignments
  below time it both ways.
- **A function that costs nothing.** `for_each` hands every bool to a function, and `generate` takes every bool from
  one. Where that function only adds to a sum or a counter, the compiler vectorizes it over bytes, while bits must
  first be shifted out of a block or into one. With a function that does any work, such as the xorshift timed as
  `generate`, the two are within a sixth; `for_each` sums its bools, and `generate_counter` counts by threes.
- **`shuffle` of 64 bits under GCC.** It takes a sixth longer than over bytes, and is level or ahead above that.
- **`push_heap`.** It reads one position and mostly stops there, and reading a bit takes a shift and a mask.

## The results

### Any width

| Algorithm | GCC, 64 | GCC, 1,000 | GCC, 100,000 | Clang, 64 | Clang, 1,000 | Clang, 100,000 |
| :-- | --: | --: | --: | --: | --: | --: |
| `bit_adjacent_find` | 2.3× | 12× | 13× | 1.0× | 8.8× | 8.8× |
| `bit_all_of` | 1.2× | 0.7× | 2.7× | 0.6× | 0.8× | 4.2× |
| `bit_any_of` | 0.7× | 0.9× | 4.3× | 0.5× | 0.8× | 6.5× |
| `bit_binary_search` | 9.9× | 14× | 25× | 6.8× | 10.0× | 18× |
| `bit_contains` | 0.8× | 0.9× | 4.5× | 0.5× | 0.8× | 4.4× |
| `bit_copy` | 0.6× | 0.5× | 1.2× | 0.9× | 0.4× | 1.0× |
| `bit_copy_backward` | 0.6× | 0.6× | 32× | 0.8× | 0.6× | 1.0× |
| `bit_copy_if` | 17× | 70× | 538× | 15× | 58× | 1,020× |
| `bit_copy_n` | 0.4× | 0.4× | 1.2× | 0.7× | 0.4× | 1.0× |
| `bit_count` | 0.4× | 0.9× | 0.9× | 0.7× | 0.7× | 1.0× |
| `bit_count_if` | 0.4× | 0.8× | 1.0× | 0.6× | 0.7× | 1.0× |
| `bit_disjoint` | 1.5× | 3.2× | 2.6× | 0.9× | 3.0× | 4.2× |
| `bit_ends_with` | 1.0× | 0.8× | 14× | 0.9× | 1.0× | 6.7× |
| `bit_equal` | 1.2× | 0.6× | 1.0× | 1.1× | 0.6× | 1.0× |
| `bit_equal_range` | 4.6× | 2.2× | 2.7× | 4.3× | 2.6× | 2.3× |
| `bit_fill` | 1.0× | 2.4× | 1.1× | 1.0× | 1.5× | 1.0× |
| `bit_fill_n` | 1.0× | 2.5× | 1.1× | 1.0× | 1.2× | 1.0× |
| `bit_find` | 0.3× | 1.1× | 7.6× | 0.4× | 1.0× | 4.1× |
| `bit_find_end` | 2.4× | 5.6× | 5.5× | 1.8× | 2.7× | 2.6× |
| `bit_find_first_of` | 3.3× | 4.2× | 24× | 3.6× | 29× | 218× |
| `bit_find_if` | 0.3× | 2.6× | 17× | 0.3× | 0.8× | 4.5× |
| `bit_find_if_not` | 4.7× | 4.7× | 22× | 6.1× | 34× | 280× |
| `bit_find_last` | 5.8× | 4.3× | 27× | 5.8× | 32× | 388× |
| `bit_find_last_if` | 5.0× | 4.6× | 30× | 5.4× | 34× | 367× |
| `bit_find_last_if_not` | 2.0× | 3.2× | 22× | 6.4× | 34× | 374× |
| `bit_fold_left` | 4.4× | 11× | 15× | 4.0× | 6.4× | 12× |
| `bit_fold_left_first` | 1.7× | 8.4× | 13× |  |  |  |
| `bit_fold_left_first_with_iter` | 0.7× | 4.3× | 14× |  |  |  |
| `bit_fold_left_with_iter` | 4.4× | 9.5× | 16× | 3.4× | 5.1× | 11× |
| `bit_fold_right` | 4.5× | 12× | 18× |  |  |  |
| `bit_fold_right_last` | 1.6× | 9.3× | 15× |  |  |  |
| `bit_for_each` | 1.3× | 1.7× | 1.7× | 0.9× | 1.2× | 1.3× |
| `bit_for_each_n` | 1.4× | 2.0× | 2.1× | 1.0× | 1.2× | 1.3× |
| `bit_generate` | 0.9× | 1.0× | 1.0× | 0.9× | 1.0× | 1.0× |
| `bit_generate_counter` | 0.7× | 0.6× | 0.6× | 0.5× | 0.5× | 0.5× |
| `bit_generate_n` | 0.9× | 1.0× | 1.0× | 0.9× | 1.0× | 1.0× |
| `bit_includes` | 0.3× | 1.9× | 2.5× | 0.6× | 2.6× | 4.1× |
| `bit_inplace_merge` | 3.9× | 19× | 43× | 21× | 48× | 267× |
| `bit_intersects` | 0.8× | 2.8× | 2.6× | 0.6× | 2.9× | 4.5× |
| `bit_is_heap` | 8.2× | 13× | 13× | 7.6× | 13× | 13× |
| `bit_is_heap_until` | 10× | 13× | 13× | 8.6× | 13× | 14× |
| `bit_is_partitioned` | 6.5× | 4.6× | 23× | 5.1× | 32× | 364× |
| `bit_is_permutation` | 8.8× | 30× | 41× | 9.8× | 41× | 70× |
| `bit_is_sorted` | 5.5× | 27× | 274× | 4.3× | 26× | 293× |
| `bit_is_sorted_until` | 5.7× | 27× | 270× | 4.4× | 24× | 265× |
| `bit_lexicographical_compare` | 1.0× | 0.5× | 6.5× | 0.8× | 0.8× | 6.4× |
| `bit_lexicographical_compare_three_way` | 1.0× | 1.1× | 9.6× | 7.9× | 30× | 223× |
| `bit_lower_bound` | 4.6× | 1.6× | 1.4× | 2.7× | 1.4× | 1.3× |
| `bit_make_heap` | 13× | 45× | 473× | 25× | 64× | 658× |
| `bit_max` | 0.5× | 2.6× | 6.1× | 0.7× | 4.5× | 6.3× |
| `bit_max_element` | 12× | 104× | 772× | 17× | 120× | 897× |
| `bit_merge` | 8.3× | 38× | 51× | 18× | 125× | 307× |
| `bit_min` | 1.1× | 0.8× | 3.8× | 0.7× | 1.3× | 4.4× |
| `bit_min_element` | 15× | 78× | 505× | 11× | 69× | 626× |
| `bit_minmax` | 8.0× | 56× | 475× | 1.8× | 2.1× | 9.6× |
| `bit_minmax_element` | 7.7× | 63× | 475× | 9.2× | 62× | 539× |
| `bit_mismatch` | 11× | 30× | 319× | 1.2× | 1.5× | 16× |
| `bit_move` | 0.6× | 0.8× | 31× | 0.8× | 0.6× | 1.0× |
| `bit_move_backward` | 0.6× | 0.6× | 32× | 0.8× | 0.6× | 1.0× |
| `bit_next_permutation` | 3.2× | 20× | 122× | 3.4× | 33× | 280× |
| `bit_none_of` | 0.6× | 0.8× | 4.3× | 0.5× | 0.8× | 6.5× |
| `bit_nth_element` | 13× | 38× | 685× | 11× | 26× | 775× |
| `bit_partial_sort` | 31× | 173× | 2,042× | 74× | 359× | 5,156× |
| `bit_partial_sort_copy` | 38× | 396× | 2,437× | 81× | 957× | 6,723× |
| `bit_partition` | 7.0× | 27× | 460× | 5.5× | 22× | 819× |
| `bit_partition_copy` | 8.5× | 45× | 494× | 17× | 60× | 285× |
| `bit_partition_point` | 4.7× | 2.1× | 1.8× | 2.7× | 1.3× | 1.3× |
| `bit_pop_heap` | 2.1× | 2.9× | 4.9× | 2.8× | 4.8× | 9.1× |
| `bit_prev_permutation` | 3.3× | 20× | 120× | 3.0× | 31× | 251× |
| `bit_push_heap` | 0.6× | 0.6× | 0.6× | 0.4× | 0.4× | 0.4× |
| `bit_remove` | 8.9× | 38× | 502× | 5.7× | 16× | 752× |
| `bit_remove_copy` | 18× | 76× | 542× | 17× | 58× | 1,020× |
| `bit_remove_copy_if` | 17× | 69× | 557× | 15× | 57× | 1,019× |
| `bit_remove_if` | 9.1× | 41× | 486× | 4.6× | 19× | 671× |
| `bit_replace` | 10.0× | 104× | 2,847× | 5.1× | 55× | 2,456× |
| `bit_replace_copy` | 0.7× | 1.6× | 35× | 1.4× | 1.5× | 11× |
| `bit_replace_copy_if` | 0.9× | 0.7× | 28× | 1.1× | 0.7× | 7.8× |
| `bit_replace_if` | 7.6× | 101× | 1,462× | 6.3× | 55× | 2,561× |
| `bit_reverse` | 0.4× | 0.5× | 1.7× | 0.7× | 0.7× | 1.4× |
| `bit_reverse_copy` | 0.4× | 0.5× | 2.1× | 0.9× | 0.9× | 4.7× |
| `bit_rotate` | 6.1× | 3.8× | 18× | 4.1× | 2.4× | 3.0× |
| `bit_rotate_copy` | 0.5× | 0.4× | 6.8× | 0.9× | 0.6× | 3.2× |
| `bit_sample` | 1.1× | 1.6× | 1.6× | 4.3× | 5.0× | 5.3× |
| `bit_search` | 3.5× | 8.5× | 21× | 1.4× | 4.0× | 14× |
| `bit_search_n` | 0.5× | 2.1× | 15× | 0.5× | 1.4× | 10× |
| `bit_set_difference` | 1.8× | 1.4× | 0.5× | 1.8× | 2.0× | 1.1× |
| `bit_set_intersection` | 1.8× | 1.5× | 0.6× | 1.7× | 1.8× | 1.2× |
| `bit_set_symmetric_difference` | 1.9× | 1.2× | 0.6× | 1.7× | 1.1× | 0.8× |
| `bit_set_union` | 1.9× | 1.1× | 0.6× | 1.7× | 1.1× | 0.9× |
| `bit_shift_left` | 1.0× | 0.6× | 1.0× | 0.5× | 0.7× | 1.0× |
| `bit_shift_right` | 0.8× | 0.6× | 1.0× | 0.5× | 0.6× | 1.4× |
| `bit_shuffle` | 0.9× | 0.9× | 1.2× | 8.4× | 8.8× | 9.4× |
| `bit_sort` | 29× | 152× | 1,454× | 28× | 72× | 1,197× |
| `bit_sort_heap` | 39× | 227× | 3,020× | 136× | 395× | 5,240× |
| `bit_stable_partition` | 8.2× | 27× | 423× | 7.8× | 13× | 683× |
| `bit_stable_sort` | 49× | 201× | 1,734× | 34× | 64× | 1,143× |
| `bit_starts_with` | 1.2× | 0.8× | 14× | 1.0× | 0.7× | 4.6× |
| `bit_swap_ranges` | 5.2× | 24× | 152× | 0.7× | 0.8× | 1.0× |
| `bit_transform` | 0.8× | 0.3× | 1.0× | 0.7× | 0.4× | 1.3× |
| `bit_unique` | 1.8× | 16× | 106× | 2.7× | 11× | 110× |
| `bit_unique_copy` | 3.9× | 25× | 157× | 4.7× | 19× | 125× |
| `bit_upper_bound` | 4.9× | 1.8× | 1.4× | 2.7× | 1.3× | 1.3× |

### `bit_array` beside `std::array<unsigned char, N>`

| Algorithm | GCC, 64 | GCC, 128 | Clang, 64 | Clang, 128 |
| :-- | --: | --: | --: | --: |
| `bit_adjacent_find` | 38× | 52× | 37× | 75× |
| `bit_all_of` | 3.0× | 5.0× | 68× | 132× |
| `bit_any_of` | 3.5× | 6.1× | 67× | 132× |
| `bit_binary_search` | 29× | 30× | 14× | 19× |
| `bit_contains` | 9.3× | 8.5× | 8.7× | 11× |
| `bit_copy_backward` | 1.0× | 1.0× | 3.1× | 4.4× |
| `bit_copy` | 1.0× | 1.0× | 3.1× | 4.9× |
| `bit_copy_if` | 170× | 361× | 75× | 171× |
| `bit_copy_n` | 1.0× | 1.0× | 3.4× | 4.1× |
| `bit_count` | 35× | 85× | 23× | 44× |
| `bit_count_if` | 42× | 84× | 28× | 55× |
| `bit_ends_with` | 4.3× | 8.7× | 3.6× | 11× |
| `bit_equal` | 4.2× | 2.5× | 3.4× | 11× |
| `bit_equal_range` | 57× | 57× | 30× | 38× |
| `bit_fill` | 2.0× | 3.0× | 3.7× | 5.1× |
| `bit_fill_n` | 1.7× | 3.8× | 3.7× | 5.1× |
| `bit_find_end` | 6.2× | 5.5× | 4.2× | 4.1× |
| `bit_find_first_of` | 16× | 11× | 33× | 23× |
| `bit_find` | 8.5× | 11× | 7.8× | 12× |
| `bit_find_if` | 38× | 23× | 34× | 24× |
| `bit_find_if_not` | 40× | 21× | 33× | 24× |
| `bit_find_last` | 41× | 41× | 34× | 81× |
| `bit_find_last_if` | 30× | 21× | 34× | 79× |
| `bit_find_last_if_not` | 1.9× | 3.7× | 34× | 80× |
| `bit_fold_left_first` | 27× | 28× |  |  |
| `bit_fold_left_first_with_iter` | 19× | 28× |  |  |
| `bit_fold_left` | 17× | 29× | 3.2× | 19× |
| `bit_fold_left_with_iter` | 17× | 29× | 2.2× | 16× |
| `bit_fold_right` | 20× | 33× |  |  |
| `bit_fold_right_last` | 18× | 33× |  |  |
| `bit_for_each` | 2.2× | 0.7× | 1.4× | 0.6× |
| `bit_for_each_n` | 2.2× | 0.7× | 0.1× | 0.6× |
| `bit_generate_counter` | 1.0× | 2.0× | 3.0× | 4.0× |
| `bit_generate` | 337× | 732× | 319× | 701× |
| `bit_generate_n` | 338× | 740× | 318× | 704× |
| `bit_inplace_merge` | 186× | 309× | 313× | 141× |
| `bit_is_heap` | 138× | 425× | 19× | 79× |
| `bit_is_heap_until` | 133× | 269× | 35× | 80× |
| `bit_is_partitioned` | 42× | 29× | 66× | 37× |
| `bit_is_permutation` | 117× | 195× | 45× | 91× |
| `bit_is_sorted` | 72× | 48× | 38× | 16× |
| `bit_is_sorted_until` | 115× | 54× | 50× | 15× |
| `bit_lexicographical_compare` | 8.5× | 4.4× | 6.5× | 8.3× |
| `bit_lower_bound` | 29× | 30× | 15× | 18× |
| `bit_make_heap` | 235× | 532× | 471× | 917× |
| `bit_max_element` | 140× | 367× | 164× | 382× |
| `bit_max` | 8.1× | 8.9× | 3.1× | 16× |
| `bit_min_element` | 134× | 360× | 106× | 258× |
| `bit_min` | 10× | 11× | 3.0× | 16× |
| `bit_minmax_element` | 66× | 100× | 38× | 56× |
| `bit_minmax` | 6.6× | 8.4× | 7.2× | 11× |
| `bit_mismatch` | 99× | 55× | 8.0× | 9.8× |
| `bit_move_backward` | 1.0× | 1.0× | 3.7× | 5.1× |
| `bit_move` | 1.0× | 1.0× | 3.7× | 5.2× |
| `bit_next_permutation` | 112× | 6.9× | 178× | 6.3× |
| `bit_none_of` | 3.7× | 6.1× | 68× | 132× |
| `bit_nth_element` | 286× | 558× | 195× | 67× |
| `bit_partial_sort_copy` | 745× | 1,903× | 1,514× | 4,190× |
| `bit_partial_sort` | 846× | 2,158× | 1,465× | 781× |
| `bit_partition_copy` | 113× | 202× | 142× | 306× |
| `bit_partition` | 151× | 142× | 146× | 242× |
| `bit_partition_point` | 30× | 28× | 17× | 18× |
| `bit_pop_heap` | 16× | 12× | 18× | 27× |
| `bit_prev_permutation` | 111× | 8.8× | 167× | 6.6× |
| `bit_push_heap` | 5.3× | 3.5× | 1.0× | 0.3× |
| `bit_remove_copy` | 171× | 382× | 82× | 179× |
| `bit_remove_copy_if` | 167× | 381× | 76× | 164× |
| `bit_remove` | 165× | 184× | 86× | 252× |
| `bit_remove_if` | 169× | 193× | 82× | 261× |
| `bit_replace_copy` | 2.1× | 4.2× | 3.6× | 5.8× |
| `bit_replace_copy_if` | 1.8× | 2.7× | 3.8× | 4.9× |
| `bit_replace` | 168× | 361× | 5.8× | 11× |
| `bit_replace_if` | 169× | 367× | 3.6× | 5.0× |
| `bit_reverse_copy` | 2.2× | 4.2× | 3.1× | 4.6× |
| `bit_reverse` | 10.0× | 10× | 11× | 11× |
| `bit_rotate_copy` | 3.7× | 5.6× | 5.0× | 6.0× |
| `bit_rotate` | 13× | 1.3× | 81× | 3.2× |
| `bit_sample` | 6.8× | 4.9× | 28× | 15× |
| `bit_search` | 5.0× | 5.5× | 4.1× | 3.2× |
| `bit_search_n` | 3.6× | 3.2× | 1.7× | 3.2× |
| `bit_shift_left` | 22× | 26× | 20× | 1.7× |
| `bit_shift_right` | 23× | 23× | 20× | 1.9× |
| `bit_shuffle` | 2.1× | 1.0× | 14× | 7.5× |
| `bit_sort` | 611× | 1,361× | 1,917× | 378× |
| `bit_sort_heap` | 895× | 2,077× | 2,710× | 1,472× |
| `bit_stable_partition` | 171× | 143× | 146× | 247× |
| `bit_stable_sort` | 1,036× | 2,104× | 622× | 794× |
| `bit_starts_with` | 4.3× | 7.0× | 3.6× | 11× |
| `bit_swap_ranges` | 128× | 259× | 10× | 11× |
| `bit_transform` | 77× | 156× | 3.4× | 5.7× |
| `bit_unique_copy` | 187× | 25× | 117× | 26× |
| `bit_unique` | 9.6× | 35× | 83× | 24× |
| `bit_upper_bound` | 25× | 30× | 18× | 19× |

### The bitwise assignments

`|=`, `&=` and `^=` in place, in nanoseconds, the slowest of the three. A `bit_set` counts as it writes, in one pass,
so asking for the count afterwards is free, where `dynamic_bitset` and `std::bitset` make a second pass.

| Bits | GCC, `bit_set` | GCC, `bit_valarray` | GCC, `dynamic_bitset` | Clang, `bit_set` | Clang, `bit_valarray` | Clang, `dynamic_bitset` |
| :-- | --: | --: | --: | --: | --: | --: |
| 64 | 2.5 | 2.6 | 2.6 | 2.8 | 2.6 | 2.6 |
| 1,000 | 9.6 | 3.8 | 3.8 | 6.6 | 4.1 | 4.1 |
| 100,000 | 756.7 | 178.6 | 175.3 | 445.6 | 262.1 | 261.8 |
| 64 and the count | 2.6 |  | 2.5 | 2.8 |  | 2.6 |
| 1,000 and the count | 12.0 |  | 12.8 | 6.9 |  | 7.8 |
| 100,000 and the count | 756.4 |  | 791.4 | 440.7 |  | 624.4 |

| Bits | GCC, `bit_fixed_set` | GCC, `bitset` | Clang, `bit_fixed_set` | Clang, `bitset` |
| :-- | --: | --: | --: | --: |
| 64 | 0.4 | 0.4 | 2.6 | 2.6 |
| 128 | 2.7 | 2.7 | 2.7 | 2.7 |
| 1,000 | 2.9 | 2.9 | 2.8 | 3.1 |
| 64 and the count | 0.4 | 0.4 | 0.4 | 0.4 |
| 128 and the count | 0.7 | 0.7 | 0.7 | 0.7 |
| 1,000 and the count | 6.5 | 6.3 | 4.8 | 4.6 |

## Running it

The benchmarks are the five `benchmark/src/sequence/sweep_*.cpp`, built with `-march=broadwell`. Build them in Release,
with GCC against libstdc++ and with Clang against libc++, run each with JSON output, and render the tables:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.sweep_{nonmodifying,modifying,sorting,sets,operators}
for family in nonmodifying modifying sorting sets operators; do
        build/benchmark/benchmark.sequence.sweep_$family --benchmark_repetitions=3 --benchmark_out=gcc-$family.json --benchmark_out_format=json
done
# the same again with Clang and -DCMAKE_CXX_FLAGS=-stdlib=libc++, writing clang-*.json
python3 tools/sweep-table.py GCC=gcc-{nonmodifying,modifying,sorting,sets}.json \
        Clang=clang-{nonmodifying,modifying,sorting,sets}.json
python3 tools/sweep-table.py GCC=gcc-operators.json Clang=clang-operators.json --operators
```

`--behind` lists each timing that trails its fastest rival instead. Run it on an idle machine: most of these tests take
nanoseconds, and a build alongside them moves every number in the tables.
