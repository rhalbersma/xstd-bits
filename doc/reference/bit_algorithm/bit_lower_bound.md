# `<xstd/bits/bit_algorithm/bit_lower_bound.hpp>`, `<xstd/bits/bit_algorithm/bit_upper_bound.hpp>`, `<xstd/bits/bit_algorithm/bit_equal_range.hpp>`, `<xstd/bits/bit_algorithm/bit_binary_search.hpp>`

## `bit_lower_bound`, `bit_upper_bound`, `bit_equal_range`, `bit_binary_search`

As `ranges::lower_bound`, `ranges::upper_bound`, `ranges::equal_range` and `ranges::binary_search` in
[[alg.binary.search]](https://eel.is/c++draft/alg.binary.search), with:

- *Constraints:* `R` is a sequence of ours, a window included.
- *Preconditions:* `r` is sorted, `false` before `true`, which is how
  [[alg.binary.search]](https://eel.is/c++draft/alg.binary.search) asks a range of `bool`s to be partitioned with
  respect to either `value`.
- *Returns:* With `i` the first position that is `true`, or `ranges::size(r)` where none is:
    - For `bit_lower_bound`, `ranges::begin(r) + i` for `true`, and `ranges::begin(r)` for `false`.
    - For `bit_upper_bound`, `ranges::end(r)` for `true`, and `ranges::begin(r) + i` for `false`.
    - For `bit_equal_range`, `{ranges::begin(r) + i, ranges::end(r)}` for `true`, and
      `{ranges::begin(r), ranges::begin(r) + i}` for `false`.
    - For `bit_binary_search`, whether `r` is not empty and its last position, for `true`, or its first, for
      `false`, holds `value`.
- *Complexity:* O(`i`/`D`) for `bit_lower_bound`, `bit_upper_bound` and `bit_equal_range`: a search up to the block
  holding the first `true`, where [[alg.binary.search]](https://eel.is/c++draft/alg.binary.search) bisects. O(1) for
  `bit_binary_search`, which reads one position.
