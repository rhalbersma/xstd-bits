# `<xstd/bits/bit_algorithm/bit_contains.hpp>`

## `bit_contains`

As `ranges::contains` in [[alg.contains]](https://eel.is/c++draft/alg.contains), with:

- *Constraints:* `R` is a sequence of ours, a window included.
- *Returns:* Whether some position of `r` holds `value`: for `true`, whether any bit is set; for `false`, whether
  not every bit is.
- *Complexity:* O(`N`/`D`), reading up from the first block and stopping at the first that answers. The padding of
  the last block is never read as a position.
- A set is not taken: `s.contains(k)` already answers whether it holds the key `k`, in constant time.
