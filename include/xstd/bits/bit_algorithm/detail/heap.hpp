//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_HEAP_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_HEAP_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp> // read_block
#include <xstd/bits/detail/shift.hpp>              // partial_block_mask
#include <xstd/ints/bit.hpp>                       // bit_expand
#include <xstd/ints/bit/ranges/countr_zero.hpp>    // ranges::countr_zero
#include <algorithm>                               // min
#include <cstddef>                                 // size_t

namespace xstd::bits::detail {

// The first of the len positions of c from s whose true sits under a false parent, or len: a block of parents at a time.
template<class Bits>
[[nodiscard]] constexpr auto find_heap_violation(Bits const& c, std::size_t s, std::size_t len) noexcept
        -> std::size_t
{
        using block_type       = Bits::block_type;
        constexpr auto digits  = Bits::bits_per_block;
        constexpr auto parents = digits / 2UZ;
        constexpr auto evens   = static_cast<block_type>(static_cast<block_type>(~block_type{}) / 3U);
        for (auto p = 0UZ; (2UZ * p) + 1UZ < len; p += parents) {
                auto const first    = (2UZ * p) + 1UZ;
                auto const count    = std::min(digits, len - first);
                auto const spread   = xstd::bit_expand(read_block<block_type>(c, s + p, (count + 1UZ) / 2UZ), evens);
                auto const parented = static_cast<block_type>(spread | static_cast<block_type>(spread << 1U));
                auto const orphans  = static_cast<block_type>(static_cast<block_type>(read_block<block_type>(c, s + first, count) & static_cast<block_type>(~parented)) & partial_block_mask<block_type>(count));
                if (orphans != block_type{}) {
                        return first + xstd::ranges::countr_zero(orphans);
                }
        }
        return len;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_HEAP_HPP
