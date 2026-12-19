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

  // [alg.contains], contains
  template<see below R>
    constexpr auto bit_contains(const R& r, bool value) noexcept -> bool;
  template<see below I, see below S>
    constexpr auto bit_contains(I first, S last, bool value) noexcept -> bool;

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
  template<see below I, see below S, class F>
      requires invocable<F&, iter_value_t<I>>
    constexpr auto bit_for_each(I first, S last, F f) -> ranges::for_each_result<I, F>;

  template<see below I, class F>
      requires invocable<F&, bool>
    constexpr auto bit_for_each_n(I first, iter_difference_t<I> n, F f) -> ranges::for_each_n_result<I, F>;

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
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, iter_value_t<I>>
    constexpr auto bit_find_if(I first, S last, Pred pred) -> I;

  template<class R, class Pred>
      requires see below
    constexpr auto bit_find_if_not(R&& r, Pred pred) -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_find_if_not(I first, S last, Pred pred) -> I;

  // [alg.find.last], find last
  template<see below R>
    constexpr auto bit_find_last(R&& r, bool value) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_find_last(I first, S last, bool value) noexcept -> ranges::subrange<I>;

  template<class R, class Pred>
      requires see below
    constexpr auto bit_find_last_if(R&& r, Pred pred) -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_find_last_if(I first, S last, Pred pred) -> ranges::subrange<I>;
  template<class R, class Pred>
      requires see below
    constexpr auto bit_find_last_if_not(R&& r, Pred pred) -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_find_last_if_not(I first, S last, Pred pred) -> ranges::subrange<I>;

  // [alg.find.end], find end
  template<see below R1, see below R2>
    constexpr auto bit_find_end(R1&& r1, const R2& r2) noexcept -> ranges::borrowed_subrange_t<R1>;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_find_end(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> ranges::subrange<I1>;

  // [alg.find.first.of], find first of
  template<see below R1, see below R2>
    constexpr auto bit_find_first_of(R1&& r1, const R2& r2) noexcept -> ranges::borrowed_iterator_t<R1>;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_find_first_of(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> I1;

  // [alg.adjacent.find], adjacent find
  template<see below R>
    constexpr auto bit_adjacent_find(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_adjacent_find(I first, S last) noexcept -> I;

  // [alg.count], count
  template<see below R>
    constexpr auto bit_count(const R& r, bool value) noexcept -> ranges::range_difference_t<const R>;
  template<see below I, see below S>
    constexpr auto bit_count(I first, S last, bool value) noexcept -> iter_difference_t<I>;

  template<class R, class Pred>
      requires see below
    constexpr auto bit_count_if(const R& r, Pred pred) -> ranges::range_difference_t<const R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_count_if(I first, S last, Pred pred) -> iter_difference_t<I>;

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

  // [alg.is.permutation], is permutation
  template<see below R1, see below R2>
    constexpr auto bit_is_permutation(const R1& r1, const R2& r2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_is_permutation(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;

  // [alg.search], search
  template<see below R1, see below R2>
    constexpr auto bit_search(R1&& r1, const R2& r2) noexcept -> ranges::borrowed_subrange_t<R1>;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_search(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> ranges::subrange<I1>;
  template<see below R>
    constexpr auto bit_search_n(R&& r, ranges::range_difference_t<R> count, bool value) noexcept
      -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_search_n(I first, S last, iter_difference_t<I> count, bool value) noexcept -> ranges::subrange<I>;

  // [alg.starts.with], starts with
  template<see below R1, see below R2>
    constexpr auto bit_starts_with(const R1& r1, const R2& r2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_starts_with(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;

  // [alg.ends.with], ends with
  template<see below R1, see below R2>
    constexpr auto bit_ends_with(const R1& r1, const R2& r2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_ends_with(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;

  // [alg.fold], fold, U as the standard's, the element taken as ranges::range_value_t<R>
  template<class R, class T, class F>
      requires see below
    constexpr auto bit_fold_left(R&& r, T init, F f) -> U;
  template<see below I, see below S, class T, class F>
      requires see below
    constexpr auto bit_fold_left(I first, S last, T init, F f) -> U;
  template<class R, class F>
      requires see below
    constexpr auto bit_fold_left_first(R&& r, F f) -> optional<U>;
  template<see below I, see below S, class F>
      requires see below
    constexpr auto bit_fold_left_first(I first, S last, F f) -> optional<U>;
  template<class R, class T, class F>
      requires see below
    constexpr auto bit_fold_right(R&& r, T init, F f) -> U;
  template<see below I, see below S, class T, class F>
      requires see below
    constexpr auto bit_fold_right(I first, S last, T init, F f) -> U;
  template<class R, class F>
      requires see below
    constexpr auto bit_fold_right_last(R&& r, F f) -> optional<U>;
  template<see below I, see below S, class F>
      requires see below
    constexpr auto bit_fold_right_last(I first, S last, F f) -> optional<U>;
  template<class R, class T, class F>
      requires see below
    constexpr auto bit_fold_left_with_iter(R&& r, T init, F f)
      -> ranges::fold_left_with_iter_result<ranges::borrowed_iterator_t<R>, U>;
  template<see below I, see below S, class T, class F>
      requires see below
    constexpr auto bit_fold_left_with_iter(I first, S last, T init, F f) -> ranges::fold_left_with_iter_result<I, U>;
  template<class R, class F>
      requires see below
    constexpr auto bit_fold_left_first_with_iter(R&& r, F f)
      -> ranges::fold_left_first_with_iter_result<ranges::borrowed_iterator_t<R>, optional<U>>;
  template<see below I, see below S, class F>
      requires see below
    constexpr auto bit_fold_left_first_with_iter(I first, S last, F f)
      -> ranges::fold_left_first_with_iter_result<I, optional<U>>;

  // [alg.modifying.operations], mutating sequence operations
  // [alg.copy], copy
  template<see below R, see below O>
    constexpr auto bit_copy(R&& r, O out) noexcept -> ranges::copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_copy(I first, S last, O out) noexcept -> ranges::copy_result<I, O>;
  template<see below I, see below O>
    constexpr auto bit_copy_n(I first, iter_difference_t<I> n, O out) noexcept -> ranges::copy_n_result<I, O>;
  template<see below R, see below O, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_copy_if(R&& r, O out, Pred pred) -> ranges::copy_if_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_copy_if(I first, S last, O out, Pred pred) -> ranges::copy_if_result<I, O>;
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
  template<see below R, see below O>
    constexpr auto bit_move_backward(R&& r, O out_last) noexcept
      -> ranges::move_backward_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I1, see below S1, see below I2>
    constexpr auto bit_move_backward(I1 first, S1 last, I2 out_last) noexcept
      -> ranges::move_backward_result<I1, I2>;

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

  // [alg.replace], replace
  template<see below R>
    constexpr auto bit_replace(R&& r, bool old_value, bool new_value) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_replace(I first, S last, bool old_value, bool new_value) noexcept -> I;
  template<see below R, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_replace_if(R&& r, Pred pred, bool new_value) -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_replace_if(I first, S last, Pred pred, bool new_value) -> I;
  template<see below R, see below O>
    constexpr auto bit_replace_copy(R&& r, O out, bool old_value, bool new_value) noexcept
      -> ranges::replace_copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_replace_copy(I first, S last, O out, bool old_value, bool new_value) noexcept
      -> ranges::replace_copy_result<I, O>;
  template<see below R, see below O, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_replace_copy_if(R&& r, O out, Pred pred, bool new_value)
      -> ranges::replace_copy_if_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_replace_copy_if(I first, S last, O out, Pred pred, bool new_value)
      -> ranges::replace_copy_if_result<I, O>;

  // [alg.fill], fill
  template<see below R>
    constexpr auto bit_fill(R&& r, bool value) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below O, see below S>
    constexpr auto bit_fill(O first, S last, bool value) noexcept -> O;
  template<see below O>
    constexpr auto bit_fill_n(O first, iter_difference_t<O> n, bool value) noexcept -> O;

  // [alg.generate], generate
  template<see below R, see below F>
    constexpr auto bit_generate(R&& r, F gen) -> ranges::borrowed_iterator_t<R>;
  template<see below O, see below S, see below F>
    constexpr auto bit_generate(O first, S last, F gen) -> O;
  template<see below O, see below F>
    constexpr auto bit_generate_n(O first, iter_difference_t<O> n, F gen) -> O;

  // [alg.remove], remove
  template<see below R>
    constexpr auto bit_remove(R&& r, bool value) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_remove(I first, S last, bool value) noexcept -> ranges::subrange<I>;
  template<see below R, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_remove_if(R&& r, Pred pred) -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_remove_if(I first, S last, Pred pred) -> ranges::subrange<I>;
  template<see below R, see below O>
    constexpr auto bit_remove_copy(R&& r, O out, bool value) noexcept
      -> ranges::remove_copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_remove_copy(I first, S last, O out, bool value) noexcept -> ranges::remove_copy_result<I, O>;
  template<see below R, see below O, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_remove_copy_if(R&& r, O out, Pred pred)
      -> ranges::remove_copy_if_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O, class Pred>
      requires predicate<Pred&, bool>
    constexpr auto bit_remove_copy_if(I first, S last, O out, Pred pred) -> ranges::remove_copy_if_result<I, O>;

  // [alg.unique], unique
  template<see below R>
    constexpr auto bit_unique(R&& r) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_unique(I first, S last) noexcept -> ranges::subrange<I>;
  template<see below R, see below O>
    constexpr auto bit_unique_copy(R&& r, O out) noexcept
      -> ranges::unique_copy_result<ranges::borrowed_iterator_t<R>, O>;
  template<see below I, see below S, see below O>
    constexpr auto bit_unique_copy(I first, S last, O out) noexcept -> ranges::unique_copy_result<I, O>;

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

  // [alg.random.sample], sample
  template<see below R, see below O, class Gen>
      requires uniform_random_bit_generator<remove_reference_t<Gen>>
    auto bit_sample(R&& r, O out, ranges::range_difference_t<R> n, Gen&& g) -> O;
  template<see below I, see below S, see below O, class Gen>
      requires uniform_random_bit_generator<remove_reference_t<Gen>>
    auto bit_sample(I first, S last, O out, iter_difference_t<I> n, Gen&& g) -> O;

  // [alg.random.shuffle], shuffle
  template<see below R, class Gen>
      requires uniform_random_bit_generator<remove_reference_t<Gen>>
    auto bit_shuffle(R&& r, Gen&& g) -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S, class Gen>
      requires uniform_random_bit_generator<remove_reference_t<Gen>>
    auto bit_shuffle(I first, S last, Gen&& g) -> I;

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
  template<see below R>
    constexpr auto bit_stable_sort(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_stable_sort(I first, S last) noexcept -> I;
  template<see below R>
    constexpr auto bit_partial_sort(R&& r, ranges::iterator_t<R> middle) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_partial_sort(I first, I middle, S last) noexcept -> I;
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
  template<see below R>
    constexpr auto bit_nth_element(R&& r, ranges::iterator_t<R> middle) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_nth_element(I first, I middle, S last) noexcept -> I;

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
  template<see below R>
    constexpr auto bit_stable_partition(R&& r) noexcept -> ranges::borrowed_subrange_t<R>;
  template<see below I, see below S>
    constexpr auto bit_stable_partition(I first, S last) noexcept -> ranges::subrange<I>;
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
  template<see below R>
    constexpr auto bit_inplace_merge(R&& r, ranges::iterator_t<R> middle) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_inplace_merge(I first, I middle, S last) noexcept -> I;

  // [includes], includes, with intersects and disjoint beside it
  template<see below S>
    constexpr auto bit_includes(const S& s1, const type_identity_t<S>& s2) noexcept -> bool;
  template<see below S>
    constexpr auto bit_intersects(const S& s1, const type_identity_t<S>& s2) noexcept -> bool;
  template<see below S>
    constexpr auto bit_disjoint(const S& s1, const type_identity_t<S>& s2) noexcept -> bool;
  template<class S1, class S2>
      requires see below
    constexpr auto bit_includes(const S1& s1, const S2& s2) noexcept -> bool;
  template<class S1, class S2>
      requires see below
    constexpr auto bit_intersects(const S1& s1, const S2& s2) noexcept -> bool;
  template<class S1, class S2>
      requires see below
    constexpr auto bit_disjoint(const S1& s1, const S2& s2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_includes(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_intersects(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_disjoint(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;

  // [alg.set.operations], set operations, each returning the set or writing its keys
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
  template<see below I1, see below S1, see below I2, see below S2, output_iterator<iter_value_t<I1>> O>
    constexpr auto bit_set_union(I1 first1, S1 last1, I2 first2, S2 last2, O out) -> ranges::set_union_result<I1, I2, O>;
  template<see below R1, see below R2, see below O>
    constexpr auto bit_set_union(R1&& r1, R2&& r2, O out)
      -> ranges::set_union_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>, O>;
  template<see below I1, see below S1, see below I2, see below S2, output_iterator<iter_value_t<I1>> O>
    constexpr auto bit_set_intersection(I1 first1, S1 last1, I2 first2, S2 last2, O out)
      -> ranges::set_intersection_result<I1, I2, O>;
  template<see below R1, see below R2, see below O>
    constexpr auto bit_set_intersection(R1&& r1, R2&& r2, O out)
      -> ranges::set_intersection_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>, O>;
  template<see below I1, see below S1, see below I2, see below S2, output_iterator<iter_value_t<I1>> O>
    constexpr auto bit_set_difference(I1 first1, S1 last1, I2 first2, S2 last2, O out) -> ranges::set_difference_result<I1, O>;
  template<see below R1, see below R2, see below O>
    constexpr auto bit_set_difference(R1&& r1, R2&& r2, O out)
      -> ranges::set_difference_result<ranges::borrowed_iterator_t<R1>, O>;
  template<see below I1, see below S1, see below I2, see below S2, output_iterator<iter_value_t<I1>> O>
    constexpr auto bit_set_symmetric_difference(I1 first1, S1 last1, I2 first2, S2 last2, O out)
      -> ranges::set_symmetric_difference_result<I1, I2, O>;
  template<see below R1, see below R2, see below O>
    constexpr auto bit_set_symmetric_difference(R1&& r1, R2&& r2, O out)
      -> ranges::set_symmetric_difference_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>, O>;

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
    constexpr auto bit_make_heap(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_make_heap(I first, S last) noexcept -> I;
  template<see below R>
    constexpr auto bit_sort_heap(R&& r) noexcept -> ranges::borrowed_iterator_t<R>;
  template<see below I, see below S>
    constexpr auto bit_sort_heap(I first, S last) noexcept -> I;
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

  // [alg.lex.comparison], lexicographical comparison
  template<class R1, class R2>
      requires see below
    constexpr auto bit_lexicographical_compare(const R1& r1, const R2& r2) noexcept -> bool;
  template<see below I1, see below S1, see below I2, see below S2>
    constexpr auto bit_lexicographical_compare(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;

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
  // the classic forms, of the sequence reading's iterators and, where noted, the set reading's
  template<see below I> constexpr auto bit_all_of(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_any_of(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_none_of(I first, I last) noexcept -> bool;
  template<see below I, class F> constexpr auto bit_for_each(I first, I last, F f) -> F; // also keys
  template<see below I, class Size, class F> constexpr auto bit_for_each_n(I first, Size n, F f) -> I;
  template<see below I> constexpr auto bit_find(I first, I last, bool value) noexcept -> I;
  template<see below I, class Pred> constexpr auto bit_find_if(I first, I last, Pred pred) -> I; // also keys
  template<see below I, class Pred> constexpr auto bit_find_if_not(I first, I last, Pred pred) -> I;
  template<see below I1, see below I2>
    constexpr auto bit_find_end(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> I1;
  template<see below I1, see below I2>
    constexpr auto bit_find_first_of(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> I1;
  template<see below I> constexpr auto bit_adjacent_find(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_count(I first, I last, bool value) noexcept -> iter_difference_t<I>;
  template<see below I, class Pred> constexpr auto bit_count_if(I first, I last, Pred pred) -> iter_difference_t<I>;
  template<see below I1, see below I2>
    constexpr auto bit_mismatch(I1 first1, I1 last1, I2 first2) noexcept -> pair<I1, I2>;
  template<see below I1, see below I2>
    constexpr auto bit_mismatch(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> pair<I1, I2>;
  template<see below I1, see below I2>
    constexpr auto bit_equal(I1 first1, I1 last1, I2 first2) noexcept -> bool;
  template<see below I1, see below I2>
    constexpr auto bit_equal(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> bool; // also keys
  template<see below I1, see below I2>
    constexpr auto bit_is_permutation(I1 first1, I1 last1, I2 first2) noexcept -> bool;
  template<see below I1, see below I2>
    constexpr auto bit_is_permutation(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> bool;
  template<see below I1, see below I2>
    constexpr auto bit_search(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> I1;
  template<see below I>
    constexpr auto bit_search_n(I first, I last, iter_difference_t<I> count, bool value) noexcept -> I;
  template<see below I, see below O> constexpr auto bit_copy(I first, I last, O out) noexcept -> O;
  template<see below I, see below O> constexpr auto bit_copy_n(I first, iter_difference_t<I> n, O out) noexcept -> O;
  template<see below I, see below O, class Pred> constexpr auto bit_copy_if(I first, I last, O out, Pred pred) -> O;
  template<see below I1, see below I2> constexpr auto bit_copy_backward(I1 first, I1 last, I2 out_last) noexcept -> I2;
  template<see below I, see below O> constexpr auto bit_move(I first, I last, O out) noexcept -> O;
  template<see below I1, see below I2> constexpr auto bit_move_backward(I1 first, I1 last, I2 out_last) noexcept -> I2;
  template<see below I1, see below I2> constexpr auto bit_swap_ranges(I1 first1, I1 last1, I2 first2) noexcept -> I2;
  template<see below I, see below O, see below F> constexpr auto bit_transform(I first, I last, O out, F f) -> O;
  template<see below I1, see below I2, see below O, see below F>
    constexpr auto bit_transform(I1 first1, I1 last1, I2 first2, O out, F f) -> O;
  template<see below I> constexpr auto bit_replace(I first, I last, bool old_value, bool new_value) noexcept -> void;
  template<see below I, class Pred> constexpr auto bit_replace_if(I first, I last, Pred pred, bool new_value) -> void;
  template<see below I, see below O>
    constexpr auto bit_replace_copy(I first, I last, O out, bool old_value, bool new_value) noexcept -> O;
  template<see below I, see below O, class Pred>
    constexpr auto bit_replace_copy_if(I first, I last, O out, Pred pred, bool new_value) -> O;
  template<see below O> constexpr auto bit_fill(O first, O last, bool value) noexcept -> void;
  template<see below O> constexpr auto bit_fill_n(O first, iter_difference_t<O> n, bool value) noexcept -> O;
  template<see below O, see below F> constexpr auto bit_generate(O first, O last, F gen) -> void;
  template<see below O, see below F> constexpr auto bit_generate_n(O first, iter_difference_t<O> n, F gen) -> O;
  template<see below I> constexpr auto bit_remove(I first, I last, bool value) noexcept -> I;
  template<see below I, class Pred> constexpr auto bit_remove_if(I first, I last, Pred pred) -> I;
  template<see below I, see below O> constexpr auto bit_remove_copy(I first, I last, O out, bool value) noexcept -> O;
  template<see below I, see below O, class Pred> constexpr auto bit_remove_copy_if(I first, I last, O out, Pred pred) -> O;
  template<see below I> constexpr auto bit_unique(I first, I last) noexcept -> I;
  template<see below I, see below O> constexpr auto bit_unique_copy(I first, I last, O out) noexcept -> O;
  template<see below I> constexpr auto bit_reverse(I first, I last) noexcept -> void;
  template<see below I, see below O> constexpr auto bit_reverse_copy(I first, I last, O out) noexcept -> O;
  template<see below I> constexpr auto bit_rotate(I first, I middle, I last) noexcept -> I;
  template<see below I, see below O> constexpr auto bit_rotate_copy(I first, I middle, I last, O out) noexcept -> O;
  template<see below I, see below O, class Gen> auto bit_sample(I first, I last, O out, iter_difference_t<I> n, Gen&& g) -> O;
  template<see below I, class Gen> auto bit_shuffle(I first, I last, Gen&& g) -> void;
  template<see below I> constexpr auto bit_shift_left(I first, I last, iter_difference_t<I> n) noexcept -> I;
  template<see below I> constexpr auto bit_shift_right(I first, I last, iter_difference_t<I> n) noexcept -> I;
  template<see below I> constexpr auto bit_sort(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_stable_sort(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_partial_sort(I first, I middle, I last) noexcept -> void;
  template<see below I1, see below I2>
    constexpr auto bit_partial_sort_copy(I1 first, I1 last, I2 result_first, I2 result_last) noexcept -> I2;
  template<see below I> constexpr auto bit_is_sorted(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_is_sorted_until(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_nth_element(I first, I middle, I last) noexcept -> void;
  template<see below I> constexpr auto bit_lower_bound(I first, I last, bool value) noexcept -> I;
  template<see below I> constexpr auto bit_upper_bound(I first, I last, bool value) noexcept -> I;
  template<see below I> constexpr auto bit_equal_range(I first, I last, bool value) noexcept -> pair<I, I>;
  template<see below I> constexpr auto bit_binary_search(I first, I last, bool value) noexcept -> bool;
  template<see below I> constexpr auto bit_is_partitioned(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_partition(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_stable_partition(I first, I last) noexcept -> I;
  template<see below I, see below O1, see below O2>
    constexpr auto bit_partition_copy(I first, I last, O1 out_true, O2 out_false) noexcept -> pair<O1, O2>;
  template<see below I> constexpr auto bit_partition_point(I first, I last) noexcept -> I;
  template<see below I1, see below I2, see below O>
    constexpr auto bit_merge(I1 first1, I1 last1, I2 first2, I2 last2, O out) noexcept -> O;
  template<see below I> constexpr auto bit_inplace_merge(I first, I middle, I last) noexcept -> void;
  template<see below I> constexpr auto bit_push_heap(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_pop_heap(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_make_heap(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_sort_heap(I first, I last) noexcept -> void;
  template<see below I> constexpr auto bit_is_heap(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_is_heap_until(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_min_element(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_max_element(I first, I last) noexcept -> I;
  template<see below I> constexpr auto bit_minmax_element(I first, I last) noexcept -> pair<I, I>;
  template<see below I1, see below I2>
    constexpr auto bit_lexicographical_compare(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> bool; // also keys
  template<see below I1, see below I2>
    constexpr auto bit_lexicographical_compare_three_way(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
      -> strong_ordering; // also keys
  template<see below I> constexpr auto bit_next_permutation(I first, I last) noexcept -> bool;
  template<see below I> constexpr auto bit_prev_permutation(I first, I last) noexcept -> bool;
  // the set reading's iterators alone
  template<see below I1, see below I2>
    constexpr auto bit_includes(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> bool;
  template<see below I1, see below I2, see below O>
    constexpr auto bit_set_union(I1 first1, I1 last1, I2 first2, I2 last2, O out) -> O;
  template<see below I1, see below I2, see below O>
    constexpr auto bit_set_intersection(I1 first1, I1 last1, I2 first2, I2 last2, O out) -> O;
  template<see below I1, see below I2, see below O>
    constexpr auto bit_set_difference(I1 first1, I1 last1, I2 first2, I2 last2, O out) -> O;
  template<see below I1, see below I2, see below O>
    constexpr auto bit_set_symmetric_difference(I1 first1, I1 last1, I2 first2, I2 last2, O out) -> O;
}
```

| Header | Declares |
| :----- | :------- |
| [`<xstd/bits/bit_algorithm/bit_all_of.hpp>`](bit_all_of.md) | `bit_all_of` |
| [`<xstd/bits/bit_algorithm/bit_any_of.hpp>`](bit_all_of.md) | `bit_any_of` |
| [`<xstd/bits/bit_algorithm/bit_none_of.hpp>`](bit_all_of.md) | `bit_none_of` |
| [`<xstd/bits/bit_algorithm/bit_contains.hpp>`](bit_contains.md) | `bit_contains` |
| [`<xstd/bits/bit_algorithm/bit_for_each.hpp>`](bit_for_each.md) | `bit_for_each` |
| [`<xstd/bits/bit_algorithm/bit_for_each_n.hpp>`](bit_for_each.md) | `bit_for_each_n` |
| [`<xstd/bits/bit_algorithm/bit_find.hpp>`](bit_find.md) | `bit_find` |
| [`<xstd/bits/bit_algorithm/bit_find_if.hpp>`](bit_find.md) | `bit_find_if` |
| [`<xstd/bits/bit_algorithm/bit_find_if_not.hpp>`](bit_find.md) | `bit_find_if_not` |
| [`<xstd/bits/bit_algorithm/bit_find_last.hpp>`](bit_find.md) | `bit_find_last` |
| [`<xstd/bits/bit_algorithm/bit_find_last_if.hpp>`](bit_find.md) | `bit_find_last_if` |
| [`<xstd/bits/bit_algorithm/bit_find_last_if_not.hpp>`](bit_find.md) | `bit_find_last_if_not` |
| [`<xstd/bits/bit_algorithm/bit_find_end.hpp>`](bit_search.md) | `bit_find_end` |
| [`<xstd/bits/bit_algorithm/bit_find_first_of.hpp>`](bit_find_first_of.md) | `bit_find_first_of` |
| [`<xstd/bits/bit_algorithm/bit_adjacent_find.hpp>`](bit_adjacent_find.md) | `bit_adjacent_find` |
| [`<xstd/bits/bit_algorithm/bit_count.hpp>`](bit_count.md) | `bit_count` |
| [`<xstd/bits/bit_algorithm/bit_count_if.hpp>`](bit_count.md) | `bit_count_if` |
| [`<xstd/bits/bit_algorithm/bit_mismatch.hpp>`](bit_mismatch.md) | `bit_mismatch` |
| [`<xstd/bits/bit_algorithm/bit_equal.hpp>`](bit_equal.md) | `bit_equal` |
| [`<xstd/bits/bit_algorithm/bit_is_permutation.hpp>`](bit_is_permutation.md) | `bit_is_permutation` |
| [`<xstd/bits/bit_algorithm/bit_search.hpp>`](bit_search.md) | `bit_search` |
| [`<xstd/bits/bit_algorithm/bit_search_n.hpp>`](bit_search.md) | `bit_search_n` |
| [`<xstd/bits/bit_algorithm/bit_starts_with.hpp>`](bit_starts_with.md) | `bit_starts_with` |
| [`<xstd/bits/bit_algorithm/bit_ends_with.hpp>`](bit_starts_with.md) | `bit_ends_with` |
| [`<xstd/bits/bit_algorithm/bit_fold_left.hpp>`](bit_fold_left.md) | `bit_fold_left` |
| [`<xstd/bits/bit_algorithm/bit_fold_left_first.hpp>`](bit_fold_left.md) | `bit_fold_left_first` |
| [`<xstd/bits/bit_algorithm/bit_fold_right.hpp>`](bit_fold_left.md) | `bit_fold_right` |
| [`<xstd/bits/bit_algorithm/bit_fold_right_last.hpp>`](bit_fold_left.md) | `bit_fold_right_last` |
| [`<xstd/bits/bit_algorithm/bit_fold_left_with_iter.hpp>`](bit_fold_left.md) | `bit_fold_left_with_iter` |
| [`<xstd/bits/bit_algorithm/bit_fold_left_first_with_iter.hpp>`](bit_fold_left.md) | `bit_fold_left_first_with_iter` |
| [`<xstd/bits/bit_algorithm/bit_copy.hpp>`](bit_copy.md) | `bit_copy` |
| [`<xstd/bits/bit_algorithm/bit_copy_n.hpp>`](bit_copy.md) | `bit_copy_n` |
| [`<xstd/bits/bit_algorithm/bit_copy_if.hpp>`](bit_copy.md) | `bit_copy_if` |
| [`<xstd/bits/bit_algorithm/bit_copy_backward.hpp>`](bit_copy.md) | `bit_copy_backward` |
| [`<xstd/bits/bit_algorithm/bit_move.hpp>`](bit_copy.md) | `bit_move` |
| [`<xstd/bits/bit_algorithm/bit_move_backward.hpp>`](bit_copy.md) | `bit_move_backward` |
| [`<xstd/bits/bit_algorithm/bit_swap_ranges.hpp>`](bit_swap_ranges.md) | `bit_swap_ranges` |
| [`<xstd/bits/bit_algorithm/bit_transform.hpp>`](bit_transform.md) | `bit_transform` |
| [`<xstd/bits/bit_algorithm/bit_replace.hpp>`](bit_replace.md) | `bit_replace` |
| [`<xstd/bits/bit_algorithm/bit_replace_if.hpp>`](bit_replace.md) | `bit_replace_if` |
| [`<xstd/bits/bit_algorithm/bit_replace_copy.hpp>`](bit_replace.md) | `bit_replace_copy` |
| [`<xstd/bits/bit_algorithm/bit_replace_copy_if.hpp>`](bit_replace.md) | `bit_replace_copy_if` |
| [`<xstd/bits/bit_algorithm/bit_fill.hpp>`](bit_fill.md) | `bit_fill` |
| [`<xstd/bits/bit_algorithm/bit_fill_n.hpp>`](bit_fill.md) | `bit_fill_n` |
| [`<xstd/bits/bit_algorithm/bit_generate.hpp>`](bit_generate.md) | `bit_generate` |
| [`<xstd/bits/bit_algorithm/bit_generate_n.hpp>`](bit_generate.md) | `bit_generate_n` |
| [`<xstd/bits/bit_algorithm/bit_remove.hpp>`](bit_remove.md) | `bit_remove` |
| [`<xstd/bits/bit_algorithm/bit_remove_if.hpp>`](bit_remove.md) | `bit_remove_if` |
| [`<xstd/bits/bit_algorithm/bit_remove_copy.hpp>`](bit_remove.md) | `bit_remove_copy` |
| [`<xstd/bits/bit_algorithm/bit_remove_copy_if.hpp>`](bit_remove.md) | `bit_remove_copy_if` |
| [`<xstd/bits/bit_algorithm/bit_unique.hpp>`](bit_unique.md) | `bit_unique` |
| [`<xstd/bits/bit_algorithm/bit_unique_copy.hpp>`](bit_unique.md) | `bit_unique_copy` |
| [`<xstd/bits/bit_algorithm/bit_reverse.hpp>`](bit_reverse.md) | `bit_reverse` |
| [`<xstd/bits/bit_algorithm/bit_reverse_copy.hpp>`](bit_reverse_copy.md) | `bit_reverse_copy` |
| [`<xstd/bits/bit_algorithm/bit_rotate.hpp>`](bit_rotate.md) | `bit_rotate` |
| [`<xstd/bits/bit_algorithm/bit_rotate_copy.hpp>`](bit_rotate_copy.md) | `bit_rotate_copy` |
| [`<xstd/bits/bit_algorithm/bit_sample.hpp>`](bit_sample.md) | `bit_sample` |
| [`<xstd/bits/bit_algorithm/bit_shuffle.hpp>`](bit_sample.md) | `bit_shuffle` |
| [`<xstd/bits/bit_algorithm/bit_shift_left.hpp>`](bit_shift_left.md) | `bit_shift_left` |
| [`<xstd/bits/bit_algorithm/bit_shift_right.hpp>`](bit_shift_left.md) | `bit_shift_right` |
| [`<xstd/bits/bit_algorithm/bit_sort.hpp>`](bit_sort.md) | `bit_sort` |
| [`<xstd/bits/bit_algorithm/bit_stable_sort.hpp>`](bit_sort.md) | `bit_stable_sort` |
| [`<xstd/bits/bit_algorithm/bit_partial_sort.hpp>`](bit_sort.md) | `bit_partial_sort` |
| [`<xstd/bits/bit_algorithm/bit_partial_sort_copy.hpp>`](bit_sort.md) | `bit_partial_sort_copy` |
| [`<xstd/bits/bit_algorithm/bit_is_sorted.hpp>`](bit_is_sorted.md) | `bit_is_sorted` |
| [`<xstd/bits/bit_algorithm/bit_is_sorted_until.hpp>`](bit_is_sorted.md) | `bit_is_sorted_until` |
| [`<xstd/bits/bit_algorithm/bit_nth_element.hpp>`](bit_sort.md) | `bit_nth_element` |
| [`<xstd/bits/bit_algorithm/bit_lower_bound.hpp>`](bit_lower_bound.md) | `bit_lower_bound` |
| [`<xstd/bits/bit_algorithm/bit_upper_bound.hpp>`](bit_lower_bound.md) | `bit_upper_bound` |
| [`<xstd/bits/bit_algorithm/bit_equal_range.hpp>`](bit_lower_bound.md) | `bit_equal_range` |
| [`<xstd/bits/bit_algorithm/bit_binary_search.hpp>`](bit_lower_bound.md) | `bit_binary_search` |
| [`<xstd/bits/bit_algorithm/bit_is_partitioned.hpp>`](bit_is_sorted.md) | `bit_is_partitioned` |
| [`<xstd/bits/bit_algorithm/bit_partition.hpp>`](bit_partition.md) | `bit_partition` |
| [`<xstd/bits/bit_algorithm/bit_stable_partition.hpp>`](bit_partition.md) | `bit_stable_partition` |
| [`<xstd/bits/bit_algorithm/bit_partition_copy.hpp>`](bit_partition.md) | `bit_partition_copy` |
| [`<xstd/bits/bit_algorithm/bit_partition_point.hpp>`](bit_partition_point.md) | `bit_partition_point` |
| [`<xstd/bits/bit_algorithm/bit_merge.hpp>`](bit_merge.md) | `bit_merge` |
| [`<xstd/bits/bit_algorithm/bit_inplace_merge.hpp>`](bit_sort.md) | `bit_inplace_merge` |
| [`<xstd/bits/bit_algorithm/bit_includes.hpp>`](bit_includes.md) | `bit_includes` |
| [`<xstd/bits/bit_algorithm/bit_intersects.hpp>`](bit_includes.md) | `bit_intersects` |
| [`<xstd/bits/bit_algorithm/bit_disjoint.hpp>`](bit_includes.md) | `bit_disjoint` |
| [`<xstd/bits/bit_algorithm/bit_set_union.hpp>`](bit_set_union.md) | `bit_set_union` |
| [`<xstd/bits/bit_algorithm/bit_set_intersection.hpp>`](bit_set_union.md) | `bit_set_intersection` |
| [`<xstd/bits/bit_algorithm/bit_set_difference.hpp>`](bit_set_union.md) | `bit_set_difference` |
| [`<xstd/bits/bit_algorithm/bit_set_symmetric_difference.hpp>`](bit_set_union.md) | `bit_set_symmetric_difference` |
| [`<xstd/bits/bit_algorithm/bit_push_heap.hpp>`](bit_push_heap.md) | `bit_push_heap` |
| [`<xstd/bits/bit_algorithm/bit_pop_heap.hpp>`](bit_push_heap.md) | `bit_pop_heap` |
| [`<xstd/bits/bit_algorithm/bit_make_heap.hpp>`](bit_push_heap.md) | `bit_make_heap` |
| [`<xstd/bits/bit_algorithm/bit_sort_heap.hpp>`](bit_push_heap.md) | `bit_sort_heap` |
| [`<xstd/bits/bit_algorithm/bit_is_heap.hpp>`](bit_push_heap.md) | `bit_is_heap` |
| [`<xstd/bits/bit_algorithm/bit_is_heap_until.hpp>`](bit_push_heap.md) | `bit_is_heap_until` |
| [`<xstd/bits/bit_algorithm/bit_min.hpp>`](bit_min.md) | `bit_min` |
| [`<xstd/bits/bit_algorithm/bit_max.hpp>`](bit_min.md) | `bit_max` |
| [`<xstd/bits/bit_algorithm/bit_minmax.hpp>`](bit_min.md) | `bit_minmax` |
| [`<xstd/bits/bit_algorithm/bit_min_element.hpp>`](bit_min.md) | `bit_min_element` |
| [`<xstd/bits/bit_algorithm/bit_max_element.hpp>`](bit_min.md) | `bit_max_element` |
| [`<xstd/bits/bit_algorithm/bit_minmax_element.hpp>`](bit_min.md) | `bit_minmax_element` |
| [`<xstd/bits/bit_algorithm/bit_lexicographical_compare.hpp>`](bit_lexicographical_compare_three_way.md) | `bit_lexicographical_compare` |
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
  iterator, `bit_fill`, `bit_replace`, `bit_generate`, `bit_reverse`, `bit_shuffle` and `bit_sort` return nothing,
  and `bit_mismatch` returns a `pair`. A classic form given a second range's start alone takes as many positions from
  it as the first range has. `bit_min`, `bit_max` and `bit_minmax` have the range overload alone, as `<algorithm>`
  gives their counterparts no iterator form.
- **Ranges of keys.** `bit_for_each`, `bit_find_if`, `bit_equal`, `bit_lexicographical_compare_three_way`,
  `bit_includes`, `bit_intersects`, `bit_disjoint` and the set operations also take ranges of keys, and read them
  64 positions at a time from the storage the iterators step over. Two ranges, or two sets written out, need keys
  that mean the same positions in the same order, whatever their blocks, storages and widths.
- **No function object but the caller's.** None takes a projection. Where the counterpart takes a predicate it is
  `identity()`, so `bit_all_of(r)` is `ranges::all_of(r, identity())`; where it takes a comparison it is
  `ranges::less`, so `bit_sort(r)` is `ranges::sort(r)`; a value searched, counted, filled or replaced is a `bool`.
  Only the forms whose names say so take a predicate, as `bit_find_if` and `bit_copy_if` do, and only
  `bit_for_each`, `bit_transform` and `bit_generate` a function. The set operations write through an output iterator
  as [[alg.set.operations]](https://eel.is/c++draft/alg.set.operations) does, and also return a set.
- **Ranges of ours alone.** The constraints admit the library's own owners, views and iterators, whose blocks the
  algorithm reads, and nothing else: `vector<bool>`, `set<size_t>` and their iterators are turned away, as is a
  sequence where a set is asked for and a set where a sequence is. The `std::ranges` algorithms run over those and
  over ours alike.
- **A block at a time.** Complexity is counted in block operations, each a read, write or popcount of one block. `N`
  is the size of the range, `D` the digits of its block, and O(`N`/`D`) means at most a constant times
  ⌈`N`/`D`⌉ + 1.
- **The counterpart's results.** Each returns the type its counterpart returns, so the iterator into an rvalue owner
  is `ranges::dangling`. Every algorithm that calls no function of the caller's is `noexcept`; one that does throws
  what that function throws, and a set operation is `noexcept` where its operator is. `bit_sample` and `bit_shuffle`
  are not `constexpr`, as their counterparts are not.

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
- A *range of keys* is `[first, last)` where both are the `const_iterator` of one set of ours, a view's included.
  Two ranges of keys, or two sets, *share their keys* where their sets have one key type, one key mapping and one
  comparator: a set under `less` and one under `greater` do not.
- An *output iterator of ours* is an iterator of a sequence of ours that is `indirectly_writable<O, bool>`, a
  view's or a window's included: `iterator`, never `const_iterator`.
