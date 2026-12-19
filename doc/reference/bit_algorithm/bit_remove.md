# `<xstd/bits/bit_algorithm/bit_remove.hpp>`, `<xstd/bits/bit_algorithm/bit_remove_if.hpp>`, `<xstd/bits/bit_algorithm/bit_remove_copy.hpp>`, `<xstd/bits/bit_algorithm/bit_remove_copy_if.hpp>`

## `bit_remove`, `bit_remove_if`

As `ranges::remove` and `ranges::remove_if` in [[alg.remove]](https://eel.is/c++draft/alg.remove), with:

- *Constraints:* `R` is a writable sequence of ours, a window included; for `bit_remove_if`, `predicate<Pred&, bool>`
  is modeled.
- *Effects:* What remains of a range of `bool`s is `k` copies of the one value kept, or all of it, or none of it.
  `bit_remove` keeps `!value`; `bit_remove_if` asks `pred` about each `bool` once, as `bit_copy_if` does. Where one
  value is kept, its `k` positions are counted and the first `k` positions set to it.
- *Returns:* `{ranges::begin(r) + k, ranges::end(r)}`, where `k` is the number of positions kept; the classic forms
  return `first + k`.
- *Complexity:* At most two applications of `pred`, as `bit_copy_if`; O(`N`/`D`) block operations.
- *Remarks:* The positions from `k` on are left as they were, which [[alg.remove]](https://eel.is/c++draft/alg.remove)
  leaves unspecified.

## `bit_remove_copy`, `bit_remove_copy_if`

As `ranges::remove_copy` and `ranges::remove_copy_if` in [[alg.remove]](https://eel.is/c++draft/alg.remove), with:

- *Constraints:* `R` is a sequence of ours, a window included; `O` is an output iterator of ours; for
  `bit_remove_copy_if`, `predicate<Pred&, bool>` is modeled.
- *Effects:* `bit_copy_if` with the predicate answering `b != value`, or `!pred(b)`.
- *Returns:* `{ranges::end(r), out + k}`; the classic forms return `out + k`.
- *Complexity:* As `bit_copy_if`.
