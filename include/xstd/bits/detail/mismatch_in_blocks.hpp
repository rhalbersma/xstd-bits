//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_MISMATCH_IN_BLOCKS_HPP
#define XSTD_BITS_DETAIL_MISMATCH_IN_BLOCKS_HPP

#include <xstd/bits/detail/shift.hpp>           // partial_block_mask, shl, shr
#include <xstd/ints/bit/ranges/countr_zero.hpp> // ranges::countr_zero
#include <algorithm>                            // min, ranges::equal
#include <concepts>                             // same_as
#include <cstddef>                              // size_t
#include <limits>                               // numeric_limits
#include <numeric>                              // transform_reduce
#include <ranges>                               // views::iota
#include <span>                                 // span
#include <utility>                              // pair

namespace xstd::bits::detail {

// Two storages whose stored blocks one loop can read side by side.
template<class X, class Y>
concept side_by_side_blocks = std::same_as<typename X::block_type, typename Y::block_type> and requires (X const& x, Y const& y) {
        x.blocks();
        y.blocks();
};

// The first of xs's blocks that differs from ys read shift bits up, with the difference, or xs.size() and zero.
template<bool Aligned, class Block>
[[nodiscard]] constexpr auto first_differing_block(std::span<Block const> xs, std::span<Block const> ys, std::size_t shift) noexcept
        -> std::pair<std::size_t, Block>
{
        constexpr auto digits = static_cast<std::size_t>(std::numeric_limits<Block>::digits);
        constexpr auto group  = 8UZ;
        auto const whole      = xs.size();
        auto const diff       = [&](std::size_t k) -> Block {
                if constexpr (Aligned) {
                        return static_cast<Block>(xs[k] ^ ys[k]);
                } else {
                        return static_cast<Block>(xs[k] ^ static_cast<Block>(shr(ys[k], shift) | shl(ys[k + 1UZ], digits - shift)));
                }
        };
        auto k = 0UZ;
        if constexpr (Aligned) {
                // Standard libraries compare unsigned blocks with memcmp, and stretches that double keep its calls few.
                for (auto stretch = 64UZ; k < whole; stretch *= 2UZ) {
                        auto const count = std::min(stretch, whole - k);
                        if (not std::ranges::equal(xs.subspan(k, count), ys.subspan(k, count))) {
                                break;
                        }
                        k += count;
                }
        }
        // Or'd in groups of eight: standard libraries vectorize a search for a value, never one for a predicate.
        for (; k + group <= whole; k += group) {
                auto const lanes = std::views::iota(k, k + group);
                auto const any   = std::transform_reduce(lanes.begin(), lanes.end(), Block{}, [](Block lhs, Block rhs) -> Block { return static_cast<Block>(lhs | rhs); }, diff);
                if (any != Block{}) {
                        break;
                }
        }
        for (; k < whole; ++k) {
                if (auto const d = diff(k); d != Block{}) {
                        return {k, d};
                }
        }
        return {whole, Block{}};
}

// The first of len positions where x from i and y from j differ, counted from i, or len where none does.
template<class X, class Y>
        requires side_by_side_blocks<X, Y>
[[nodiscard]] constexpr auto mismatch_in_blocks(X const& x, std::size_t i, Y const& y, std::size_t j, std::size_t len) noexcept
        -> std::size_t
{
        using block_type      = X::block_type;
        constexpr auto digits = X::bits_per_block;
        auto const edge       = [&](std::size_t k, std::size_t count) -> block_type {
                return static_cast<block_type>(static_cast<block_type>(x.block_at(i + k) ^ y.block_at(j + k)) & partial_block_mask<block_type>(count));
        };
        auto const head = std::min(len, (digits - (i % digits)) % digits);
        if (head != 0UZ) {
                if (auto const diff = edge(0UZ, head); diff != block_type{}) {
                        return xstd::ranges::countr_zero(diff);
                }
        }
        auto const whole               = (len - head) / digits;
        auto const from                = (j + head) / digits;
        auto const shift               = (j + head) % digits;
        auto const xs                  = x.blocks().subspan((i + head) / digits, whole);
        auto const ys                  = y.blocks().subspan(from, whole + (shift != 0UZ ? 1UZ : 0UZ));
        auto const [block, difference] = shift == 0UZ ? first_differing_block<true>(xs, ys, shift) : first_differing_block<false>(xs, ys, shift);
        if (block != whole) {
                return head + (block * digits) + xstd::ranges::countr_zero(difference);
        }
        auto const done = head + (whole * digits);
        if (done != len) {
                if (auto const diff = edge(done, len - done); diff != block_type{}) {
                        return done + xstd::ranges::countr_zero(diff);
                }
        }
        return len;
}

// Whether two windows hold the same bits: aligned, the whole blocks between the masked ends in a single comparison.
template<class X, class Y>
        requires side_by_side_blocks<X, Y>
[[nodiscard]] constexpr auto equal_in_blocks(X const& x, std::size_t i, Y const& y, std::size_t j, std::size_t len) noexcept
        -> bool
{
        using block_type      = X::block_type;
        constexpr auto digits = X::bits_per_block;
        auto const head       = std::min(len, (digits - (i % digits)) % digits);
        if ((j + head) % digits != 0UZ) {
                return mismatch_in_blocks(x, i, y, j, len) == len;
        }
        auto const same = [&](std::size_t k, std::size_t count) -> bool {
                return count == 0UZ or static_cast<block_type>(static_cast<block_type>(x.block_at(i + k) ^ y.block_at(j + k)) & partial_block_mask<block_type>(count)) == block_type{};
        };
        // Ending where both storages do, the last block's clear unused bits let it compare as stored.
        auto const to_ends = (len - head) % digits != 0UZ and i + len == x.size() and j + len == y.size();
        auto const whole   = ((len - head) / digits) + (to_ends ? 1UZ : 0UZ);
        auto const done    = to_ends ? len : head + (whole * digits);
        auto const xs      = x.blocks().subspan((i + head) / digits, whole);
        auto const ys      = y.blocks().subspan((j + head) / digits, whole);
        return same(0UZ, head) and std::ranges::equal(xs, ys) and same(done, len - done);
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_MISMATCH_IN_BLOCKS_HPP
