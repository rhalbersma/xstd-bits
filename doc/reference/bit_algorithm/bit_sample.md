# `<xstd/bits/bit_algorithm/bit_sample.hpp>`, `<xstd/bits/bit_algorithm/bit_shuffle.hpp>`

## `bit_sample`

As `ranges::sample` in [[alg.random.sample]](https://eel.is/c++draft/alg.random.sample), with:

- *Constraints:* `R` is a sequence of ours, a window included; `O` is an output iterator of ours; and
  `uniform_random_bit_generator<remove_reference_t<Gen>>` is modeled.
- *Effects:* Selection sampling: each of the `N` positions in turn is taken with probability *need*/*left*, where
  *need* is the number still to take and *left* the number not yet considered, until `M = min(n, N)` are taken. Each
  of the `N` choose `M` sets of positions is as likely, and the `bool`s taken are written in order from `out`, a
  block of the destination at a time.
- *Returns:* `out + M`.
- *Complexity:* At most `N` draws from `uniform_int_distribution`, and O(`M`/`D`) block writes.
- *Remarks:* It is stable, as [[alg.random.sample]](https://eel.is/c++draft/alg.random.sample) requires of a forward
  range. It is not `constexpr`, as `ranges::sample` is not, and the same generator does not draw what
  `ranges::sample` draws from it.

## `bit_shuffle`

As `ranges::shuffle` in [[alg.random.shuffle]](https://eel.is/c++draft/alg.random.shuffle), with:

- *Constraints:* `R` is a writable sequence of ours, a window included, and
  `uniform_random_bit_generator<remove_reference_t<Gen>>` is modeled.
- *Effects:* A permutation of `bool`s is fixed by where its `k` ones go. Counts them, then rewrites the positions in
  turn, each `true` with probability *ones*/*left*, *ones* being the ones still to place and *left* the positions
  not yet written, so each of the `N` choose `k` arrangements is as likely.
- *Returns:* `ranges::end(r)`; the classic form returns nothing.
- *Complexity:* Exactly `N` draws from `uniform_int_distribution`, and O(`N`/`D`) block operations.
- *Remarks:* It is not `constexpr`, as `ranges::shuffle` is not, and the same generator does not draw what
  `ranges::shuffle` draws from it.
