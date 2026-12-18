# `<xstd/bits/bit_algorithm/bit_find.hpp>`, `<xstd/bits/bit_algorithm/bit_find_if.hpp>`, `<xstd/bits/bit_algorithm/bit_find_if_not.hpp>`, `<xstd/bits/bit_algorithm/bit_find_last.hpp>`, `<xstd/bits/bit_algorithm/bit_find_last_if.hpp>`, `<xstd/bits/bit_algorithm/bit_find_last_if_not.hpp>`

## `bit_find`, `bit_find_if`, `bit_find_if_not`, `bit_find_last`, `bit_find_last_if`, `bit_find_last_if_not`

As `ranges::find`, `ranges::find_if`, `ranges::find_if_not`, `ranges::find_last`, `ranges::find_last_if` and
`ranges::find_last_if_not` in [[alg.find]](https://eel.is/c++draft/alg.find) and
[[alg.find.last]](https://eel.is/c++draft/alg.find.last), with:

- *Constraints:* For `bit_find` and `bit_find_last`, `R` is a sequence of ours, a window included. For the
  forms taking `pred`, `R` is a sequence or a set of ours, a window included, and `predicate<Pred&,
  ranges::range_value_t<R>>` is modeled.
- *Returns:*
    - For `bit_find`, `ranges::begin(r) + i`, where `i` is the first position holding `value`, or `ranges::size(r)`
      where none does.
    - For `bit_find_if`, the iterator to the first element, a `bool` or a key, in the order `r` iterates, for which
      `pred` returns `true`, or `ranges::end(r)` where there is none.
    - For `bit_find_if_not`, the same for the first element for which `pred` returns `false`.
    - For `bit_find_last`, `{ranges::begin(r) + i, ranges::end(r)}`, where `i` is the last such position, or
      `{ranges::end(r), ranges::end(r)}` where none is.
    - For `bit_find_last_if` and `bit_find_last_if_not`, `{i, ranges::end(r)}`, where `i` is the iterator to the
      last element, in the order `r` iterates, for which `pred` returns `true` or `false`, or `ranges::end(r)`.
- *Complexity:* O(`N`/`D`) for `bit_find` and `bit_find_last`. `bit_find` reads up from the first block and
  `bit_find_last` down from the last, each stopping at the block that holds the answer. A search for `false` reads
  the blocks complemented, at the same cost. For the forms taking `pred`:
    - over a set, one load per block up to the one holding the answer, and one application of `pred` per key before
      it and to it, the keys coming from each block lowest first or highest first, as the set orders them and as
      the search runs, from the front or from the back;
    - over a sequence, at most two applications of `pred`, which, being equality-preserving, answers every `bool`
      alike, and then `bit_find` or `bit_find_last` for the one value it accepts. A sequence of one element applies `pred` once.
- `bit_find_if` hands `pred` each element by value. Over a set it is the early exit `bit_for_each` has none of, and
  walks the keys without the iterator, whose increment searches again from the position it holds.

### `bit_find_if` over a range of keys

```cpp
template<see below I, see below S, class Pred>
    requires predicate<Pred&, iter_value_t<I>>
  constexpr auto ranges::bit_find_if(I first, S last, Pred pred) -> I;
template<see below I, class Pred>
    requires predicate<Pred&, iter_value_t<I>>
  constexpr auto bit_find_if(I first, I last, Pred pred) -> I;
```

- *Constraints:* `I` is the `const_iterator` of a set of ours, a view's included, and `S` is `I`: `[first, last)`
  is a range of keys of one set.
- *Returns:* The iterator to the first key in `[first, last)`, in the order the set iterates, for which `pred`
  returns `true`, or `last` where there is none.
- *Complexity:* One application of `pred` per key up to the answer and to it, and O(`N`/64) reads, where `N` is the
  number of positions the range spans.
