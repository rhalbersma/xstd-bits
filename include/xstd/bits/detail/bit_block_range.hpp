//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_BIT_BLOCK_RANGE_HPP
#define XSTD_BITS_DETAIL_BIT_BLOCK_RANGE_HPP

#include <xstd/ints/concepts/block_range.hpp>      // block_range
#include <xstd/ints/concepts/unsigned_integer.hpp> // unsigned_integer
#include <ranges>                                  // range_size_t
#include <type_traits>                             // is_volatile_v

namespace xstd::bits::detail {

// One block, const or not but never volatile: block algorithms copy and merge the accesses a register keeps apart.
template<class Block>
concept bit_block = xstd::unsigned_integer<Block> and (not std::is_volatile_v<Block>);

// The blocks the range overloads of <xstd/ints/bit.hpp> take, which the storage subscripts.
template<class Blocks>
concept bit_block_range =
        xstd::block_range<Blocks> and
        // A std::initializer_list is contiguous and sized but has no subscript, so it is not lent as storage.
        requires (Blocks& blocks, std::ranges::range_size_t<Blocks> n) { blocks[n]; };

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_BIT_BLOCK_RANGE_HPP
