# `<xstd/bits/bit_algorithm/bit_next_permutation.hpp>`, `<xstd/bits/bit_algorithm/bit_prev_permutation.hpp>`

## `bit_next_permutation`, `bit_prev_permutation`

As `ranges::next_permutation` and `ranges::prev_permutation` in
[[alg.permutation.generators]](https://eel.is/c++draft/alg.permutation.generators), `false` ordered before `true`,
with:

- *Constraints:* `R` is a writable sequence of ours, a window included.
- *Effects:* Steps `r` to the next, or previous, arrangement of its `bool`s in lexicographical order. From the last
  arrangement, `r` sorted descending, `bit_next_permutation` wraps to the first, `r` sorted ascending, and
  `bit_prev_permutation` wraps the other way.
    - For `bit_next_permutation`, the last `false` before a `true` turns `true`, and the positions after it are
      sorted, `false` before `true`.
    - For `bit_prev_permutation`, the last `true` before a `false` turns `false`, and the positions after it are
      sorted, `true` before `false`.
- *Returns:* `{ranges::end(r), found}`, where `found` is `true` where a next, or previous, arrangement was there to
  step to, and `false` where `r` wrapped around.
- *Complexity:* O(`N`/`D`): two searches down from the last block and at most three fills, where
  [[alg.permutation.generators]](https://eel.is/c++draft/alg.permutation.generators) swaps and reverses.
