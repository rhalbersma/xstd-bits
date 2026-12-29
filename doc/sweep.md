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

Of the 1,504 timings, 1,340 are first or tied, a tie being within a tenth or 0.7 ns. Of the 164 others, seven are on a
`bit_array`: `push_heap`, `shuffle` and the summing `for_each` below.

- **Copies, reversals and shifts of 1,000 bits.** Sixteen blocks are too few to repay the masks at either end, while a
  byte loop or `dynamic_bitset` starts at once. The gap runs from 1 to 16 ns. At 100,000 bits only two of them still
  trail, both under Clang: `copy_backward` by 23 ns and `transform` by 15 ns.
- **A few nanoseconds at 64 bits.** A `bit_vector` learns its length and its first bit's offset at run time. A window
  within one block takes a short path, which mostly ties the byte loop or trails it by 1 to 3 ns. `reverse` and
  `rotate_copy` trail by 3 to 5 ns, and `search_n` by up to 8. A `bit_array` knows both when it is compiled and pays
  neither.
- **`dynamic_bitset` from its first bit.** Its members work on the whole bitset, with no window to mask, so `find`,
  `count`, `any` and their kin are 1 to 2 ns ahead at 64 bits, and up to 5 ns at 1,000. Under GCC its `count` is also
  ahead at 100,000 bits, 0.5 µs to 0.7 µs.
- **The set operations at 100,000 bits.** A `bit_set` stores its count, so `size()` takes no time, and each operation
  ends by counting the bits it wrote. `dynamic_bitset` does not count until it is asked, and the bitwise assignments
  below time it both ways.
- **A function that costs nothing.** `for_each` hands every bool to a function, and `generate` takes every bool from
  one. Where that function only adds to a sum or a counter, the compiler vectorizes it over bytes, while bits must
  first be shifted out of a block or into one. With a function that does any work, such as the xorshift timed as
  `generate`, the two are within a sixth; `for_each` sums its bools, and `generate_counter` counts by threes.
- **`shuffle` under GCC.** It takes a fifth longer than over bytes at 64 bits, an eighth longer at 1,000, and is level or
  ahead above that.
- **`push_heap`.** It reads one position and mostly stops there, and reading a bit takes a shift and a mask.

## The results

### Any width

| Algorithm | GCC, 64 | GCC, 1,000 | GCC, 100,000 | Clang, 64 | Clang, 1,000 | Clang, 100,000 |
| :-- | --: | --: | --: | --: | --: | --: |
| `bit_adjacent_find` | 4.7× | 11× | 13× | 2.0× | 7.0× | 14× |
| `bit_all_of` | 0.8× | 0.7× | 3.5× | 0.6× | 0.7× | 4.2× |
| `bit_any_of` | 0.5× | 0.9× | 4.5× | 0.6× | 0.6× | 6.6× |
| `bit_binary_search` | 12× | 16× | 27× | 6.5× | 11× | 20× |
| `bit_contains` | 0.5× | 0.9× | 4.5× | 0.5× | 0.7× | 4.4× |
| `bit_copy` | 0.5× | 0.5× | 1.4× | 0.7× | 0.3× | 0.9× |
| `bit_copy_backward` | 0.5× | 0.9× | 33× | 0.6× | 0.6× | 0.8× |
| `bit_copy_if` | 17× | 68× | 550× | 14× | 50× | 970× |
| `bit_copy_n` | 0.4× | 0.3× | 1.3× | 0.6× | 0.3× | 1.0× |
| `bit_count` | 0.4× | 1.1× | 0.7× | 0.7× | 0.7× | 1.0× |
| `bit_count_if` | 0.4× | 1.1× | 0.9× | 0.5× | 0.7× | 1.0× |
| `bit_disjoint` | 0.8× | 1.7× | 2.0× | 0.9× | 2.9× | 4.5× |
| `bit_ends_with` | 0.6× | 0.9× | 13× | 0.6× | 1.1× | 4.4× |
| `bit_equal` | 0.9× | 0.7× | 1.0× | 0.8× | 0.5× | 1.0× |
| `bit_equal_range` | 5.0× | 2.7× | 3.5× | 5.0× | 2.7× | 2.3× |
| `bit_fill` | 0.6× | 2.6× | 1.1× | 0.6× | 1.5× | 1.0× |
| `bit_fill_n` | 0.6× | 2.7× | 1.1× | 0.6× | 1.1× | 1.0× |
| `bit_find` | 0.3× | 1.2× | 8.5× | 0.4× | 1.0× | 4.4× |
| `bit_find_end` | 2.4× | 6.3× | 5.7× | 1.8× | 2.8× | 2.8× |
| `bit_find_first_of` | 3.3× | 3.2× | 25× | 5.1× | 32× | 219× |
| `bit_find_if` | 0.3× | 2.2× | 8.7× | 0.3× | 0.8× | 4.3× |
| `bit_find_if_not` | 4.1× | 3.6× | 23× | 9.4× | 31× | 275× |
| `bit_find_last` | 5.6× | 4.9× | 27× | 10× | 30× | 274× |
| `bit_find_last_if` | 5.5× | 4.9× | 28× | 12× | 28× | 283× |
| `bit_find_last_if_not` | 1.8× | 2.5× | 15× | 10× | 34× | 275× |
| `bit_fold_left` | 4.2× | 16× | 14× | 4.5× | 6.5× | 11× |
| `bit_fold_left_first` | 4.1× | 12× | 14× |  |  |  |
| `bit_fold_left_first_with_iter` | 4.0× | 12× | 15× |  |  |  |
| `bit_fold_left_with_iter` | 4.2× | 16× | 13× | 4.5× | 6.9× | 12× |
| `bit_fold_right` | 4.6× | 18× | 16× |  |  |  |
| `bit_fold_right_last` | 4.3× | 14× | 16× |  |  |  |
| `bit_for_each` | 1.4× | 2.0× | 2.1× | 1.0× | 1.2× | 1.3× |
| `bit_for_each_n` | 1.3× | 2.0× | 2.1× | 1.0× | 1.3× | 1.3× |
| `bit_generate` | 0.9× | 1.0× | 1.0× | 0.9× | 1.0× | 1.0× |
| `bit_generate_counter` | 0.7× | 0.6× | 0.6× | 0.4× | 0.4× | 0.5× |
| `bit_generate_n` | 0.9× | 1.0× | 1.0× | 0.9× | 1.0× | 1.0× |
| `bit_includes` | 0.5× | 2.5× | 2.8× | 0.6× | 2.7× | 4.6× |
| `bit_inplace_merge` | 6.9× | 19× | 39× | 26× | 48× | 265× |
| `bit_intersects` | 0.8× | 2.0× | 1.9× | 0.8× | 3.0× | 4.5× |
| `bit_is_heap` | 13× | 13× | 13× | 8.4× | 9.0× | 12× |
| `bit_is_heap_until` | 13× | 13× | 13× | 8.4× | 8.4× | 11× |
| `bit_is_partitioned` | 5.0× | 3.5× | 22× | 5.5× | 29× | 264× |
| `bit_is_permutation` | 12× | 31× | 36× | 18× | 40× | 70× |
| `bit_is_sorted` | 7.9× | 27× | 235× | 7.5× | 26× | 230× |
| `bit_is_sorted_until` | 7.6× | 26× | 236× | 6.3× | 28× | 219× |
| `bit_lexicographical_compare` | 0.8× | 0.8× | 4.7× | 0.7× | 1.1× | 6.0× |
| `bit_lexicographical_compare_three_way` | 0.6× | 1.4× | 13× | 11× | 30× | 198× |
| `bit_lower_bound` | 3.8× | 2.1× | 2.0× | 2.8× | 1.6× | 1.4× |
| `bit_make_heap` | 14× | 45× | 471× | 27× | 65× | 680× |
| `bit_max` | 0.7× | 3.6× | 5.8× | 0.7× | 4.3× | 8.4× |
| `bit_max_element` | 11× | 41× | 282× | 18× | 85× | 908× |
| `bit_merge` | 8.3× | 36× | 44× | 18× | 105× | 280× |
| `bit_min` | 1.2× | 0.8× | 4.2× | 0.8× | 0.6× | 5.7× |
| `bit_min_element` | 13× | 41× | 250× | 12× | 77× | 636× |
| `bit_minmax` | 17× | 46× | 475× | 2.7× | 2.2× | 16× |
| `bit_minmax_element` | 7.2× | 77× | 622× | 9.8× | 57× | 510× |
| `bit_mismatch` | 15× | 33× | 299× | 1.1× | 1.9× | 16× |
| `bit_move` | 0.5× | 0.9× | 33× | 0.6× | 0.7× | 1.0× |
| `bit_move_backward` | 0.5× | 0.7× | 33× | 0.7× | 0.6× | 1.0× |
| `bit_next_permutation` | 4.3× | 18× | 106× | 5.0× | 30× | 186× |
| `bit_none_of` | 0.5× | 0.8× | 4.4× | 0.5× | 1.0× | 7.0× |
| `bit_nth_element` | 13× | 36× | 663× | 11× | 24× | 719× |
| `bit_partial_sort` | 33× | 185× | 2,011× | 84× | 376× | 5,073× |
| `bit_partial_sort_copy` | 39× | 408× | 3,252× | 89× | 991× | 7,033× |
| `bit_partition` | 7.1× | 25× | 437× | 6.8× | 20× | 808× |
| `bit_partition_copy` | 7.1× | 41× | 558× | 17× | 57× | 282× |
| `bit_partition_point` | 3.9× | 2.0× | 2.1× | 2.6× | 1.5× | 1.2× |
| `bit_pop_heap` | 2.1× | 3.0× | 4.9× | 2.7× | 4.3× | 9.3× |
| `bit_prev_permutation` | 4.3× | 17× | 101× | 4.4× | 29× | 183× |
| `bit_push_heap` | 0.4× | 0.4× | 0.4× | 0.3× | 0.3× | 0.3× |
| `bit_remove` | 10× | 36× | 507× | 6.2× | 16× | 689× |
| `bit_remove_copy` | 18× | 68× | 573× | 15× | 52× | 1,047× |
| `bit_remove_copy_if` | 15× | 62× | 764× | 18× | 65× | 971× |
| `bit_remove_if` | 9.8× | 38× | 495× | 5.0× | 18× | 631× |
| `bit_replace` | 9.8× | 94× | 2,733× | 7.4× | 55× | 2,244× |
| `bit_replace_copy` | 0.7× | 2.4× | 43× | 1.2× | 1.5× | 13× |
| `bit_replace_copy_if` | 0.7× | 1.1× | 28× | 0.7× | 0.6× | 8.7× |
| `bit_replace_if` | 8.7× | 88× | 1,476× | 8.3× | 54× | 2,268× |
| `bit_reverse` | 0.4× | 0.5× | 2.0× | 0.7× | 0.7× | 2.0× |
| `bit_reverse_copy` | 0.4× | 0.6× | 3.0× | 0.7× | 1.0× | 5.2× |
| `bit_rotate` | 6.2× | 3.6× | 22× | 5.5× | 2.5× | 2.8× |
| `bit_rotate_copy` | 0.4× | 0.6× | 7.5× | 0.4× | 0.7× | 3.0× |
| `bit_sample` | 1.7× | 1.7× | 1.8× | 4.0× | 4.8× | 4.5× |
| `bit_search` | 3.4× | 8.3× | 21× | 1.4× | 4.4× | 14× |
| `bit_search_n` | 1.2× | 2.6× | 13× | 0.4× | 1.4× | 12× |
| `bit_set_difference` | 2.0× | 1.3× | 0.4× | 1.8× | 1.4× | 0.7× |
| `bit_set_intersection` | 1.9× | 1.4× | 0.5× | 1.9× | 1.6× | 0.8× |
| `bit_set_symmetric_difference` | 1.8× | 1.3× | 0.5× | 1.8× | 1.5× | 0.8× |
| `bit_set_union` | 1.7× | 1.2× | 0.5× | 1.8× | 1.5× | 0.7× |
| `bit_shift_left` | 1.1× | 0.7× | 1.0× | 0.5× | 0.7× | 0.9× |
| `bit_shift_right` | 1.1× | 0.7× | 1.0× | 0.7× | 0.7× | 1.3× |
| `bit_shuffle` | 0.8× | 0.9× | 1.2× | 7.5× | 8.2× | 8.9× |
| `bit_sort` | 30× | 141× | 1,235× | 23× | 60× | 1,139× |
| `bit_sort_heap` | 42× | 237× | 2,740× | 149× | 372× | 4,993× |
| `bit_stable_partition` | 7.9× | 27× | 413× | 7.8× | 13× | 651× |
| `bit_stable_sort` | 47× | 209× | 1,662× | 59× | 65× | 1,151× |
| `bit_starts_with` | 0.7× | 1.0× | 13× | 0.7× | 0.9× | 4.4× |
| `bit_swap_ranges` | 5.7× | 31× | 151× | 0.8× | 0.8× | 1.0× |
| `bit_transform` | 0.7× | 0.4× | 1.0× | 0.8× | 0.4× | 0.9× |
| `bit_unique` | 2.3× | 15× | 131× | 2.7× | 9.1× | 102× |
| `bit_unique_copy` | 4.0× | 24× | 154× | 4.0× | 15× | 124× |
| `bit_upper_bound` | 3.8× | 2.1× | 1.4× | 2.6× | 1.4× | 1.3× |

### `bit_array` beside `std::array<unsigned char, N>`

| Algorithm | GCC, 64 | GCC, 128 | Clang, 64 | Clang, 128 |
| :-- | --: | --: | --: | --: |
| `bit_adjacent_find` | 68× | 68× | 37× | 74× |
| `bit_all_of` | 3.1× | 5.1× | 78× | 160× |
| `bit_any_of` | 3.4× | 6.2× | 110× | 197× |
| `bit_binary_search` | 25× | 29× | 14× | 15× |
| `bit_contains` | 6.6× | 9.2× | 7.1× | 9.7× |
| `bit_copy_backward` | 1.0× | 1.0× | 1.9× | 3.0× |
| `bit_copy` | 1.0× | 1.0× | 2.0× | 3.0× |
| `bit_copy_if` | 157× | 344× | 77× | 166× |
| `bit_copy_n` | 1.0× | 1.0× | 2.0× | 3.0× |
| `bit_count` | 43× | 85× | 23× | 44× |
| `bit_count_if` | 43× | 85× | 28× | 55× |
| `bit_ends_with` | 4.1× | 8.2× | 3.0× | 8.0× |
| `bit_equal` | 4.0× | 3.7× | 2.6× | 8.1× |
| `bit_equal_range` | 48× | 54× | 27× | 30× |
| `bit_fill` | 2.9× | 5.9× | 2.0× | 3.0× |
| `bit_fill_n` | 3.0× | 5.8× | 2.0× | 2.9× |
| `bit_find_end` | 6.7× | 8.7× | 4.4× | 5.0× |
| `bit_find_first_of` | 32× | 30× | 34× | 24× |
| `bit_find` | 6.8× | 9.2× | 6.7× | 9.2× |
| `bit_find_if` | 61× | 33× | 34× | 23× |
| `bit_find_if_not` | 60× | 36× | 33× | 23× |
| `bit_find_last` | 65× | 43× | 33× | 80× |
| `bit_find_last_if` | 38× | 24× | 26× | 60× |
| `bit_find_last_if_not` | 4.9× | 3.0× | 34× | 79× |
| `bit_fold_left_first` | 16× | 28× |  |  |
| `bit_fold_left_first_with_iter` | 16× | 28× |  |  |
| `bit_fold_left` | 17× | 29× | 3.0× | 19× |
| `bit_fold_left_with_iter` | 17× | 30× | 3.0× | 19× |
| `bit_fold_right` | 20× | 33× |  |  |
| `bit_fold_right_last` | 19× | 33× |  |  |
| `bit_for_each` | 2.2× | 0.6× | 1.4× | 0.5× |
| `bit_for_each_n` | 2.3× | 0.6× | 0.1× | 0.5× |
| `bit_generate_counter` | 1.0× | 2.0× | 2.5× | 3.8× |
| `bit_generate` | 341× | 710× | 310× | 699× |
| `bit_generate_n` | 339× | 742× | 312× | 704× |
| `bit_inplace_merge` | 133× | 326× | 446× | 153× |
| `bit_is_heap` | 117× | 335× | 20× | 76× |
| `bit_is_heap_until` | 129× | 326× | 37× | 77× |
| `bit_is_partitioned` | 63× | 42× | 62× | 38× |
| `bit_is_permutation` | 140× | 241× | 46× | 100× |
| `bit_is_sorted` | 96× | 66× | 21× | 15× |
| `bit_is_sorted_until` | 150× | 66× | 38× | 28× |
| `bit_lexicographical_compare` | 5.1× | 3.5× | 5.1× | 7.6× |
| `bit_lower_bound` | 26× | 28× | 15× | 16× |
| `bit_make_heap` | 227× | 464× | 469× | 872× |
| `bit_max_element` | 122× | 175× | 168× | 420× |
| `bit_max` | 8.2× | 8.9× | 3.1× | 15× |
| `bit_min_element` | 123× | 186× | 107× | 258× |
| `bit_min` | 11× | 12× | 2.5× | 16× |
| `bit_minmax_element` | 59× | 144× | 60× | 125× |
| `bit_minmax` | 6.5× | 8.5× | 7.1× | 11× |
| `bit_mismatch` | 140× | 112× | 8.5× | 9.3× |
| `bit_move_backward` | 1.0× | 1.0× | 1.9× | 3.1× |
| `bit_move` | 1.0× | 1.0× | 2.0× | 3.0× |
| `bit_next_permutation` | 148× | 11× | 155× | 7.1× |
| `bit_none_of` | 3.4× | 6.1× | 124× | 159× |
| `bit_nth_element` | 277× | 637× | 236× | 85× |
| `bit_partial_sort_copy` | 738× | 1,869× | 1,633× | 4,389× |
| `bit_partial_sort` | 807× | 2,545× | 1,613× | 827× |
| `bit_partition_copy` | 115× | 214× | 153× | 323× |
| `bit_partition` | 161× | 147× | 106× | 274× |
| `bit_partition_point` | 26× | 28× | 13× | 17× |
| `bit_pop_heap` | 8.5× | 9.5× | 17× | 32× |
| `bit_prev_permutation` | 182× | 11× | 163× | 7.8× |
| `bit_push_heap` | 1.6× | 1.5× | 1.0× | 0.1× |
| `bit_remove_copy` | 156× | 344× | 67× | 155× |
| `bit_remove_copy_if` | 154× | 366× | 68× | 160× |
| `bit_remove` | 166× | 168× | 65× | 329× |
| `bit_remove_if` | 155× | 176× | 67× | 331× |
| `bit_replace_copy` | 2.0× | 3.9× | 3.0× | 4.3× |
| `bit_replace_copy_if` | 3.0× | 6.2× | 2.0× | 3.0× |
| `bit_replace` | 142× | 396× | 4.6× | 8.7× |
| `bit_replace_if` | 146× | 330× | 2.0× | 3.1× |
| `bit_reverse_copy` | 2.2× | 4.4× | 2.3× | 4.3× |
| `bit_reverse` | 10× | 10× | 10.0× | 10× |
| `bit_rotate_copy` | 4.0× | 7.0× | 3.0× | 5.0× |
| `bit_rotate` | 13× | 1.2× | 69× | 2.5× |
| `bit_sample` | 7.8× | 5.2× | 51× | 15× |
| `bit_search` | 4.6× | 3.3× | 3.5× | 2.5× |
| `bit_search_n` | 3.8× | 2.6× | 1.3× | 3.5× |
| `bit_shift_left` | 20× | 25× | 20× | 20× |
| `bit_shift_right` | 20× | 21× | 20× | 22× |
| `bit_shuffle` | 1.6× | 0.9× | 15× | 7.6× |
| `bit_sort` | 570× | 1,363× | 2,120× | 370× |
| `bit_sort_heap` | 930× | 2,088× | 2,947× | 1,563× |
| `bit_stable_partition` | 164× | 136× | 155× | 222× |
| `bit_stable_sort` | 962× | 1,987× | 684× | 905× |
| `bit_starts_with` | 4.1× | 7.5× | 3.0× | 8.0× |
| `bit_swap_ranges` | 128× | 320× | 9.2× | 11× |
| `bit_transform` | 130× | 181× | 3.0× | 4.4× |
| `bit_unique_copy` | 161× | 35× | 94× | 25× |
| `bit_unique` | 8.8× | 30× | 75× | 24× |
| `bit_upper_bound` | 25× | 28× | 13× | 16× |

### The bitwise assignments

`|=`, `&=` and `^=` in place, in nanoseconds, the slowest of the three. A `bit_set` counts as it writes, in one pass,
so asking for the count afterwards is free, where `dynamic_bitset` and `std::bitset` make a second pass.

| Bits | GCC, `bit_set` | GCC, `bit_valarray` | GCC, `dynamic_bitset` | Clang, `bit_set` | Clang, `bit_valarray` | Clang, `dynamic_bitset` |
| :-- | --: | --: | --: | --: | --: | --: |
| 64 | 2.3 | 2.3 | 2.2 | 2.1 | 2.2 | 2.2 |
| 1,000 | 8.8 | 3.0 | 3.0 | 5.9 | 3.8 | 3.6 |
| 100,000 | 658.7 | 232.0 | 231.0 | 379.9 | 134.6 | 131.0 |
| 64 and the count | 2.3 |  | 2.2 | 2.3 |  | 2.1 |
| 1,000 and the count | 7.9 |  | 10.3 | 6.2 |  | 6.5 |
| 100,000 and the count | 657.8 |  | 765.8 | 398.9 |  | 444.8 |

| Bits | GCC, `bit_fixed_set` | GCC, `bitset` | Clang, `bit_fixed_set` | Clang, `bitset` |
| :-- | --: | --: | --: | --: |
| 64 | 0.3 | 0.3 | 2.3 | 2.3 |
| 128 | 2.3 | 2.3 | 2.4 | 2.4 |
| 1,000 | 2.8 | 2.9 | 2.8 | 2.9 |
| 64 and the count | 0.4 | 0.3 | 0.3 | 0.3 |
| 128 and the count | 0.6 | 0.6 | 0.6 | 0.6 |
| 1,000 and the count | 5.8 | 6.0 | 3.9 | 4.1 |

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
nanoseconds, and a build alongside them moves every number in the tables. A label may be given several files, and the
fastest time counts: these tables come from one full run and two shorter ones with `--benchmark_min_time=0.05s`, the
compilers taking turns, so that a slow spell of the machine does not fall on one family alone.
