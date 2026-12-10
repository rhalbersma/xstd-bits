# `<xstd/bits/bit_algorithm/bit_replace.hpp>`, `<xstd/bits/bit_algorithm/bit_replace_if.hpp>`, `<xstd/bits/bit_algorithm/bit_replace_copy.hpp>`, `<xstd/bits/bit_algorithm/bit_replace_copy_if.hpp>`

## `bit_replace`, `bit_replace_if`

As `ranges::replace` and `ranges::replace_if` in [[alg.replace]](https://eel.is/c++draft/alg.replace), with:

- *Constraints:* `R` is a writable sequence of ours, a window included; for `bit_replace_if`, `predicate<Pred&, bool>`
  is modeled.
- *Effects:* Replacing one `bool` with the other leaves every position holding the other, so `bit_replace` is
  `bit_fill(r, new_value)` where `old_value != new_value`, and does nothing otherwise. `bit_replace_if` asks `pred`
  about `!new_value` alone, the only `bool` a replacement changes, and fills with `new_value` where it answers
  `true`.
- *Returns:* `ranges::end(r)`; the classic forms return nothing.
- *Complexity:* At most one application of `pred`, none on an empty range. O(`N`/`D`) block operations.

## `bit_replace_copy`, `bit_replace_copy_if`

As `ranges::replace_copy` and `ranges::replace_copy_if` in [[alg.replace]](https://eel.is/c++draft/alg.replace),
with:

- *Constraints:* `R` is a sequence of ours, a window included; `O` is an output iterator of ours; for
  `bit_replace_copy_if`, `predicate<Pred&, bool>` is modeled.
- *Effects:* `bit_transform` from `r` to `out` through the function answering `new_value` for a replaced `bool` and
  the `bool` itself otherwise.
- *Returns:* `{ranges::end(r), out + N}`; the classic forms return `out + N`.
- *Complexity:* Exactly two applications of `pred`, as `bit_transform` applies its function; O(`N`/`D`) block
  operations.
