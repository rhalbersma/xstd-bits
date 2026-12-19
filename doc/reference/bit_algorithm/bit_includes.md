# `<xstd/bits/bit_algorithm/bit_includes.hpp>`, `<xstd/bits/bit_algorithm/bit_intersects.hpp>`, `<xstd/bits/bit_algorithm/bit_disjoint.hpp>`

## `bit_includes`, `bit_intersects`, `bit_disjoint`

As `ranges::includes` in [[includes]](https://eel.is/c++draft/includes), and as whether `ranges::set_intersection`
in [[set.intersection]](https://eel.is/c++draft/set.intersection) would write a key, or none, with:

- *Constraints:* `S` is a set of ours, a view included. The second parameter is `const type_identity_t<S>&`, so `S`
  deduces from `s1` alone and `s2` converts to it: a flag set takes a flag second,
  `bit_includes(perms, fs::perms::owner_read)`, and `bit_fixed_set<8>` with `bit_fixed_set<9>` is turned away.
- *Returns:*
    - `bit_includes`: whether every key of `s2` is a key of `s1`, as `ranges::includes(s1, s2, s1.key_comp())`;
    - `bit_intersects`: whether some key is a key of both;
    - `bit_disjoint`: `not bit_intersects(s1, s2)`.
- *Complexity:* O(`K`), where `K` is the number of blocks of the wider. The blocks both storages hold are compared
  pairwise, and `bit_includes` also asks whether `s2` holds a key in the blocks above `s1`'s. A width of zero
  fixed in the type is answered without a block: `true` for `bit_includes`, `false` for `bit_intersects`.
- They answer at any two run-time widths.
- Two sets of one width kind and width over different blocks or storages, such as `bit_fixed_set<8>` and
  `basic_bit_fixed_set<size_t, uint8_t, 8>`, are compared 64 positions at a time, under the rule `bit_equal` has.
- *Remarks:* `x` is a subset of `y` where `bit_includes(y, x)`, and a proper one where `not bit_includes(x, y)` as
  well; every other relation between two sets is spelled from these three.

### Over ranges of keys

```cpp
template<see below I1, see below S1, see below I2, see below S2>
  constexpr auto ranges::bit_includes(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;
template<see below I1, see below S1, see below I2, see below S2>
  constexpr auto ranges::bit_intersects(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;
template<see below I1, see below S1, see below I2, see below S2>
  constexpr auto ranges::bit_disjoint(I1 first1, S1 last1, I2 first2, S2 last2) noexcept -> bool;
template<see below I1, see below I2>
  constexpr auto bit_includes(I1 first1, I1 last1, I2 first2, I2 last2) noexcept -> bool;
```

- *Constraints:* `[first1, last1)` and `[first2, last2)` are ranges of keys whose sets' keys mean the same positions
  in the same order; their blocks, storages and widths may differ.
- *Returns:* The answer over the keys each range holds, as `ranges::includes(first1, last1, first2, last2, comp)`
  with the sets' comparator `comp`, and as whether `ranges::set_intersection` over them would write a key.
- *Complexity:* O(`N`/64), where `N` is the number of positions the two ranges span between them.
