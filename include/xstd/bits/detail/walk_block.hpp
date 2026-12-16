//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_WALK_BLOCK_HPP
#define XSTD_BITS_DETAIL_WALK_BLOCK_HPP

#include <xstd/bits/detail/shift.hpp>              // shl
#include <xstd/ints/bit/countl_zero.hpp>           // ranges::countl_zero
#include <xstd/ints/concepts/unsigned_integer.hpp> // unsigned_integer
#include <xstd/ints/limits.hpp>                    // numeric_limits
#include <cstddef>                                 // size_t

// The step every downward walk and every pop from the top takes: clear the highest set position.
namespace xstd::bits::detail {

// The block with its highest set position cleared: no BLSR clears from the top, so this clears by offset.
template<xstd::unsigned_integer Block>
[[nodiscard]] constexpr auto drop_highest(Block block) noexcept
        -> Block
{
        constexpr auto left_bit = static_cast<std::size_t>(xstd::numeric_limits<Block>::digits) - 1UZ;
        return static_cast<Block>(block ^ shl(Block{1}, left_bit - xstd::ranges::countl_zero(block)));
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_WALK_BLOCK_HPP
