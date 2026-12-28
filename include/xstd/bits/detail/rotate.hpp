//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_ROTATE_HPP
#define XSTD_BITS_DETAIL_ROTATE_HPP

#include <xstd/bits/detail/bit_block_container.hpp> // bit_block_container
#include <xstd/bits/detail/blit.hpp>                // copy_bools, read_block, swap_bools
#include <xstd/bits/detail/num_blocks.hpp>          // holds_width
#include <xstd/bits/detail/shift.hpp>               // partial_block_mask, shl, shr
#include <array>                                    // array
#include <cstddef>                                  // size_t
#include <type_traits>                              // remove_cvref_t

namespace xstd::bits::detail {

// The len bools of c from position s rotated so that the one at s + n comes first, as Hinnant rotates vector<bool>.
template<class Bits>
constexpr auto rotate_bools(Bits&& c, std::size_t s, std::size_t n, std::size_t len) noexcept
        -> void
{
        using bits_type       = std::remove_cvref_t<Bits>;
        using block_type      = bits_type::block_type;
        constexpr auto digits = bits_type::bits_per_block;
        // Within one block's width the turn is two shifts, as std::rotr turns an unsigned integer.
        if (0UZ < n and n < len and len <= digits) {
                auto const mask  = partial_block_mask<block_type>(len);
                auto const bools = static_cast<block_type>(read_block<block_type>(c, s, len) & mask);
                c.block_at(s, static_cast<block_type>(shr(bools, n) | shl(bools, len - n)), mask);
                return;
        }
        // Hinnant's buffer at 64 blocks, not his 4: a shorter side that fits moves in one copy, not swap by swap.
        constexpr auto blocks   = 64UZ;
        constexpr auto capacity = blocks * digits;
        // A block too narrow to tile wider owners holds every sequence of its own, which the two shifts have turned.
        if constexpr (holds_width<block_type, capacity>) {
                using buffer_type = bit_block_container<std::array<block_type, blocks>, capacity>;
                auto first        = s;
                auto middle       = s + n;
                auto const last   = s + len;
                while (first < middle and middle < last) {
                        auto const left  = middle - first;
                        auto const right = last - middle;
                        if (left <= right) {
                                if (left <= capacity) {
                                        // The shorter side waits in the buffer while the longer one moves over it.
                                        auto buffer = buffer_type();
                                        copy_bools(buffer, 0UZ, c, first, left);
                                        copy_bools(c, first, c, middle, right);
                                        copy_bools(c, first + right, buffer, 0UZ, left);
                                        return;
                                }
                                // Gries and Mills: the shorter side swaps into place, and a smaller rotate remains.
                                swap_bools(c, first, c, middle, left);
                                first = middle;
                                middle += left;
                        } else {
                                if (right <= capacity) {
                                        auto buffer = buffer_type();
                                        copy_bools(buffer, 0UZ, c, middle, right);
                                        copy_bools<true>(c, first + right, c, first, left);
                                        copy_bools(c, first, buffer, 0UZ, right);
                                        return;
                                }
                                swap_bools(c, first, c, middle, right);
                                first += right;
                        }
                }
        }
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_ROTATE_HPP
