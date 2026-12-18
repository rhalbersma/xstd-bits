# `<xstd/bits/bit_algorithm/bit_copy.hpp>`, `<xstd/bits/bit_algorithm/bit_copy_n.hpp>`, `<xstd/bits/bit_algorithm/bit_copy_if.hpp>`, `<xstd/bits/bit_algorithm/bit_copy_backward.hpp>`, `<xstd/bits/bit_algorithm/bit_move.hpp>`, `<xstd/bits/bit_algorithm/bit_move_backward.hpp>`

## `bit_copy`, `bit_copy_backward`, `bit_move`, `bit_move_backward`

As `ranges::copy` and `ranges::copy_backward` in [[alg.copy]](https://eel.is/c++draft/alg.copy), and `ranges::move`
and `ranges::move_backward` in [[alg.move]](https://eel.is/c++draft/alg.move), with:

- *Constraints:* `R` is a sequence of ours, a window included, and `O` is an output iterator of ours.
- *Preconditions:* Where the destination lies in the blocks `r` reads, `out`, or for the backward forms `out_last`,
  is not in `(ranges::begin(r), ranges::end(r))`. These are [[alg.copy]](https://eel.is/c++draft/alg.copy)'s,
  except that a destination exactly on its source is admitted.
- *Effects:* The `N` positions of `r` are written a block of the destination at a time: lowest first for `bit_copy`
  and `bit_move`, highest first for the backward forms. Source and destination may sit at any offsets in storages
  of different block types; the source's bits are assembled from its own blocks where the two differ, and each
  destination block is written under the mask of the positions that remain, so no position outside the destination
  range changes. Moving a `bool` is copying it.
- *Complexity:* O(`N`/`D`), where `D` is the digits of the narrower of the two blocks.

## `bit_copy_n`

As `ranges::copy_n` in [[alg.copy]](https://eel.is/c++draft/alg.copy), with:

- *Constraints:* `I` is an iterator of ours and `O` an output iterator of ours.
- *Effects:* `bit_copy` of the window of `max(0, n)` positions from `first`.
- *Returns:* `{first + M, out + M}`, where `M` is `max(0, n)`; the classic form returns `out + M`.
- *Complexity:* O(`M`/`D`), as `bit_copy`.

## `bit_copy_if`

As `ranges::copy_if` in [[alg.copy]](https://eel.is/c++draft/alg.copy), with:

- *Constraints:* `R` is a sequence of ours, a window included; `O` is an output iterator of ours; and
  `predicate<Pred&, bool>` is modeled.
- *Effects:* `pred` answers which of `false` and `true` are kept. Where both are, `bit_copy`; where neither is,
  nothing; where one is, the `k` positions holding it are counted and `k` copies of it written from `out`.
- *Returns:* `{ranges::end(r), out + k}`, where `k` is the number of positions kept.
- *Complexity:* At most two applications of `pred`, one each of `false` and `true`, which, being equality-preserving,
  answers every `bool` alike; a range of one element applies it once and an empty one not at all. O(`N`/`D`) block
  operations.
