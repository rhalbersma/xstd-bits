# `<xstd/bits/bit_algorithm/bit_merge.hpp>`

## `bit_merge`

As `ranges::merge` in [[alg.merge]](https://eel.is/c++draft/alg.merge), `false` ordered before `true`, with:

- *Constraints:* `R1` and `R2` are sequences of ours, windows included, and `O` is an output iterator of ours.
- *Preconditions:* `r1` and `r2` are sorted, and the output range overlaps neither, as
  [[alg.merge]](https://eel.is/c++draft/alg.merge) requires.
- *Effects:* Counts the `k` positions of `r1` and `r2` together that are `true`, then sets the first
  `N1 + N2 - k` positions from `out` `false` and the next `k` `true`, where `N1` and `N2` are the sizes of `r1` and
  `r2`. Every `false` is like every other, so the merge is stable.
- *Returns:* `{ranges::end(r1), ranges::end(r2), out + (N1 + N2)}`.
- *Complexity:* O((`N1` + `N2`)/`D`): a count of each input and two fills.
