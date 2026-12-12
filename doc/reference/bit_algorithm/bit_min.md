# `<xstd/bits/bit_algorithm/bit_min.hpp>`, `<xstd/bits/bit_algorithm/bit_max.hpp>`, `<xstd/bits/bit_algorithm/bit_minmax.hpp>`, `<xstd/bits/bit_algorithm/bit_min_element.hpp>`, `<xstd/bits/bit_algorithm/bit_max_element.hpp>`, `<xstd/bits/bit_algorithm/bit_minmax_element.hpp>`

## `bit_min`, `bit_max`, `bit_minmax`, `bit_min_element`, `bit_max_element`, `bit_minmax_element`

As `ranges::min`, `ranges::max`, `ranges::minmax`, `ranges::min_element`, `ranges::max_element` and
`ranges::minmax_element` in [[alg.min.max]](https://eel.is/c++draft/alg.min.max), `false` ordered before `true`,
with:

- *Constraints:* `R` is a sequence of ours, a window included.
- *Preconditions:* For `bit_min`, `bit_max` and `bit_minmax`, `r` is not empty, as
  [[alg.min.max]](https://eel.is/c++draft/alg.min.max) requires.
- *Returns:*
    - For `bit_min`, whether every position of `r` is `true`; for `bit_max`, whether any is; for `bit_minmax`, both,
      as `{bit_min(r), bit_max(r)}`.
    - For `bit_min_element`, `ranges::begin(r) + i`, where `i` is the first position that is `false`, or
      `ranges::begin(r)` where none is.
    - For `bit_max_element`, `ranges::begin(r) + i`, where `i` is the first position that is `true`, or
      `ranges::begin(r)` where none is.
    - For `bit_minmax_element`, `{ranges::begin(r) + i, ranges::begin(r) + j}`, where `i` is the first position that
      is `false`, or 0 where none is, and `j` the last that is `true`, or `N - 1` where none is; on an empty `r`,
      `{ranges::end(r), ranges::end(r)}`.
- *Complexity:* O(`N`/`D`). `bit_min_element` and `bit_max_element` search up from the first block and stop at the
  one holding the answer; `bit_minmax_element` searches up for the first `false` and down for the last `true`.
- *Remarks:* `bit_min`, `bit_max` and `bit_minmax` have the range overload alone: their counterparts' overloads of
  two values or an `initializer_list` take no range of ours, and `<algorithm>` gives them no iterator form.
