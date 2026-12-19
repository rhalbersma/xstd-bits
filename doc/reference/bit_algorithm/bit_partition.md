# `<xstd/bits/bit_algorithm/bit_partition.hpp>`, `<xstd/bits/bit_algorithm/bit_partition_copy.hpp>`, `<xstd/bits/bit_algorithm/bit_stable_partition.hpp>`

## `bit_partition`, `bit_partition_copy`

As `ranges::partition` and `ranges::partition_copy` in [[alg.partitions]](https://eel.is/c++draft/alg.partitions),
over `identity()`, with:

- *Constraints:* For `bit_partition`, `R` is a writable sequence of ours, a window included. For
  `bit_partition_copy`, `R` is a sequence of ours, a window included, and `O1` and `O2` are output iterators of ours.
- *Preconditions:* For `bit_partition_copy`, the input range and the two output ranges do not overlap, as
  [[alg.partitions]](https://eel.is/c++draft/alg.partitions) requires.
- *Effects:*
    - For `bit_partition`, counts the `k` positions that are `true`, then sets the first `k` positions `true` and the
      rest `false`.
    - For `bit_partition_copy`, counts the `k` positions of `r` that are `true`, then sets `k` positions from
      `out_true` `true` and `N - k` positions from `out_false` `false`.
- *Returns:*
    - For `bit_partition`, `{ranges::begin(r) + k, ranges::end(r)}`.
    - For `bit_partition_copy`, `{ranges::end(r), out_true + k, out_false + (N - k)}`.
- *Complexity:* O(`N`/`D`): a count and, for `bit_partition_copy`, a fill of each output.

## `bit_stable_partition`

As `ranges::stable_partition` in [[alg.partitions]](https://eel.is/c++draft/alg.partitions), with:

- *Constraints:* `R` is a writable sequence of ours, a window included.
- *Effects:* As `bit_partition`: every `true` is like every other, so the partition is stable.
- *Returns:* As `bit_partition`: `{ranges::begin(r) + k, ranges::end(r)}`, where `k` is the number of positions that
  are `true`, and the first iterator alone from the classic form.
- *Complexity:* O(`N`/`D`), a count and two fills.
