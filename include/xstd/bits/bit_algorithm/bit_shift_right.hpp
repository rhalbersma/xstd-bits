//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_SHIFT_RIGHT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_SHIFT_RIGHT_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/blit.hpp>                          // copy_bools, update_short
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, whole_sequence, writable_bools
#include <xstd/bits/detail/shift.hpp>                         // shl
#include <cassert>                                            // assert
#include <cstddef>                                            // size_t
#include <iterator>                                           // iter_difference_t
#include <ranges>                                             // begin, borrowed_subrange_t, end, range_difference_t, subrange
#include <type_traits>                                        // remove_cvref_t

namespace xstd::ranges {

// std::ranges::shift_right(r, n), a block at a time: bit i + n takes bit i, and the n before the new begin read false.
template<bits::detail::writable_bools R>
constexpr auto bit_shift_right(R&& r, std::ranges::range_difference_t<R> n) noexcept
        -> std::ranges::borrowed_subrange_t<R>
{
        using bits::detail::storage_access;
        assert(0 <= n);
        auto const first = std::ranges::begin(r);
        auto const last  = std::ranges::end(r);
        if (n == 0) {
                return {first, last};
        }
        // No effects at a shift past the end, as the standard's has none; the storage's own needs n < size().
        if (last - first <= n) {
                return {last, last};
        }
        auto&& c         = storage_access::bits(r);
        using bits_type  = std::remove_cvref_t<decltype(c)>;
        using block_type = bits_type::block_type;
        auto const s     = bits::detail::first_position(r);
        auto const z     = static_cast<std::size_t>(last - first);
        auto const m     = static_cast<std::size_t>(n);
        // A window over all of its storage takes the storage's own shift, as a whole sequence does.
        if constexpr (requires { c <<= m; }) {
                if (bits::detail::whole_sequence<R> or (s == 0UZ and z == c.size())) {
                        c <<= m;
                        return {first + n, last};
                }
        }
        if (z <= bits_type::bits_per_block) {
                bits::detail::update_short(c, s, z, [=](block_type block) -> block_type { return bits::detail::shl(block, m); });
                return {first + n, last};
        }
        // Highest first, so each block is read before the one written above it can reach it.
        bits::detail::copy_bools<true>(c, s + m, c, s, z - m);
        c.set(s, m, false);
        return {first + n, last};
}

// std::ranges::shift_right(first, last, n), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_shift_right(I first, S last, std::iter_difference_t<I> n) noexcept
        -> std::ranges::subrange<I>
{
        auto w              = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_shift_right(w, n);
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::shift_right(first, last, n): the beginning of what moved.
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_shift_right(I first, I last, std::iter_difference_t<I> n) noexcept
        -> I
{
        return xstd::ranges::bit_shift_right(first, last, n).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_SHIFT_RIGHT_HPP
