# `<xstd/bits/bit_algorithm/bit_generate.hpp>`, `<xstd/bits/bit_algorithm/bit_generate_n.hpp>`

## `bit_generate`, `bit_generate_n`

As `ranges::generate` and `ranges::generate_n` in [[alg.generate]](https://eel.is/c++draft/alg.generate), with:

- *Constraints:* `R` is a writable sequence of ours, a window included, or `O` a mutable iterator of ours;
  `invocable<F&>` is modeled and its result converts to `bool`.
- *Effects:* Calls `gen` once per position, lowest first, and writes the answers a block of the destination at a
  time, as `bit_copy` writes.
- *Returns:* `ranges::end(r)`, or for `bit_generate_n` `first + max(0, n)`; the classic `bit_generate` returns
  nothing.
- *Complexity:* Exactly `N` applications of `gen`, and O(`N`/`D`) block writes.
