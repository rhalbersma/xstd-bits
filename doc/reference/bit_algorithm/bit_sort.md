# `<xstd/bits/bit_algorithm/bit_sort.hpp>`, `<xstd/bits/bit_algorithm/bit_partial_sort_copy.hpp>`, `<xstd/bits/bit_algorithm/bit_stable_sort.hpp>`, `<xstd/bits/bit_algorithm/bit_partial_sort.hpp>`, `<xstd/bits/bit_algorithm/bit_nth_element.hpp>`, `<xstd/bits/bit_algorithm/bit_inplace_merge.hpp>`

## `bit_sort`, `bit_partial_sort_copy`

As `ranges::sort` and `ranges::partial_sort_copy` in [[alg.sorting]](https://eel.is/c++draft/alg.sorting), `false`
ordered before `true`, with:

- *Constraints:* For `bit_sort`, `R` is a writable sequence of ours, a window included. For `bit_partial_sort_copy`,
  `R1` is a sequence of ours and `R2` a writable one, windows included.
- *Effects:*
    - For `bit_sort`, counts the `k` positions that are `true`, then sets the first `N - k` positions `false` and the
      last `k` `true`. Every `false` is like every other, so the result is `ranges::stable_sort`'s too.
    - For `bit_partial_sort_copy`, counts the `k` positions of `r` that are `true`, then sets the first
      `min(m, N - k)` positions of `result` `false` and the rest of its first `m = min(N, ranges::size(result))`
      `true`: the least `m` of `r`, sorted. The positions of `result` past `m` are left as they were.
- *Returns:* For `bit_partial_sort_copy`, `{ranges::end(r), ranges::begin(result) + m}`.
- *Complexity:* O(`N`/`D`) for `bit_sort`; O(`N`/`D` + `m`/`D`) for `bit_partial_sort_copy`, a count of `r` and two
  fills of `result`.

## `bit_stable_sort`, `bit_partial_sort`, `bit_nth_element`, `bit_inplace_merge`

As `ranges::stable_sort`, `ranges::partial_sort` and `ranges::nth_element` in
[[alg.sorting]](https://eel.is/c++draft/alg.sorting), and `ranges::inplace_merge` in
[[alg.merge]](https://eel.is/c++draft/alg.merge), `false` ordered before `true`, with:

- *Constraints:* `R` is a writable sequence of ours, a window included.
- *Preconditions:* For the three taking `middle`, `[first, middle)` and `[middle, last)` are ranges; for
  `bit_inplace_merge`, each is sorted.
- *Effects:* As `bit_sort`. A sort of the whole meets each one's postcondition: it is stable, as every `false` is like
  every other, it puts the least `middle - first` positions first, sorted, it puts each position where a sort would,
  and it is the merge of two sorted runs.
- *Returns:* `ranges::end(r)`, or `last`, from the `ranges::` forms; nothing from the classic ones.
- *Complexity:* O(`N`/`D`), as `bit_sort`, whatever `middle` is.
