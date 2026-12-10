# `<xstd/bits/bit_algorithm/bit_unique.hpp>`, `<xstd/bits/bit_algorithm/bit_unique_copy.hpp>`

## `bit_unique`, `bit_unique_copy`

As `ranges::unique` and `ranges::unique_copy` in [[alg.unique]](https://eel.is/c++draft/alg.unique), over
`ranges::equal_to`, with:

- *Constraints:* `R` is a sequence of ours, a window included, writable for `bit_unique`; for `bit_unique_copy`, `O`
  is an output iterator of ours.
- *Effects:* The first `bool` of each run of equal ones alternates, so what remains is the `k` runs' first `bool`s,
  starting from the first position's and alternating. `k` is counted a block at a time, as the positions where a
  `bool` differs from the next, plus one; the `k` positions are written as alternating blocks from the first
  position, or from `out`.
- *Returns:* For `bit_unique`, `{ranges::begin(r) + k, ranges::end(r)}`, and for `bit_unique_copy`,
  `{ranges::end(r), out + k}`; the classic forms return `first + k` and `out + k`.
- *Complexity:* O(`N`/`D`).
- *Remarks:* `bit_unique` leaves the positions from `k` on as they were, which
  [[alg.unique]](https://eel.is/c++draft/alg.unique) leaves unspecified.
