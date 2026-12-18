# `<xstd/bits/bit_algorithm/bit_lexicographical_compare_three_way.hpp>`, `<xstd/bits/bit_algorithm/bit_lexicographical_compare.hpp>`

## `bit_lexicographical_compare_three_way`

As `lexicographical_compare_three_way` in [[alg.three.way]](https://eel.is/c++draft/alg.three.way), over two ranges
rather than two iterator pairs, the shape [P2022R3](https://wg21.link/P2022R3) proposes for
`ranges::lexicographical_compare_three_way`, with:

- *Constraints:* As for `bit_equal`.
- *Returns:* `lexicographical_compare_three_way(ranges::begin(r1), ranges::end(r1), ranges::begin(r2),
  ranges::end(r2))`, a `strong_ordering`. Over two sequences, `false` precedes `true` and a prefix precedes the
  longer sequence. Over two sets it is `set`'s order, the keys compared lexicographically in iteration order:
  ascending keys position by position, and descending ones as their masks compared as numbers.
- *Complexity:* As for `bit_equal`.
- *Remarks:* `lexicographical_compare(r1, r2)` is `bit_lexicographical_compare_three_way(r1, r2) < 0`.

### Over ranges of keys

```cpp
template<see below I1, see below S1, see below I2, see below S2>
  constexpr auto ranges::bit_lexicographical_compare_three_way(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
    -> strong_ordering;
template<see below I1, see below I2>
  constexpr auto bit_lexicographical_compare_three_way(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
    -> strong_ordering;
```

- *Constraints:* As for `bit_equal` over ranges of keys.
- *Returns:* `lexicographical_compare_three_way(first1, last1, first2, last2)`: the keys compared in the order the
  sets iterate, the first difference deciding and a prefix preceding the longer range.
- *Complexity:* O(`N`/64), where `N` is the number of positions the two ranges span between them.

## `bit_lexicographical_compare`

As `ranges::lexicographical_compare` and `lexicographical_compare` in
[[alg.lex.comparison]](https://eel.is/c++draft/alg.lex.comparison), with:

- *Constraints:* As `bit_lexicographical_compare_three_way`, in each of its shapes.
- *Returns:* `bit_lexicographical_compare_three_way(...) < 0` over the same arguments.
- *Complexity:* As `bit_lexicographical_compare_three_way`.
