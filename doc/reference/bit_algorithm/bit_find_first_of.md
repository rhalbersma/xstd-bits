# `<xstd/bits/bit_algorithm/bit_find_first_of.hpp>`

## `bit_find_first_of`

As `ranges::find_first_of` in [[alg.find.first.of]](https://eel.is/c++draft/alg.find.first.of), without a
predicate, with:

- *Constraints:* `R1` and `R2` are sequences of ours, windows included, over any two block types.
- *Returns:* `ranges::begin(r1) + i`, where `i` is the first position of `r1` holding a value that `r2` holds, or
  `ranges::end(r1)` where there is none.
- *Complexity:* O(`N2`/`D2`) to learn which of the two values `r2` holds, then, where it holds just one,
  `bit_find` for it in `r1`: O(`N1`/`D1`). Where it holds both, the answer is the first position of `r1`, and where
  neither, its end, without reading `r1`.
