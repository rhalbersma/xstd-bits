# `<xstd/bits/bit_algorithm/bit_is_sorted.hpp>`, `<xstd/bits/bit_algorithm/bit_is_sorted_until.hpp>`, `<xstd/bits/bit_algorithm/bit_is_partitioned.hpp>`

## `bit_is_sorted`, `bit_is_sorted_until`, `bit_is_partitioned`

As `ranges::is_sorted` and `ranges::is_sorted_until` in [[alg.sorting]](https://eel.is/c++draft/alg.sorting) and
`ranges::is_partitioned` in [[alg.partitions]](https://eel.is/c++draft/alg.partitions), over `identity()`, with:

- *Constraints:* `R` is a sequence of ours, a window included.
- *Returns:*
    - For `bit_is_sorted`, whether no `false` follows the first `true`.
    - For `bit_is_sorted_until`, `ranges::begin(r) + i`, where `i` is the first position that is `false` after the
      first that is `true`, or `ranges::size(r)` where there is none.
    - For `bit_is_partitioned`, whether no `true` follows the first `false`.
- *Complexity:* O(`N`/`D`): two searches, the second from where the first stopped. `bit_is_sorted_until` reads no
  further than the block holding the position it returns.
