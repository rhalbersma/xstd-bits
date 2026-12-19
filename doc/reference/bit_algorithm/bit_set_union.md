# `<xstd/bits/bit_algorithm/bit_set_union.hpp>`, `<xstd/bits/bit_algorithm/bit_set_intersection.hpp>`, `<xstd/bits/bit_algorithm/bit_set_difference.hpp>`, `<xstd/bits/bit_algorithm/bit_set_symmetric_difference.hpp>`

## `bit_set_union`, `bit_set_intersection`, `bit_set_difference`, `bit_set_symmetric_difference`

As `ranges::set_union`, `ranges::set_intersection`, `ranges::set_difference` and
`ranges::set_symmetric_difference` in [[set.union]](https://eel.is/c++draft/set.union),
[[set.intersection]](https://eel.is/c++draft/set.intersection),
[[set.difference]](https://eel.is/c++draft/set.difference) and
[[set.symmetric.difference]](https://eel.is/c++draft/set.symmetric.difference). Each has two kinds of form.

### Returning the set

```cpp
template<see below S>
    requires requires (const S& s) { { s | s } -> same_as<S>; }
  constexpr auto ranges::bit_set_union(const S& s1, const type_identity_t<S>& s2) noexcept(see below) -> S;
```

and its siblings over `&`, `-` and `^`, with:

- *Constraints:* `S` is a set of ours whose operator `|`, `&`, `-` or `^` respectively answers an `S`: an owner. A
  view, which has no result to hold, is turned away. `s2` converts to `S`, as for `bit_includes`.
- *Returns:* `s1 | s2`, `s1 & s2`, `s1 - s2` and `s1 ^ s2`: the set that
  [range-v3](https://github.com/ericniebler/range-v3)'s `views::set_union(s1, s2, s1.key_comp())` and its siblings
  would hold, of the first argument's type, whatever widths held the keys.
- *Complexity:* That of the operator.
- *Remarks:* The exception specification is `noexcept(declval<const S&>() | declval<const S&>())`, with the
  operator each one calls.

### Writing the keys

```cpp
template<see below I1, see below S1, see below I2, see below S2, output_iterator<iter_value_t<I1>> O>
  constexpr auto ranges::bit_set_union(I1 first1, S1 last1, I2 first2, S2 last2, O out)
    -> ranges::set_union_result<I1, I2, O>;
template<see below R1, see below R2, output_iterator<typename remove_cvref_t<R1>::key_type> O>
  constexpr auto ranges::bit_set_union(R1&& r1, R2&& r2, O out)
    -> ranges::set_union_result<ranges::borrowed_iterator_t<R1>, ranges::borrowed_iterator_t<R2>, O>;
template<see below I1, see below I2, output_iterator<iter_value_t<I1>> O>
  constexpr auto bit_set_union(I1 first1, I1 last1, I2 first2, I2 last2, O out) -> O;
```

and their siblings, returning `set_intersection_result`, `set_difference_result` and `set_symmetric_difference_result`,
as the counterparts' forms that write through an output iterator, with:

- *Constraints:* `[first1, last1)` and `[first2, last2)` are ranges of keys, and `R1` and `R2` sets of ours, a view
  included, whose keys mean the same positions in the same order: one key type, one key mapping, one comparator. A
  set ordered by `less` with one ordered by `greater` is turned away. The blocks, storages and widths may differ.
- *Effects:* Writes each key the counterpart would write to `out`, in the order the sets share, by `*out = key;
  ++out;`. A key of both inputs is written once by `bit_set_union` and `bit_set_intersection`, and not at all by
  `bit_set_difference` and `bit_set_symmetric_difference`, as the counterparts do for sets.
- *Returns:* `{last1, last2, out}` with `out` past the last key written, `{last1, out}` for `bit_set_difference`;
  the range form returns the ends of `r1` and `r2`, and the classic form `out` alone.
- *Complexity:* O(`N`/64 + `k`), where `N` is the number of positions the two ranges span between them and `k` the
  number of keys written: the inputs are read 64 positions at a time and combined, then a key written per set bit.
- *Remarks:* The output overlapping an input is undefined, as for the counterparts.
