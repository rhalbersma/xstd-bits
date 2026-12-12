# `<xstd/bits/bit_algorithm.hpp>`

```cpp
namespace xstd::ranges {
  // [alg.nonmodifying], non-modifying sequence operations
  // [alg.all.of], all of
  template<see below R>
    constexpr auto bit_all_of(const R& r) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_all_of(I first, S last) noexcept -> bool;

  // [alg.any.of], any of
  template<see below R>
    constexpr auto bit_any_of(const R& r) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_any_of(I first, S last) noexcept -> bool;

  // [alg.none.of], none of
  template<see below R>
    constexpr auto bit_none_of(const R& r) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_none_of(I first, S last) noexcept -> bool;

  // [alg.foreach], for each
  template<class R, class F>
      requires see below
    constexpr auto bit_for_each(R&& r, F f) -> ranges::for_each_result<ranges::borrowed_iterator_t<R>, F>;
  template<class R, class F>
      requires see below
    constexpr auto bit_for_each(R&& r, F f) -> ranges::for_each_result<ranges::borrowed_iterator_t<R>, F>;
  template<see below I, see below S, class F>
      requires invocable<F&, bool>
    constexpr auto bit_for_each(I first, S last, F f) -> ranges::for_each_result<I, F>;

  // [alg.find], find
  template<see below R>
    constexpr auto bit_find(R&& r, bool value) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_find(I first, S last, bool value) noexcept -> I;
  template<class R, class Pred>
      requires see below
    constexpr auto bit_find_if(R&& r, Pred pred) -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_find_if(I first, S last, Pred pred) -> I;

  // [alg.find.last], find last
  template<see below R>
    constexpr auto bit_find_last(R&& r, bool value) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_find_last(I first, S last, bool value) noexcept -> ranges::subrange<I>;

  // [alg.count], count
  template<see below R>
    constexpr auto bit_count(const R& r, bool value) noexcept -> ranges::range_difference_t<const R>;
  template<see below I, see below S>
    constexpr auto bit_count(I first, S last, bool value) noexcept -> iter_difference_t<I>;

  // [mismatch], mismatch
  template<class R1, class R2>
      requires see below
    constexpr auto bit_mismatch(R1&& r1, R2&& r2) noexcept
      -> ranges::mismatch_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>>;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_mismatch(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> ranges::mismatch_result<I1, I2>;

  // [alg.equal], equal
  template<class R1, class R2>
      requires see below
    constexpr auto bit_equal(const R1& r1, const R2& r2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_equal(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;

  // [alg.modifying.operations], mutating sequence operations
  // [alg.copy], copy
  template<see below R, see below O>
    constexpr auto bit_copy(R&& r, O out) noexcept -> ranges::copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_copy(I first, S last, O out) noexcept -> ranges::copy_result<I, O>;
  template<see below R, see below O>
    constexpr auto bit_copy_backward(R&& r, O out_last) noexcept
      -> ranges::copy_backward_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I1, see below S1, see below I2>
    constexpr auto bit_copy_backward(I1 first, S1 last, I2 out_last) noexcept
      -> ranges::copy_backward_result<I1, I2>;

  // [alg.move], move
  template<see below R, see below O>
    constexpr auto bit_move(R&& r, O out) noexcept -> ranges::move_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_move(I first, S last, O out) noexcept -> ranges::move_result<I, O>;

  // [alg.swap], swap
  template<see below R1, see below R2>
    constexpr auto bit_swap_ranges(R1&& r1, R2&& r2) noexcept
      -> ranges::swap_ranges_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>>;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_swap_ranges(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
      -> ranges::swap_ranges_result<I1, I2>;

  // [alg.transform], transform
  template<see below R, see below O, see below F>
    constexpr auto bit_transform(R&& r, O out, F f)
      -> ranges::unary_transform_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O, see below F>
    constexpr auto bit_transform(I first, S last, O out, F f) -> ranges::unary_transform_result<I, O>;
  template<see below R1, see below R2, see below O, see below F>
    constexpr auto bit_transform(R1&& r1, R2&& r2, O out, F f)
      -> ranges::binary_transform_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>, O>;
  template<see below I1, see below S1, see below I2, see below S2, see below O, see below F>
    constexpr auto bit_transform(I1 first1, S1 last1, I2 first2, S2 last2, O out, F f)
      -> ranges::binary_transform_result<I1, I2, O>;

  // [alg.fill], fill
  template<see below R>
    constexpr auto bit_fill(R&& r, bool value) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below O, see below S>
    constexpr auto bit_fill(O first, S last, bool value) noexcept -> O;

  // [alg.reverse], reverse
  template<see below R>
      requires see below
    constexpr auto bit_reverse(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_reverse(I first, S last) noexcept -> I;
  template<see below R, see below O>
    constexpr auto bit_reverse_copy(R&& r, O out) noexcept
      -> ranges::reverse_copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_reverse_copy(I first, S last, O out) noexcept -> ranges::reverse_copy_result<I, O>;

  // [alg.rotate], rotate
  template<see below R>
      requires see below
    constexpr auto bit_rotate(R&& r, ranges::iterator_t<R> middle) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_rotate(I first, I middle, S last) noexcept -> ranges::subrange<I>;
  template<see below R, see below O>
    constexpr auto bit_rotate_copy(R&& r, ranges::iterator_t<R> middle, O out) noexcept
      -> ranges::rotate_copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_rotate_copy(I first, I middle, S last, O out) noexcept -> ranges::rotate_copy_result<I, O>;

  // [alg.shift], shift
  template<see below R>
      requires see below
    constexpr auto bit_shift_left(R&& r, ranges::range_difference_t<R> n) noexcept
      -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_shift_left(I first, S last, iter_difference_t<I> n) noexcept -> ranges::subrange<I>;
  template<see below R>
      requires see below
    constexpr auto bit_shift_right(R&& r, ranges::range_difference_t<R> n) noexcept
      -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_shift_right(I first, S last, iter_difference_t<I> n) noexcept -> ranges::subrange<I>;

  // [alg.sorting], sorting and related operations
  template<see below R>
    constexpr auto bit_sort(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_sort(I first, S last) noexcept -> I;
  template<see below R1, see below R2>
    constexpr auto bit_partial_sort_copy(R1&& r, R2&& result) noexcept
      -> ranges::partial_sort_copy_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>>;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_partial_sort_copy(I1 first, S1 last, I2 result_first, S2 result_last) noexcept
      -> ranges::partial_sort_copy_result<I1, I2>;
  template<see below R>
    constexpr auto bit_is_sorted(const R& r) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_is_sorted(I first, S last) noexcept -> bool;
  template<see below R>
    constexpr auto bit_is_sorted_until(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_is_sorted_until(I first, S last) noexcept -> I;

  // [alg.binary.search], binary search
  template<see below R>
    constexpr auto bit_lower_bound(R&& r, bool value) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_lower_bound(I first, S last, bool value) noexcept -> I;
  template<see below R>
    constexpr auto bit_upper_bound(R&& r, bool value) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_upper_bound(I first, S last, bool value) noexcept -> I;
  template<see below R>
    constexpr auto bit_equal_range(R&& r, bool value) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_equal_range(I first, S last, bool value) noexcept -> ranges::subrange<I>;
  template<see below R>
    constexpr auto bit_binary_search(const R& r, bool value) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_binary_search(I first, S last, bool value) noexcept -> bool;

  // [alg.partitions], partitions
  template<see below R>
    constexpr auto bit_is_partitioned(const R& r) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_is_partitioned(I first, S last) noexcept -> bool;
  template<see below R>
    constexpr auto bit_partition(R&& r) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_partition(I first, S last) noexcept -> ranges::subrange<I>;
  template<see below R, see below O1, see below O2>
    constexpr auto bit_partition_copy(R&& r, O1 out_true, O2 out_false) noexcept
      -> ranges::partition_copy_result<ranges::borrowed_iterator_t<R>, O1, O2>;
  template<see below I, see below S, see below O1, see below O2>
    constexpr auto bit_partition_copy(I first, S last, O1 out_true, O2 out_false) noexcept
      -> ranges::partition_copy_result<I, O1, O2>;
  template<see below R>
    constexpr auto bit_partition_point(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_partition_point(I first, S last) noexcept -> I;

  // [alg.merge], merge
  template<see below R1, see below R2, see below O>
    constexpr auto bit_merge(R1&& r1, R2&& r2, O out) noexcept
      -> ranges::merge_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>, O>;
  template<see below I1, see below S1, see below I2, see below S2, see below O>
    constexpr auto bit_merge(I1 first1, S1 last1, I2 first2, S2 last2, O out) noexcept
      -> ranges::merge_result<I1, I2, O>;

  // [includes], includes, with intersects and disjoint beside it
  template<see below S>
    constexpr auto bit_includes(const S& s1, const type_identity_t<S>& s2) noexcept -> bool;
  template<see below S>
    constexpr auto bit_intersects(const S& s1, const type_identity_t<S>& s2) noexcept -> bool;
  template<see below S>
    constexpr auto bit_disjoint(const S& s1, const type_identity_t<S>& s2) noexcept -> bool;

  // [alg.set.operations], set operations, each returning the set
  template<see below S>
      requires requires (const S& s) { { s | s } -> same_as<S>; }
    constexpr auto bit_set_union(const S& s1, const type_identity_t<S>& s2) noexcept(see below) -> S;
  template<see below S>
      requires requires (const S& s) { { s & s } -> same_as<S>; }
    constexpr auto bit_set_intersection(const S& s1, const type_identity_t<S>& s2) noexcept(see below) -> S;
  template<see below S>
      requires requires (const S& s) { { s - s } -> same_as<S>; }
    constexpr auto bit_set_difference(const S& s1, const type_identity_t<S>& s2) noexcept(see below) -> S;
  template<see below S>
      requires requires (const S& s) { { s ^ s } -> same_as<S>; }
    constexpr auto bit_set_symmetric_difference(const S& s1, const type_identity_t<S>& s2) noexcept(see below) -> S;

  // [alg.heap.operations], heap operations
  template<see below R>
    constexpr auto bit_push_heap(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_push_heap(I first, S last) noexcept -> I;
  template<see below R>
    constexpr auto bit_pop_heap(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_pop_heap(I first, S last) noexcept -> I;
  template<see below R>
    constexpr auto bit_is_heap(const R& r) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_is_heap(I first, S last) noexcept -> bool;
  template<see below R>
    constexpr auto bit_is_heap_until(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_is_heap_until(I first, S last) noexcept -> I;

  // [alg.min.max], minimum and maximum
  template<see below R>
    constexpr auto bit_min(const R& r) noexcept -> bool;
  template<see below R>
    constexpr auto bit_max(const R& r) noexcept -> bool;
  template<see below R>
    constexpr auto bit_minmax(const R& r) noexcept -> ranges::minmax_result<bool>;
  template<see below R>
    constexpr auto bit_min_element(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_min_element(I first, S last) noexcept -> I;
  template<see below R>
    constexpr auto bit_max_element(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_max_element(I first, S last) noexcept -> I;
  template<see below R>
    constexpr auto bit_minmax_element(R&& r) noexcept
      -> ranges::minmax_element_result<ranges::borrowed_iterator_t<R>>;
  template<see below I, see below S>
    constexpr auto bit_minmax_element(I first, S last) noexcept -> ranges::minmax_element_result<I>;

  // [alg.three.way], three-way comparison algorithms
  template<class R1, class R2>
      requires see below
    constexpr auto bit_lexicographical_compare_three_way(const R1& r1, const R2& r2) noexcept -> strong_ordering;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_lexicographical_compare_three_way(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
      -> strong_ordering;

  // [alg.permutation.generators], permutations
  template<see below R>
    constexpr auto bit_next_permutation(R&& r) noexcept
      -> ranges::next_permutation_result<ranges::borrowed_iterator_t<R>>;
  template<see below I, see below S>
    constexpr auto bit_next_permutation(I first, S last) noexcept -> ranges::next_permutation_result<I>;
  template<see below R>
    constexpr auto bit_prev_permutation(R&& r) noexcept
      -> ranges::prev_permutation_result<ranges::borrowed_iterator_t<R>>;
  template<see below I, see below S>
    constexpr auto bit_prev_permutation(I first, S last) noexcept -> ranges::prev_permutation_result<I>;
}

namespace xstd {
  // the classic forms, of the sequence reading's iterators
  template<see below I> constexpr auto bit_all_of(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_any_of(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_none_of(I first, I last) noexcept -> bool;
  template<see below I, class F> constexpr auto bit_for_each(I first, I last, F f) -> F;
  template<see below I> constexpr auto bit_find(I first, I last, bool value) noexcept -> I;
  template<see below I, class Pred> constexpr auto bit_find_if(I first, I last, Pred pred) -> I;
  template<see below I> constexpr auto bit_count(I first, I last, bool value) noexcept -> iter_difference_t<I>;
  template<see below I1, see below I2>
    constexpr auto bit_mismatch(I1 first1, I1 last1, I2 first2) noexcept -> pair<I1, I2>;
  template<see below I1, see below I2>
    constexpr auto bit_mismatch(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> pair<I1, I2>;
  template<see below I1, see below I2>
    constexpr auto bit_equal(I1 first1, I1 last1, I2 first2) noexcept -> bool;
  template<see below I1, see below I2>
    constexpr auto bit_equal(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> bool;
  template<see below I, see below O> constexpr auto bit_copy(I first, I last, O out) noexcept -> O;
  template<see below I1, see below I2> constexpr auto bit_copy_backward(I1 first, I1 last, I2 out_last) noexcept -> I2;
  template<see below I, see below O> constexpr auto bit_move(I first, I last, O out) noexcept -> O;
  template<see below I1, see below I2> constexpr auto bit_swap_ranges(I1 first1, I1 last1, I2 first2) noexcept -> I2;
  template<see below I, see below O, see below F> constexpr auto bit_transform(I first, I last, O out, F f) -> O;
  template<see below I1, see below I2, see below O, see below F>
    constexpr auto bit_transform(I1 first1, I1 last1, I2 first2, O out, F f) -> O;
  template<see below O> constexpr auto bit_fill(O first, O last, bool value) noexcept -> void;
  template<see below I> constexpr auto bit_reverse(I first, I last) noexcept -> void;
  template<see below I, see below O> constexpr auto bit_reverse_copy(I first, I last, O out) noexcept -> O;
  template<see below I> constexpr auto bit_rotate(I first, I middle, I last) noexcept -> I;
  template<see below I, see below O> constexpr auto bit_rotate_copy(I first, I middle, I last, O out) noexcept -> O;
  template<see below I> constexpr auto bit_shift_left(I first, I last, iter_difference_t<I> n) noexcept -> I;
  template<see below I> constexpr auto bit_shift_right(I first, I last, iter_difference_t<I> n) noexcept -> I;
  template<see below I> constexpr auto bit_sort(I first, I last) noexcept -> void;
  template<see below I1, see below I2>
    constexpr auto bit_partial_sort_copy(I1 first, I1 last, I2 result_first, I2 result_last) noexcept -> I2;
  template<see below I> constexpr auto bit_is_sorted(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_is_sorted_until(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_lower_bound(I first, I last, bool value) noexcept -> I;
  template<see below I> constexpr auto bit_upper_bound(I first, I last, bool value) noexcept -> I;
  template<see below I> constexpr auto bit_equal_range(I first, I last, bool value) noexcept -> pair<I, I>;
  template<see below I> constexpr auto bit_binary_search(I first, I last, bool value) noexcept -> bool;
  template<see below I> constexpr auto bit_is_partitioned(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_partition(I first, I last) noexcept -> I;
  template<see below I, see below O1, see below O2>
    constexpr auto bit_partition_copy(I first, I last, O1 out_true, O2 out_false) noexcept -> pair<O1, O2>;
  template<see below I> constexpr auto bit_partition_point(I first, I last) noexcept -> I;
  template<see below I1, see below I2, see below O>
    constexpr auto bit_merge(I1 first1, I1 last1, I2 first2, I2 last2, O out) noexcept -> O;
  template<see below I> constexpr auto bit_push_heap(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_pop_heap(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_is_heap(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_is_heap_until(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_min_element(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_max_element(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_minmax_element(I first, I last) noexcept -> pair<I, I>;
  template<see below I1, see below I2>
    constexpr auto bit_lexicographical_compare_three_way(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
      -> strong_ordering;
  template<see below I> constexpr auto bit_next_permutation(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_prev_permutation(I first, I last) noexcept -> bool;
}
```

| Header | Declares |
| :----- | :------- |
| [`<xstd/bits/bit_algorithm/bit_all_of.hpp>`](bit_all_of.md) | `bit_all_of` |
| [`<xstd/bits/bit_algorithm/bit_any_of.hpp>`](bit_all_of.md) | `bit_any_of` |
| [`<xstd/bits/bit_algorithm/bit_none_of.hpp>`](bit_all_of.md) | `bit_none_of` |
| [`<xstd/bits/bit_algorithm/bit_for_each.hpp>`](bit_for_each.md) | `bit_for_each` |
| [`<xstd/bits/bit_algorithm/bit_find.hpp>`](bit_find.md) | `bit_find` |
| [`<xstd/bits/bit_algorithm/bit_find_if.hpp>`](bit_find.md) | `bit_find_if` |
| [`<xstd/bits/bit_algorithm/bit_find_last.hpp>`](bit_find.md) | `bit_find_last` |
| [`<xstd/bits/bit_algorithm/bit_count.hpp>`](bit_count.md) | `bit_count` |
| [`<xstd/bits/bit_algorithm/bit_mismatch.hpp>`](bit_mismatch.md) | `bit_mismatch` |
| [`<xstd/bits/bit_algorithm/bit_equal.hpp>`](bit_equal.md) | `bit_equal` |
| [`<xstd/bits/bit_algorithm/bit_copy.hpp>`](bit_copy.md) | `bit_copy` |
| [`<xstd/bits/bit_algorithm/bit_copy_backward.hpp>`](bit_copy.md) | `bit_copy_backward` |
| [`<xstd/bits/bit_algorithm/bit_move.hpp>`](bit_copy.md) | `bit_move` |
| [`<xstd/bits/bit_algorithm/bit_swap_ranges.hpp>`](bit_swap_ranges.md) | `bit_swap_ranges` |
| [`<xstd/bits/bit_algorithm/bit_transform.hpp>`](bit_transform.md) | `bit_transform` |
| [`<xstd/bits/bit_algorithm/bit_fill.hpp>`](bit_fill.md) | `bit_fill` |
| [`<xstd/bits/bit_algorithm/bit_reverse.hpp>`](bit_reverse.md) | `bit_reverse` |
| [`<xstd/bits/bit_algorithm/bit_reverse_copy.hpp>`](bit_reverse_copy.md) | `bit_reverse_copy` |
| [`<xstd/bits/bit_algorithm/bit_rotate.hpp>`](bit_rotate.md) | `bit_rotate` |
| [`<xstd/bits/bit_algorithm/bit_rotate_copy.hpp>`](bit_rotate_copy.md) | `bit_rotate_copy` |
| [`<xstd/bits/bit_algorithm/bit_shift_left.hpp>`](bit_shift_left.md) | `bit_shift_left` |
| [`<xstd/bits/bit_algorithm/bit_shift_right.hpp>`](bit_shift_left.md) | `bit_shift_right` |
| [`<xstd/bits/bit_algorithm/bit_sort.hpp>`](bit_sort.md) | `bit_sort` |
| [`<xstd/bits/bit_algorithm/bit_partial_sort_copy.hpp>`](bit_sort.md) | `bit_partial_sort_copy` |
| [`<xstd/bits/bit_algorithm/bit_is_sorted.hpp>`](bit_is_sorted.md) | `bit_is_sorted` |
| [`<xstd/bits/bit_algorithm/bit_is_sorted_until.hpp>`](bit_is_sorted.md) | `bit_is_sorted_until` |
| [`<xstd/bits/bit_algorithm/bit_lower_bound.hpp>`](bit_lower_bound.md) | `bit_lower_bound` |
| [`<xstd/bits/bit_algorithm/bit_upper_bound.hpp>`](bit_lower_bound.md) | `bit_upper_bound` |
| [`<xstd/bits/bit_algorithm/bit_equal_range.hpp>`](bit_lower_bound.md) | `bit_equal_range` |
| [`<xstd/bits/bit_algorithm/bit_binary_search.hpp>`](bit_lower_bound.md) | `bit_binary_search` |
| [`<xstd/bits/bit_algorithm/bit_is_partitioned.hpp>`](bit_is_sorted.md) | `bit_is_partitioned` |
| [`<xstd/bits/bit_algorithm/bit_partition.hpp>`](bit_partition.md) | `bit_partition` |
| [`<xstd/bits/bit_algorithm/bit_partition_copy.hpp>`](bit_partition.md) | `bit_partition_copy` |
| [`<xstd/bits/bit_algorithm/bit_partition_point.hpp>`](bit_partition_point.md) | `bit_partition_point` |
| [`<xstd/bits/bit_algorithm/bit_merge.hpp>`](bit_merge.md) | `bit_merge` |
| [`<xstd/bits/bit_algorithm/bit_includes.hpp>`](bit_includes.md) | `bit_includes` |
| [`<xstd/bits/bit_algorithm/bit_intersects.hpp>`](bit_includes.md) | `bit_intersects` |
| [`<xstd/bits/bit_algorithm/bit_disjoint.hpp>`](bit_includes.md) | `bit_disjoint` |
| [`<xstd/bits/bit_algorithm/bit_set_union.hpp>`](bit_set_union.md) | `bit_set_union` |
| [`<xstd/bits/bit_algorithm/bit_set_intersection.hpp>`](bit_set_union.md) | `bit_set_intersection` |
| [`<xstd/bits/bit_algorithm/bit_set_difference.hpp>`](bit_set_union.md) | `bit_set_difference` |
| [`<xstd/bits/bit_algorithm/bit_set_symmetric_difference.hpp>`](bit_set_union.md) | `bit_set_symmetric_difference` |
| [`<xstd/bits/bit_algorithm/bit_push_heap.hpp>`](bit_push_heap.md) | `bit_push_heap` |
| [`<xstd/bits/bit_algorithm/bit_pop_heap.hpp>`](bit_push_heap.md) | `bit_pop_heap` |
| [`<xstd/bits/bit_algorithm/bit_is_heap.hpp>`](bit_push_heap.md) | `bit_is_heap` |
| [`<xstd/bits/bit_algorithm/bit_is_heap_until.hpp>`](bit_push_heap.md) | `bit_is_heap_until` |
| [`<xstd/bits/bit_algorithm/bit_min.hpp>`](bit_min.md) | `bit_min` |
| [`<xstd/bits/bit_algorithm/bit_max.hpp>`](bit_min.md) | `bit_max` |
| [`<xstd/bits/bit_algorithm/bit_minmax.hpp>`](bit_min.md) | `bit_minmax` |
| [`<xstd/bits/bit_algorithm/bit_min_element.hpp>`](bit_min.md) | `bit_min_element` |
| [`<xstd/bits/bit_algorithm/bit_max_element.hpp>`](bit_min.md) | `bit_max_element` |
| [`<xstd/bits/bit_algorithm/bit_minmax_element.hpp>`](bit_min.md) | `bit_minmax_element` |
| [`<xstd/bits/bit_algorithm/bit_lexicographical_compare_three_way.hpp>`](bit_lexicographical_compare_three_way.md) | `bit_lexicographical_compare_three_way` |
| [`<xstd/bits/bit_algorithm/bit_next_permutation.hpp>`](bit_next_permutation.md) | `bit_next_permutation` |
| [`<xstd/bits/bit_algorithm/bit_prev_permutation.hpp>`](bit_next_permutation.md) | `bit_prev_permutation` |

Each algorithm has a header of its own under `<xstd/bits/bit_algorithm/>`, named after it, and the umbrella exports
them in the order `<algorithm>` gives their counterparts, `bit_intersects` and `bit_disjoint` beside
`bit_includes`. Each is specified as the `std::ranges` algorithm it is named after, *with* what the packing changes.
What every one of them changes is stated here once:

- **Every shape the standard gives.** Beside the range overload each sequence algorithm has the
  iterator-sentinel overload `ranges::` gives it and, in `xstd`, the classic form `<algorithm>` gives it. Both are
  the range overload applied to the window over `[first, last)`, with its results as iterators of the caller's
  types at the same positions; the classic forms return what `<algorithm>`'s do, so `bit_copy` returns the output
  iterator, `bit_fill`, `bit_reverse` and `bit_sort` return nothing, and `bit_mismatch` returns a `pair`. A
  classic form given a second range's start alone takes as many positions from it as the first range has.
  `bit_min`, `bit_max` and `bit_minmax` have the range overload alone, as `<algorithm>` gives their counterparts no
  iterator form.
- **No function object but the caller's.** None takes a projection. Where the counterpart takes a predicate it is
  `identity()`, so `bit_all_of(r)` is `ranges::all_of(r, identity())`; where it takes a comparison it is
  `ranges::less`, so `bit_sort(r)` is `ranges::sort(r)`; a value searched, counted or filled is a `bool`. Only
  `bit_for_each` and `bit_transform` take a function, and the set operations return a set where
  [[alg.set.operations]](https://eel.is/c++draft/alg.set.operations) writes through an output iterator.
- **Ranges of ours alone.** The constraints admit the library's own owners, views and iterators, whose blocks the
  algorithm reads, and nothing else: `vector<bool>`, `set<size_t>` and their iterators are turned away, as is a
  sequence where a set is asked for and a set where a sequence is. The `std::ranges` algorithms run over those and
  over ours alike.
- **A block at a time.** Complexity is counted in block operations, each a read, write or popcount of one block. `N`
  is the size of the range, `D` the digits of its block, and O(`N`/`D`) means at most a constant times
  ⌈`N`/`D`⌉ + 1.
- **The counterpart's results.** Each returns the type its counterpart returns, so the iterator into an rvalue owner
  is `ranges::dangling`. Every algorithm that calls no function of the caller's is `noexcept`; `bit_for_each` and
  `bit_transform` throw what their function throws, and a set operation is `noexcept` where its operator is.

The constraints are exposition-only concepts in the code, written below as these phrases:

- A *sequence of ours* is an owner or a view of the sequence reading, the valarray reading included:
  `basic_bit_array`, `basic_bit_inplace_vector`, `basic_bit_vector`, `basic_bit_small_vector`, the valarrays,
  `bit_span` and `bit_subspan`, `const` or not. A *whole sequence* is one that is not a window.
- A sequence is *writable* where its storage is reached as writable: an owner that is not `const`, or a view of bits
  that are not `const`, whatever the view's own `const`.
- A *set of ours* is an owner or a view of the set reading: `basic_bit_set`, `basic_bit_fixed_set`,
  `basic_bit_inplace_set`, `basic_bit_small_set`, `bit_set_view` and the aliases over them.
- An *iterator of ours* is `iterator` or `const_iterator` of a sequence of ours, a view's or a window's included,
  and a *sentinel* for it is another such iterator over the same storage. `first` precedes `last`, checked by an
  `assert`. A writing algorithm takes an iterator whose storage is writable, never a `const_iterator`.
- An *output iterator of ours* is an iterator of a sequence of ours that is `indirectly_writable<O, bool>`, a
  view's or a window's included: `iterator`, never `const_iterator`.
