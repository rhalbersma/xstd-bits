//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_BIT_INTERSECTS_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_BIT_INTERSECTS_HPP

#include <xstd/bits/bit_algorithm/detail/key_window.hpp> // any_word, bounds_of, key_sentinel_for, same_key_iterators
#include <xstd/bits/detail/block_intersects.hpp>         // block_intersects
#include <xstd/bits/detail/comparable_readings.hpp>      // comparable_readings
#include <xstd/bits/detail/iterator_concepts.hpp>        // key_iterator
#include <xstd/bits/detail/ownership.hpp>                // reads_keys, storage_access
#include <algorithm>                                     // any_of
#include <concepts>                                      // same_as
#include <ranges>                                        // zip
#include <type_traits>                                   // remove_cvref_t, type_identity_t

namespace xstd::ranges {

// Whether std::ranges::set_intersection(s1, s2) would write a key, a block at a time; s2 converts to s1's type.
template<bits::detail::reads_keys S>
[[nodiscard]] constexpr auto bit_intersects(S const& s1, std::type_identity_t<S> const& s2) noexcept
        -> bool
{
        auto const& x = bits::detail::storage_access::bits(s1);
        auto const& y = bits::detail::storage_access::bits(s2);
        using storage = std::remove_cvref_t<decltype(x)>;
        // Only the blocks both storages have can meet, so zip stopping at the shorter is the question.
        if constexpr (storage::has_static_size and storage::static_num_blocks == 0) {
                return false;
        } else if constexpr (storage::has_static_size and storage::static_num_blocks == 1) {
                return bits::detail::block_intersects(x[0], y[0]);
        } else if constexpr (storage::has_static_size and storage::static_num_blocks == 2) {
                return bits::detail::block_intersects(x[0], y[0]) or bits::detail::block_intersects(x[1], y[1]);
        } else {
                return std::ranges::any_of(std::views::zip(x.blocks(), y.blocks()), [](auto&& _) -> bool {
                        auto&& [lhs, rhs] = _;
                        return bits::detail::block_intersects(lhs, rhs);
                });
        }
}

// Whether std::ranges::set_intersection(s1, s2) would write a key, across block types and storages of one width.
template<bits::detail::reads_keys S1, bits::detail::reads_keys S2>
        requires bits::detail::comparable_readings<S1, S2> and (not std::same_as<std::remove_cvref_t<S1>, std::remove_cvref_t<S2>>)
[[nodiscard]] constexpr auto bit_intersects(S1 const& s1, S2 const& s2) noexcept
        -> bool
{
        auto const& x = bits::detail::storage_access::bits(s1);
        auto const& y = bits::detail::storage_access::bits(s2);
        return bits::detail::any_word(x, bits::detail::bounds_of(x), y, bits::detail::bounds_of(y), [](auto xw, auto yw) -> bool { return (xw & yw) != 0U; });
}

// Whether std::ranges::set_intersection(first1, last1, first2, last2) would write a key, a word at a time.
template<bits::detail::key_iterator I1, bits::detail::key_sentinel_for<I1> S1, bits::detail::key_iterator I2, bits::detail::key_sentinel_for<I2> S2>
        requires bits::detail::same_key_iterators<I1, I2>
[[nodiscard]] constexpr auto bit_intersects(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> bool
{
        decltype(auto) x = bits::detail::storage_access::iterated_bits(first1);
        decltype(auto) y = bits::detail::storage_access::iterated_bits(first2);
        return bits::detail::any_word(x, bits::detail::bounds_of(first1, last1), y, bits::detail::bounds_of(first2, last2), [](auto xw, auto yw) -> bool { return (xw & yw) != 0U; });
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_BIT_INTERSECTS_HPP
