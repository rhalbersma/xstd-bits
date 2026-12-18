//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_HPP
#define XSTD_BITS_BIT_ALGORITHM_HPP

// [alg.nonmodifying], non-modifying sequence operations
#include <xstd/bits/bit_algorithm/bit_all_of.hpp>                    // IWYU pragma: export; bit_all_of
#include <xstd/bits/bit_algorithm/bit_any_of.hpp>                    // IWYU pragma: export; bit_any_of
#include <xstd/bits/bit_algorithm/bit_none_of.hpp>                   // IWYU pragma: export; bit_none_of
#include <xstd/bits/bit_algorithm/bit_contains.hpp>                  // IWYU pragma: export; bit_contains
#include <xstd/bits/bit_algorithm/bit_for_each.hpp>                  // IWYU pragma: export; bit_for_each
#include <xstd/bits/bit_algorithm/bit_for_each_n.hpp>                // IWYU pragma: export; bit_for_each_n
#include <xstd/bits/bit_algorithm/bit_find.hpp>                      // IWYU pragma: export; bit_find
#include <xstd/bits/bit_algorithm/bit_find_if.hpp>                   // IWYU pragma: export; bit_find_if
#include <xstd/bits/bit_algorithm/bit_find_if_not.hpp>               // IWYU pragma: export; bit_find_if_not
#include <xstd/bits/bit_algorithm/bit_find_last.hpp>                 // IWYU pragma: export; bit_find_last
#include <xstd/bits/bit_algorithm/bit_find_last_if.hpp>              // IWYU pragma: export; bit_find_last_if
#include <xstd/bits/bit_algorithm/bit_find_last_if_not.hpp>          // IWYU pragma: export; bit_find_last_if_not
#include <xstd/bits/bit_algorithm/bit_find_end.hpp>                  // IWYU pragma: export; bit_find_end
#include <xstd/bits/bit_algorithm/bit_find_first_of.hpp>             // IWYU pragma: export; bit_find_first_of
#include <xstd/bits/bit_algorithm/bit_adjacent_find.hpp>             // IWYU pragma: export; bit_adjacent_find
#include <xstd/bits/bit_algorithm/bit_count.hpp>                     // IWYU pragma: export; bit_count
#include <xstd/bits/bit_algorithm/bit_count_if.hpp>                  // IWYU pragma: export; bit_count_if
#include <xstd/bits/bit_algorithm/bit_mismatch.hpp>                  // IWYU pragma: export; bit_mismatch
#include <xstd/bits/bit_algorithm/bit_equal.hpp>                     // IWYU pragma: export; bit_equal
#include <xstd/bits/bit_algorithm/bit_is_permutation.hpp>            // IWYU pragma: export; bit_is_permutation
#include <xstd/bits/bit_algorithm/bit_search.hpp>                    // IWYU pragma: export; bit_search
#include <xstd/bits/bit_algorithm/bit_search_n.hpp>                  // IWYU pragma: export; bit_search_n
#include <xstd/bits/bit_algorithm/bit_starts_with.hpp>               // IWYU pragma: export; bit_starts_with
#include <xstd/bits/bit_algorithm/bit_ends_with.hpp>                 // IWYU pragma: export; bit_ends_with
#include <xstd/bits/bit_algorithm/bit_fold_left.hpp>                 // IWYU pragma: export; bit_fold_left
#include <xstd/bits/bit_algorithm/bit_fold_left_first.hpp>           // IWYU pragma: export; bit_fold_left_first
#include <xstd/bits/bit_algorithm/bit_fold_right.hpp>                // IWYU pragma: export; bit_fold_right
#include <xstd/bits/bit_algorithm/bit_fold_right_last.hpp>           // IWYU pragma: export; bit_fold_right_last
#include <xstd/bits/bit_algorithm/bit_fold_left_with_iter.hpp>       // IWYU pragma: export; bit_fold_left_with_iter
#include <xstd/bits/bit_algorithm/bit_fold_left_first_with_iter.hpp> // IWYU pragma: export; bit_fold_left_first_with_iter

// [alg.modifying.operations], mutating sequence operations
#include <xstd/bits/bit_algorithm/bit_copy.hpp>            // IWYU pragma: export; bit_copy
#include <xstd/bits/bit_algorithm/bit_copy_n.hpp>          // IWYU pragma: export; bit_copy_n
#include <xstd/bits/bit_algorithm/bit_copy_if.hpp>         // IWYU pragma: export; bit_copy_if
#include <xstd/bits/bit_algorithm/bit_copy_backward.hpp>   // IWYU pragma: export; bit_copy_backward
#include <xstd/bits/bit_algorithm/bit_move.hpp>            // IWYU pragma: export; bit_move
#include <xstd/bits/bit_algorithm/bit_move_backward.hpp>   // IWYU pragma: export; bit_move_backward
#include <xstd/bits/bit_algorithm/bit_swap_ranges.hpp>     // IWYU pragma: export; bit_swap_ranges
#include <xstd/bits/bit_algorithm/bit_transform.hpp>       // IWYU pragma: export; bit_transform
#include <xstd/bits/bit_algorithm/bit_replace.hpp>         // IWYU pragma: export; bit_replace
#include <xstd/bits/bit_algorithm/bit_replace_if.hpp>      // IWYU pragma: export; bit_replace_if
#include <xstd/bits/bit_algorithm/bit_replace_copy.hpp>    // IWYU pragma: export; bit_replace_copy
#include <xstd/bits/bit_algorithm/bit_replace_copy_if.hpp> // IWYU pragma: export; bit_replace_copy_if
#include <xstd/bits/bit_algorithm/bit_fill.hpp>            // IWYU pragma: export; bit_fill
#include <xstd/bits/bit_algorithm/bit_fill_n.hpp>          // IWYU pragma: export; bit_fill_n
#include <xstd/bits/bit_algorithm/bit_generate.hpp>        // IWYU pragma: export; bit_generate
#include <xstd/bits/bit_algorithm/bit_generate_n.hpp>      // IWYU pragma: export; bit_generate_n
#include <xstd/bits/bit_algorithm/bit_remove.hpp>          // IWYU pragma: export; bit_remove
#include <xstd/bits/bit_algorithm/bit_remove_if.hpp>       // IWYU pragma: export; bit_remove_if
#include <xstd/bits/bit_algorithm/bit_remove_copy.hpp>     // IWYU pragma: export; bit_remove_copy
#include <xstd/bits/bit_algorithm/bit_remove_copy_if.hpp>  // IWYU pragma: export; bit_remove_copy_if
#include <xstd/bits/bit_algorithm/bit_unique.hpp>          // IWYU pragma: export; bit_unique
#include <xstd/bits/bit_algorithm/bit_unique_copy.hpp>     // IWYU pragma: export; bit_unique_copy
#include <xstd/bits/bit_algorithm/bit_reverse.hpp>         // IWYU pragma: export; bit_reverse
#include <xstd/bits/bit_algorithm/bit_reverse_copy.hpp>    // IWYU pragma: export; bit_reverse_copy
#include <xstd/bits/bit_algorithm/bit_rotate.hpp>          // IWYU pragma: export; bit_rotate
#include <xstd/bits/bit_algorithm/bit_rotate_copy.hpp>     // IWYU pragma: export; bit_rotate_copy
#include <xstd/bits/bit_algorithm/bit_sample.hpp>          // IWYU pragma: export; bit_sample
#include <xstd/bits/bit_algorithm/bit_shuffle.hpp>         // IWYU pragma: export; bit_shuffle
#include <xstd/bits/bit_algorithm/bit_shift_left.hpp>      // IWYU pragma: export; bit_shift_left
#include <xstd/bits/bit_algorithm/bit_shift_right.hpp>     // IWYU pragma: export; bit_shift_right

// [alg.sorting], sorting and related operations, with intersects and disjoint beside includes
#include <xstd/bits/bit_algorithm/bit_sort.hpp>                              // IWYU pragma: export; bit_sort
#include <xstd/bits/bit_algorithm/bit_stable_sort.hpp>                       // IWYU pragma: export; bit_stable_sort
#include <xstd/bits/bit_algorithm/bit_partial_sort.hpp>                      // IWYU pragma: export; bit_partial_sort
#include <xstd/bits/bit_algorithm/bit_partial_sort_copy.hpp>                 // IWYU pragma: export; bit_partial_sort_copy
#include <xstd/bits/bit_algorithm/bit_is_sorted.hpp>                         // IWYU pragma: export; bit_is_sorted
#include <xstd/bits/bit_algorithm/bit_is_sorted_until.hpp>                   // IWYU pragma: export; bit_is_sorted_until
#include <xstd/bits/bit_algorithm/bit_nth_element.hpp>                       // IWYU pragma: export; bit_nth_element
#include <xstd/bits/bit_algorithm/bit_lower_bound.hpp>                       // IWYU pragma: export; bit_lower_bound
#include <xstd/bits/bit_algorithm/bit_upper_bound.hpp>                       // IWYU pragma: export; bit_upper_bound
#include <xstd/bits/bit_algorithm/bit_equal_range.hpp>                       // IWYU pragma: export; bit_equal_range
#include <xstd/bits/bit_algorithm/bit_binary_search.hpp>                     // IWYU pragma: export; bit_binary_search
#include <xstd/bits/bit_algorithm/bit_is_partitioned.hpp>                    // IWYU pragma: export; bit_is_partitioned
#include <xstd/bits/bit_algorithm/bit_partition.hpp>                         // IWYU pragma: export; bit_partition
#include <xstd/bits/bit_algorithm/bit_stable_partition.hpp>                  // IWYU pragma: export; bit_stable_partition
#include <xstd/bits/bit_algorithm/bit_partition_copy.hpp>                    // IWYU pragma: export; bit_partition_copy
#include <xstd/bits/bit_algorithm/bit_partition_point.hpp>                   // IWYU pragma: export; bit_partition_point
#include <xstd/bits/bit_algorithm/bit_merge.hpp>                             // IWYU pragma: export; bit_merge
#include <xstd/bits/bit_algorithm/bit_inplace_merge.hpp>                     // IWYU pragma: export; bit_inplace_merge
#include <xstd/bits/bit_algorithm/bit_includes.hpp>                          // IWYU pragma: export; bit_includes
#include <xstd/bits/bit_algorithm/bit_intersects.hpp>                        // IWYU pragma: export; bit_intersects
#include <xstd/bits/bit_algorithm/bit_disjoint.hpp>                          // IWYU pragma: export; bit_disjoint
#include <xstd/bits/bit_algorithm/bit_set_union.hpp>                         // IWYU pragma: export; bit_set_union
#include <xstd/bits/bit_algorithm/bit_set_intersection.hpp>                  // IWYU pragma: export; bit_set_intersection
#include <xstd/bits/bit_algorithm/bit_set_difference.hpp>                    // IWYU pragma: export; bit_set_difference
#include <xstd/bits/bit_algorithm/bit_set_symmetric_difference.hpp>          // IWYU pragma: export; bit_set_symmetric_difference
#include <xstd/bits/bit_algorithm/bit_push_heap.hpp>                         // IWYU pragma: export; bit_push_heap
#include <xstd/bits/bit_algorithm/bit_pop_heap.hpp>                          // IWYU pragma: export; bit_pop_heap
#include <xstd/bits/bit_algorithm/bit_make_heap.hpp>                         // IWYU pragma: export; bit_make_heap
#include <xstd/bits/bit_algorithm/bit_sort_heap.hpp>                         // IWYU pragma: export; bit_sort_heap
#include <xstd/bits/bit_algorithm/bit_is_heap.hpp>                           // IWYU pragma: export; bit_is_heap
#include <xstd/bits/bit_algorithm/bit_is_heap_until.hpp>                     // IWYU pragma: export; bit_is_heap_until
#include <xstd/bits/bit_algorithm/bit_min.hpp>                               // IWYU pragma: export; bit_min
#include <xstd/bits/bit_algorithm/bit_max.hpp>                               // IWYU pragma: export; bit_max
#include <xstd/bits/bit_algorithm/bit_minmax.hpp>                            // IWYU pragma: export; bit_minmax
#include <xstd/bits/bit_algorithm/bit_min_element.hpp>                       // IWYU pragma: export; bit_min_element
#include <xstd/bits/bit_algorithm/bit_max_element.hpp>                       // IWYU pragma: export; bit_max_element
#include <xstd/bits/bit_algorithm/bit_minmax_element.hpp>                    // IWYU pragma: export; bit_minmax_element
#include <xstd/bits/bit_algorithm/bit_lexicographical_compare.hpp>           // IWYU pragma: export; bit_lexicographical_compare
#include <xstd/bits/bit_algorithm/bit_lexicographical_compare_three_way.hpp> // IWYU pragma: export; bit_lexicographical_compare_three_way
#include <xstd/bits/bit_algorithm/bit_next_permutation.hpp>                  // IWYU pragma: export; bit_next_permutation
#include <xstd/bits/bit_algorithm/bit_prev_permutation.hpp>                  // IWYU pragma: export; bit_prev_permutation

#endif // XSTD_BITS_BIT_ALGORITHM_HPP
