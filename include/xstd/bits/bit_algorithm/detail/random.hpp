//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP

#include <xstd/bits/detail/blit.hpp>                // write_up
#include <xstd/bits/detail/shift.hpp>               // shl, shr
#include <xstd/bits/detail/side_by_side_blocks.hpp> // one_or_two_blocks
#include <xstd/ints/bit/bit_reset_lowest_one.hpp>   // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/countr_zero.hpp>     // ranges::countr_zero
#include <algorithm>                                // min, transform
#include <array>                                    // array
#include <cstddef>                                  // size_t
#include <cstdint>                                  // uint64_t
#include <limits>                                   // numeric_limits
#include <random>                                   // uniform_int_distribution
#include <ranges>                                   // iota
#include <tuple>                                    // tie
#include <type_traits>                              // remove_cvref_t
#include <utility>                                  // pair

namespace xstd::bits::detail {

// A uniform draw below bound.
template<class Gen>
[[nodiscard]] auto draw_below(Gen& gen, std::size_t bound)
        -> std::size_t
{
        using distribution = std::uniform_int_distribution<std::size_t>;
        return distribution()(gen, distribution::param_type(0UZ, bound - 1UZ));
}

// The widest bounds of a pair drawn from one word, so that the product of two of them fits in 64 bits.
inline constexpr auto widest_pair = std::uint64_t{1} << 31U;

// The two halves of the 96-bit product of a word and a bound: its integral part above 64 bits, and the rest.
[[nodiscard]] constexpr auto scaled(std::uint64_t word, std::uint64_t bound) noexcept
        -> std::pair<std::uint64_t, std::uint64_t>
{
        constexpr auto half = 32U;
        constexpr auto low  = std::uint64_t{0xFFFF'FFFF};
        return {(((word >> half) * bound) + (((word & low) * bound) >> half)) >> half, word * bound};
}

// Independent uniform draws below a and b from one word: Brackett-Rozinsky and Lemire, Batched Ranged Random Integers.
template<class Gen>
[[nodiscard]] auto draw_pair_below(Gen& gen, std::uint64_t a, std::uint64_t b)
        -> std::pair<std::size_t, std::size_t>
{
        if (widest_pair < a or widest_pair < b) {
                auto const first = draw_below(gen, static_cast<std::size_t>(a));
                return {first, draw_below(gen, static_cast<std::size_t>(b))};
        }
        auto const product = a * b;
        while (true) {
                auto const [first, rest]     = scaled(std::uniform_int_distribution<std::uint64_t>()(gen), a);
                auto const [second, residue] = scaled(rest, b);
                // The words whose residue lies below 2^64 mod product are one too many for some pair of draws.
                if (residue >= product or residue >= (std::uint64_t{0} - product) % product) {
                        return {static_cast<std::size_t>(first), static_cast<std::size_t>(second)};
                }
        }
}

// Floyd's sampling of count of len positions: place(drawn, newest) takes drawn, or newest where drawn is taken.
template<class Gen, class F>
auto draw_positions(std::size_t len, std::size_t count, Gen& gen, F place)
        -> void
{
        auto const first = len - count;
        auto const pairs = count / 2UZ;
        for (auto const i : std::views::iota(0UZ, pairs)) {
                auto const newest       = first + (2UZ * i);
                auto const [one, other] = draw_pair_below(gen, newest + 1UZ, newest + 2UZ);
                place(one, newest);
                place(other, newest + 1UZ);
        }
        for (auto const newest : std::views::iota(first + (2UZ * pairs), len)) {
                place(draw_below(gen, newest + 1UZ), newest);
        }
}

// Blocks whose first len positions hold count ones, each arrangement as likely, built without an index into memory.
template<class Block, std::size_t K, class Gen>
[[nodiscard]] auto random_blocks(std::size_t len, std::size_t count, Gen& gen)
        -> std::array<Block, K>
{
        constexpr auto digits = static_cast<std::size_t>(std::numeric_limits<Block>::digits);
        auto const minority   = std::ranges::min(count, len - count);
        auto blocks           = std::array<Block, K>{};
        // All ones for the block that position at falls in, and zero for the other.
        auto const here = [](std::size_t at, std::size_t i) -> Block {
                auto const upper = K == 1UZ ? Block{} : static_cast<Block>(Block{} - static_cast<Block>(at / digits));
                return i == 0UZ ? static_cast<Block>(~upper) : upper;
        };
        draw_positions(len, minority, gen, [&](std::size_t drawn, std::size_t newest) -> void {
                auto among = Block{};
                for (auto const i : std::views::iota(0UZ, K)) {
                        among = static_cast<Block>(among | static_cast<Block>(blocks[i] & here(drawn, i)));
                }
                auto const taken = static_cast<std::size_t>(shr(among, drawn % digits) & Block{1});
                auto const at    = drawn + ((newest - drawn) * taken);
                auto const bit   = shl(Block{1}, at % digits);
                for (auto const i : std::views::iota(0UZ, K)) {
                        blocks[i] = static_cast<Block>(blocks[i] | static_cast<Block>(bit & here(at, i)));
                }
        });
        if (minority != count) {
                std::ranges::transform(blocks, blocks.begin(), [](Block block) -> Block { return static_cast<Block>(~block); });
        }
        return blocks;
}

// The len positions of c from s rewritten to hold ones set bools, each arrangement of them as likely.
template<class Bits, class Gen>
auto shuffle_bools(Bits&& c, std::size_t s, std::size_t len, std::size_t ones, Gen& gen)
        -> void
{
        using bits_type = std::remove_cvref_t<Bits>;
        if constexpr (one_or_two_blocks<bits_type>) {
                using block_type  = bits_type::block_type;
                auto const blocks = random_blocks<block_type, bits_type::static_num_blocks>(len, ones, gen);
                write_up(c, s, len, [&](std::size_t k, std::size_t) -> block_type { return blocks[k / bits_type::bits_per_block]; });
        } else {
                auto const minority = std::ranges::min(ones, len - ones);
                auto const placed   = minority == ones;
                c.set(s, len, not placed);
                draw_positions(len, minority, gen, [&](std::size_t drawn, std::size_t newest) -> void {
                        c.assign(s + drawn + ((newest - drawn) * static_cast<std::size_t>(c.test(s + drawn) == placed)), placed);
                });
        }
}

// need of the len bools of one or two blocks, in order: random blocks of need ones say which positions to take.
template<class Dst, one_or_two_blocks Src, class Gen>
auto sample_few_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len, std::size_t need, Gen& gen)
        -> void
{
        using source_type     = Src::block_type;
        using block_type      = std::remove_cvref_t<Dst>::block_type;
        constexpr auto digits = Src::bits_per_block;
        auto const chosen     = random_blocks<source_type, Src::static_num_blocks>(len, need, gen);
        auto index            = 0UZ;
        auto left             = chosen[index];
        write_up(dst, d, need, [&](std::size_t, std::size_t count) -> block_type {
                auto block = block_type{};
                for (auto const j : std::views::iota(0UZ, count)) {
                        while (left == source_type{}) {
                                left = chosen[++index];
                        }
                        auto const taken = src.test(s + (index * digits) + xstd::ranges::countr_zero(left));
                        block            = static_cast<block_type>(block | shl(static_cast<block_type>(taken), j));
                        left             = xstd::bit_reset_lowest_one(left);
                }
                return block;
        });
}

// need of the len bools of src from position s, each len choose need choice as likely, written in order to dst from d.
template<class Dst, class Src, class Gen>
auto sample_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len, std::size_t need, Gen& gen)
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        if constexpr (one_or_two_blocks<Src>) {
                if constexpr (Src::static_num_blocks != 0) {
                        sample_few_bools(dst, d, src, s, len, need, gen);
                        return;
                }
        }
        auto next      = s;
        auto left      = len;
        auto wanted    = need;
        auto spare     = 0UZ;
        auto has_spare = false;
        // Selection sampling: the next of left positions is taken with probability wanted / left, without a branch.
        write_up(dst, d, need, [&](std::size_t, std::size_t count) -> block_type {
                auto block = block_type{};
                auto taken = 0UZ;
                while (taken < count) {
                        auto drawn = spare;
                        if (has_spare) {
                                has_spare = false;
                        } else if (left == 1UZ) {
                                drawn = draw_below(gen, left);
                        } else {
                                std::tie(drawn, spare) = draw_pair_below(gen, left, left - 1UZ);
                                has_spare              = true;
                        }
                        auto const take = static_cast<std::size_t>(drawn < wanted);
                        block           = static_cast<block_type>(block | shl(static_cast<block_type>(static_cast<std::size_t>(src.test(next)) & take), taken));
                        taken += take;
                        wanted -= take;
                        ++next;
                        --left;
                }
                return block;
        });
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP
