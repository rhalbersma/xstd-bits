//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_PACK_BOOLS_HPP
#define XSTD_BITS_DETAIL_PACK_BOOLS_HPP

#include <xstd/bits/detail/shift.hpp> // shl
#include <array>                      // array
#include <bit>                        // bit_cast, byteswap, endian
#include <cstddef>                    // size_t
#include <cstdint>                    // uint64_t

namespace xstd::bits::detail {

// Eight bools as eight bits, the first lowest: the product brings bit 0 of byte i to bit 56 + i, and no sum carries.
[[nodiscard]] constexpr auto pack_eight(std::array<bool, 8> const& bools) noexcept
        -> std::uint64_t
{
        static_assert(sizeof(bools) == sizeof(std::uint64_t));
        auto bytes = std::bit_cast<std::uint64_t>(bools);
        if constexpr (std::endian::native == std::endian::big) {
                bytes = std::byteswap(bytes);
        }
        return (bytes * 0x0102'0408'1020'4080U) >> 56U;
}

// Digits bools drawn from next in order, the first in the lowest bit: drawn into bytes, so no bit waits on the last.
template<class Block, std::size_t Digits, class F>
[[nodiscard]] constexpr auto pack_bools(F next)
        -> Block
{
        auto block = Block{};
        for (auto k = 0UZ; k < Digits; k += 8UZ) {
                auto bools = std::array<bool, 8>();
                for (auto& b : bools) {
                        b = next();
                }
                block = static_cast<Block>(block | shl(static_cast<Block>(pack_eight(bools)), k));
        }
        return block;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_PACK_BOOLS_HPP
