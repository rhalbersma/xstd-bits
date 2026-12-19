# `<xstd/bits/bit_algorithm/bit_adjacent_find.hpp>`

## `bit_adjacent_find`

As `ranges::adjacent_find` in [[alg.adjacent.find]](https://eel.is/c++draft/alg.adjacent.find), without a
predicate, with:

- *Constraints:* `R` is a sequence of ours, a window included.
- *Returns:* `ranges::begin(r) + i`, where `i` is the first position whose `bool` equals the next one's, or
  `ranges::end(r)` where no two neighbours are equal, as in a sequence of fewer than two or one that alternates.
- *Complexity:* O(`N`/`D`): `r` is compared with itself one position on, a block at a time, to the first block in
  which the two agree somewhere.
