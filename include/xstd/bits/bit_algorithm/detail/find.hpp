//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP

#include <xstd/bits/detail/block_chunks.hpp>    // find_chunk, find_chunk_down
#include <xstd/bits/detail/shift.hpp>           // partial_block_mask, shl
#include <xstd/ints/bit/ranges/countl_zero.hpp> // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_zero.hpp> // ranges::countr_zero
#include <cstddef>                              // size_t
#include <ranges>                               // views::iota

namespace xstd::bits::detail {

// All ones where value is false, all zeros where true: an xor turns a search for false into one for true.
template<class Block>
[[nodiscard]] constexpr auto flip_for(bool value) noexcept
        -> Block
{
        return value ? Block{} : static_cast<Block>(~Block{});
}

// The first of the len positions from n that holds value, counted from n, or len where none does, over stored blocks.
template<class Bits>
[[nodiscard]] constexpr auto find_value_in_blocks(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        constexpr auto group  = 8UZ;
        if (len == 0UZ) {
                return len;
        }
        auto const blocks = c.blocks();
        auto const flip   = flip_for<block_type>(value);
        auto const first  = n / digits;
        auto const last   = (n + len - 1UZ) / digits;
        auto const below  = shl(static_cast<block_type>(~block_type{}), n % digits);
        auto const above  = partial_block_mask<block_type>(((n + len - 1UZ) % digits) + 1UZ);
        auto const found  = [&](std::size_t i, block_type block) -> std::size_t { return (i * digits) + xstd::ranges::countr_zero(block) - n; };
        auto const head   = static_cast<block_type>(static_cast<block_type>(blocks[first] ^ flip) & below);
        if (first == last) {
                auto const block = static_cast<block_type>(head & above);
                return block == block_type{} ? len : found(first, block);
        }
        if (head != block_type{}) {
                return found(first, head);
        }
        auto i = first + 1UZ;
        // A group's blocks or'd together before one test: a test per block keeps the scan off the vector unit.
        for (; i + group <= last; i += group) {
                auto any = block_type{};
                for (auto const j : std::views::iota(0UZ, group)) {
                        any = static_cast<block_type>(any | static_cast<block_type>(blocks[i + j] ^ flip));
                }
                if (any != block_type{}) {
                        break;
                }
        }
        for (; i < last; ++i) {
                if (auto const block = static_cast<block_type>(blocks[i] ^ flip); block != block_type{}) {
                        return found(i, block);
                }
        }
        auto const tail = static_cast<block_type>(static_cast<block_type>(blocks[last] ^ flip) & above);
        return tail == block_type{} ? len : found(last, tail);
}

// The first of the len positions from n that holds value, counted from n, or len where none does.
template<class Bits>
[[nodiscard]] constexpr auto find_value(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        if constexpr (requires { c.blocks(); }) {
                return find_value_in_blocks(c, n, len, value);
        } else {
                using block_type = Bits::block_type;
                auto const flip  = flip_for<block_type>(value);
                auto found       = len;
                find_chunk<Bits::bits_per_block>(n, len, [&](std::size_t k, std::size_t count) -> bool {
                        auto const block = static_cast<block_type>(static_cast<block_type>(c.block_at(n + k) ^ flip) & partial_block_mask<block_type>(count));
                        if (block == block_type{}) {
                                return false;
                        }
                        found = k + xstd::ranges::countr_zero(block);
                        return true;
                });
                return found;
        }
}

// The last of the len positions from n that holds value, counted from n, or len where none does, over stored blocks.
template<class Bits>
[[nodiscard]] constexpr auto find_last_value_in_blocks(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        constexpr auto group  = 8UZ;
        if (len == 0UZ) {
                return len;
        }
        auto const blocks = c.blocks();
        auto const flip   = flip_for<block_type>(value);
        auto const first  = n / digits;
        auto const last   = (n + len - 1UZ) / digits;
        auto const below  = shl(static_cast<block_type>(~block_type{}), n % digits);
        auto const above  = partial_block_mask<block_type>(((n + len - 1UZ) % digits) + 1UZ);
        auto const found  = [&](std::size_t i, block_type block) -> std::size_t { return (i * digits) + digits - 1UZ - xstd::ranges::countl_zero(block) - n; };
        auto const tail   = static_cast<block_type>(static_cast<block_type>(blocks[last] ^ flip) & above);
        if (first == last) {
                auto const block = static_cast<block_type>(tail & below);
                return block == block_type{} ? len : found(last, block);
        }
        if (tail != block_type{}) {
                return found(last, tail);
        }
        auto hi = last;
        // A group's blocks or'd together before one test: a test per block keeps the scan off the vector unit.
        for (; hi >= first + 1UZ + group; hi -= group) {
                auto any = block_type{};
                for (auto const j : std::views::iota(hi - group, hi)) {
                        any = static_cast<block_type>(any | static_cast<block_type>(blocks[j] ^ flip));
                }
                if (any != block_type{}) {
                        break;
                }
        }
        for (auto i = hi - 1UZ, N = hi - (first + 1UZ); i - (first + 1UZ) < N; --i) {
                if (auto const block = static_cast<block_type>(blocks[i] ^ flip); block != block_type{}) {
                        return found(i, block);
                }
        }
        auto const head = static_cast<block_type>(static_cast<block_type>(blocks[first] ^ flip) & below);
        return head == block_type{} ? len : found(first, head);
}

// The last of the len positions from n that holds value, counted from n, or len where none does.
template<class Bits>
[[nodiscard]] constexpr auto find_last_value(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        if constexpr (requires { c.blocks(); }) {
                return find_last_value_in_blocks(c, n, len, value);
        } else {
                using block_type      = Bits::block_type;
                constexpr auto digits = Bits::bits_per_block;
                auto const flip       = flip_for<block_type>(value);
                auto found            = len;
                find_chunk_down<digits>(n, len, [&](std::size_t k, std::size_t count) -> bool {
                        auto const block = static_cast<block_type>(static_cast<block_type>(c.block_at(n + k) ^ flip) & partial_block_mask<block_type>(count));
                        if (block == block_type{}) {
                                return false;
                        }
                        found = k + digits - 1UZ - xstd::ranges::countl_zero(block);
                        return true;
                });
                return found;
        }
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP
