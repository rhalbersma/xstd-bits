# `<xstd/bits/bit_algorithm/bit_starts_with.hpp>`, `<xstd/bits/bit_algorithm/bit_ends_with.hpp>`

## `bit_starts_with`, `bit_ends_with`

As `ranges::starts_with` and `ranges::ends_with` in [[alg.starts.with]](https://eel.is/c++draft/alg.starts.with)
and [[alg.ends.with]](https://eel.is/c++draft/alg.ends.with), without a predicate, with:

- *Constraints:* `R1` and `R2` are sequences of ours, windows included, over any two block types.
- *Returns:* Whether `r2` is no longer than `r1` and equals as much of `r1`, from its front for `bit_starts_with`
  and from its back for `bit_ends_with`.
- *Complexity:* O(`N2`/`D`): the positions of `r2` are compared a block at a time, at whatever offsets the two
  start, to the first block that differs.
- The standard gives these no classic form in `std`, so neither has one in `xstd`.
