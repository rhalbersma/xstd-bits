# `<xstd/bits/bit_algorithm/bit_fold_left.hpp>`, `<xstd/bits/bit_algorithm/bit_fold_left_first.hpp>`, `<xstd/bits/bit_algorithm/bit_fold_right.hpp>`, `<xstd/bits/bit_algorithm/bit_fold_right_last.hpp>`, `<xstd/bits/bit_algorithm/bit_fold_left_with_iter.hpp>`, `<xstd/bits/bit_algorithm/bit_fold_left_first_with_iter.hpp>`

## `bit_fold_left`, `bit_fold_left_first`, `bit_fold_right`, `bit_fold_right_last`, `bit_fold_left_with_iter`, `bit_fold_left_first_with_iter`

As `ranges::fold_left`, `ranges::fold_left_first`, `ranges::fold_right`, `ranges::fold_right_last`,
`ranges::fold_left_with_iter` and `ranges::fold_left_first_with_iter` in
[[alg.fold]](https://eel.is/c++draft/alg.fold), with:

- *Constraints:* `R` is a sequence or a set of ours, a window included. `F` folds as the standard's
  *`indirectly-binary-left-foldable`* or *`indirectly-binary-right-foldable`* requires, with the element taken as
  `ranges::range_value_t<R>`, a `bool` or a key, by value rather than through `ranges::range_reference_t<R>`.
- *Returns:* What the standard's fold returns, `U` being `decay_t<invoke_result_t<F&, T, ranges::range_value_t<R>>>`,
  or the same with the arguments swapped for a right fold. The `_with_iter` forms pair the fold with
  `ranges::end(r)`, and the `_first` and `_last` forms answer `optional<U>`, empty over an empty range.
- *Complexity:* Exactly `ranges::distance(r)` applications of `f`, less one for the `_first` and `_last` forms,
  and one load per block. A left fold walks the elements in the order `r` iterates and a right fold against it.
- A fold takes an accumulator of any type, so `f` cannot be decided by a table of its answers: it is called once per
  element, which still avoids a proxy dereference per step.
