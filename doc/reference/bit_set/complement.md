# `<xstd/bits/bit_set/complement.hpp>`

## `complement`

```cpp
constexpr auto complement(see below const& x, size_t n) -> see below;
```

- `x` is any owning set of `<xstd/bits/bit_set.hpp>`, or a `bit_small_set`.
- *Preconditions:* `n <= x.max_size()`.
- *Returns:* a set of `x`'s type holding the keys at the first `n` positions that `x` does not hold. For integer keys
  these are the keys below `n`. A key of `x` at position `n` or above is dropped.
- *Complexity:* a copy of `x` and one pass over the blocks of `n` positions.
- *Throws:* what growing to `n` positions throws; nothing over a fixed width.
- *Remarks:* A complement needs a universe. `bit_fixed_set<N>` and `bit_inplace_set<N>` name one in their type, and
  there `~x` is `complement(x, x.max_size())`. `bit_set` and `bit_small_set` name none, so they have no `~`, and `n` is
  the universe.
