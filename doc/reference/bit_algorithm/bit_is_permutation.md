# `<xstd/bits/bit_algorithm/bit_is_permutation.hpp>`

## `bit_is_permutation`

As `ranges::is_permutation` in [[alg.is.permutation]](https://eel.is/c++draft/alg.is.permutation), without a
predicate, with:

- *Constraints:* `R1` and `R2` are sequences of ours, windows included, over any two block types.
- *Returns:* Whether `r1` and `r2` have the same size and hold as many ones: two sequences of `bool`s are
  permutations of each other exactly then.
- *Complexity:* O(`N1`/`D1` + `N2`/`D2`) popcounts, where `ranges::is_permutation` takes O(`N`²) comparisons.
