# `<xstd/bits/bit_algorithm/bit_search.hpp>`, `<xstd/bits/bit_algorithm/bit_search_n.hpp>`, `<xstd/bits/bit_algorithm/bit_find_end.hpp>`

## `bit_search`, `bit_find_end`

As `ranges::search` in [[alg.search]](https://eel.is/c++draft/alg.search) and `ranges::find_end` in
[[alg.find.end]](https://eel.is/c++draft/alg.find.end), without the predicate and the projections, with:

- *Constraints:* `R1` and `R2` are sequences of ours, windows included; the iterator forms take two pairs of a
  sequence's iterators.
- *Returns:*
    - For `bit_search`, `{ranges::begin(r1) + k, ranges::begin(r1) + k + M}` for the least `k` where the `M`
      positions of `r2` equal the `M` positions of `r1` from `k`, and `{ranges::end(r1), ranges::end(r1)}` where
      none does. An empty `r2` is found at the start.
    - For `bit_find_end`, the same for the greatest such `k`. An empty `r2` is found at the end, as
      [[alg.find.end]](https://eel.is/c++draft/alg.find.end) specifies.
    - The classic forms return the first iterator alone.
- *Complexity:* At most (`N` - `M` + 1) comparisons of `M` positions, each O(`M`/`D`).

## `bit_search_n`

As `ranges::search_n` and `search_n` in [[alg.search]](https://eel.is/c++draft/alg.search), without the predicate and
the projection, with:

- *Constraints:* `R` is a sequence of ours, a window included.
- *Returns:* `{ranges::begin(r) + k, ranges::begin(r) + k + count}` for the least `k` that starts `count` positions
  equal to `value`; `{ranges::begin(r), ranges::begin(r)}` where `count` is not positive; and
  `{ranges::end(r), ranges::end(r)}` where no run is that long. The classic form returns the first iterator alone.
- *Complexity:* O(`N`/`D` + `R`), where `R` is the number of runs of `value` before the one found: each end of a run is
  found a block at a time.
