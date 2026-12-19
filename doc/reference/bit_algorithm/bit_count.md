# `<xstd/bits/bit_algorithm/bit_count.hpp>`, `<xstd/bits/bit_algorithm/bit_count_if.hpp>`

## `bit_count`, `bit_count_if`

As `ranges::count` and `ranges::count_if` in [[alg.count]](https://eel.is/c++draft/alg.count), with:

- *Constraints:* For `bit_count`, `R` is a sequence of ours, a window included. For `bit_count_if`, `R` is a
  sequence or a set of ours, a window included, and `predicate<Pred&, ranges::range_value_t<const R>>` is modeled.
- *Returns:* As `ranges::range_difference_t<const R>`, signed as the standard's result is:
    - for `bit_count`, the number of positions of `r` holding `value`: the ones popcounted, and the zeros as
      `ranges::size(r)` less the ones;
    - for `bit_count_if`, the number of elements, `bool`s or keys, for which `pred` returns `true`.
- *Complexity:* O(`N`/`D`) popcounts for `bit_count`. The padding of the last block is never counted. For
  `bit_count_if`:
    - over a sequence, at most two applications of `pred`, which, being equality-preserving, answers every `bool`
      alike, and then the popcounts. A sequence of one element applies `pred` once.
    - over a set, one application of `pred` per key, and one load per block.
