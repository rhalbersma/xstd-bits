//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP

#include <xstd/bits/detail/any_block.hpp>           // either_block
#include <xstd/bits/detail/shift.hpp>               // partial_block_mask, shl, shr
#include <xstd/bits/detail/side_by_side_blocks.hpp> // one_or_two_blocks
#include <xstd/ints/bit/ranges/countl_one.hpp>      // ranges::countl_one
#include <xstd/ints/bit/ranges/countl_zero.hpp>     // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_one.hpp>      // ranges::countr_one
#include <xstd/ints/bit/ranges/countr_zero.hpp>     // ranges::countr_zero
#include <xstd/ints/limits.hpp>                     // numeric_limits
#include <algorithm>                                // min, partition_point, transform
#include <array>                                    // array
#include <bit>                                      // bit_floor
#include <cassert>                                  // assert
#include <cstddef>                                  // size_t
#include <type_traits>                              // remove_cvref_t

namespace xstd::bits::detail {

// All ones where value is false, all zeros where true: an xor turns a search for false into one for true.
template<class Block>
[[nodiscard]] constexpr auto flip_for(bool value) noexcept
        -> Block
{
        return value ? Block{} : static_cast<Block>(~Block{});
}

// The first of the len positions from n that holds value, counted from n, or len where none does.
template<class Bits>
[[nodiscard]] constexpr auto find_value(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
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
        auto const middle = blocks.subspan(first + 1UZ, last - first - 1UZ);
        if (auto const skipped = value ? xstd::ranges::countr_zero(middle) : xstd::ranges::countr_one(middle); skipped < middle.size() * digits) {
                return ((first + 1UZ) * digits) + skipped - n;
        }
        auto const tail = static_cast<block_type>(static_cast<block_type>(blocks[last] ^ flip) & above);
        return tail == block_type{} ? len : found(last, tail);
}

// find_value where every position after the first that holds value holds it too, so that halving finds it.
template<class Bits>
[[nodiscard]] constexpr auto find_sorted_value(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        if (len == 0UZ) {
                return len;
        }
        auto const flip   = flip_for<block_type>(value);
        auto const blocks = c.blocks();
        auto const first  = n / digits;
        auto const last   = (n + len - 1UZ) / digits;
        auto const head   = shr(static_cast<block_type>(blocks[first] ^ flip), n % digits);
        if (first == last or head != block_type{}) {
                return head == block_type{} ? len : std::ranges::min(static_cast<std::size_t>(xstd::ranges::countr_zero(head)), len);
        }
        auto const middle = blocks.subspan(first + 1UZ, last - first - 1UZ);
        auto const split  = std::ranges::partition_point(middle, [&](block_type block) -> bool { return block == flip; });
        auto const i      = first + 1UZ + static_cast<std::size_t>(split - middle.begin());
        auto const block  = static_cast<block_type>(blocks[i] ^ flip);
        return std::ranges::min((i * digits) + xstd::ranges::countr_zero(block) - n, len);
}

// The last of the len positions from n that holds value, counted from n, or len where none does.
template<class Bits>
[[nodiscard]] constexpr auto find_last_value(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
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
        auto const middle = blocks.subspan(first + 1UZ, last - first - 1UZ);
        if (auto const skipped = value ? xstd::ranges::countl_zero(middle) : xstd::ranges::countl_one(middle); skipped < middle.size() * digits) {
                return (last * digits) - 1UZ - skipped - n;
        }
        auto const head = static_cast<block_type>(static_cast<block_type>(blocks[first] ^ flip) & below);
        return head == block_type{} ? len : found(first, head);
}

// The starts in lo whose next width positions, read on into hi, all hold ones, for a width of at most a block.
template<class Block>
[[nodiscard]] constexpr auto run_starts(Block lo, Block hi, std::size_t width) noexcept
        -> Block
{
        constexpr auto digits = static_cast<std::size_t>(xstd::numeric_limits<Block>::digits);
        for (auto covered = 1UZ; covered < width and lo != Block{};) {
                auto const step = std::ranges::min(covered, width - covered);
                lo              = static_cast<Block>(lo & static_cast<Block>(shr(lo, step) | shl(hi, digits - step)));
                hi              = static_cast<Block>(hi & shr(hi, step));
                covered += step;
        }
        return lo;
}

// The starts in block whose next width positions, none of them past it, all hold ones.
template<class Block>
[[nodiscard]] constexpr auto run_starts(Block block, std::size_t width) noexcept
        -> Block
{
        for (auto covered = 1UZ; covered < width and block != Block{};) {
                auto const step = std::ranges::min(covered, width - covered);
                block           = static_cast<Block>(block & static_cast<Block>(block >> step));
                covered += step;
        }
        return block;
}

// Blocks are searched in groups: standard libraries vectorize a search for a value, not one for a predicate.
inline constexpr auto blocks_per_group = 8UZ;

// The first block from i of a group before last that holds a match, or of the group that would reach last.
template<class Blocks, class Matches>
[[nodiscard]] constexpr auto skip_groups(Blocks blocks, std::size_t i, std::size_t last, Matches matches) noexcept
        -> std::size_t
{
        using block_type = std::remove_cvref_t<decltype(blocks[i])>;
        for (; i + blocks_per_group < last; i += blocks_per_group) {
                auto const group = blocks.subspan(i, blocks_per_group);
                std::array<block_type, blocks_per_group> matched; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                std::transform(group.begin(), group.end(), matched.begin(), matches);
                if (either_block(matched) != block_type{}) {
                        break;
                }
        }
        return i;
}

// The lowest bit of every lane, for lanes of a power of two bits that fill a block.
template<class Block>
[[nodiscard]] constexpr auto lane_lows(std::size_t lane) noexcept
        -> Block
{
        assert(lane != 0UZ);
        return lane == static_cast<std::size_t>(xstd::numeric_limits<Block>::digits) ? Block{1} : static_cast<Block>(static_cast<Block>(~Block{}) / partial_block_mask<Block>(lane));
}

// The start of the first run of want positions holding value among the len from n, counted from n, over stored blocks.
template<class Bits>
[[nodiscard]] constexpr auto search_run_in_blocks(Bits const& c, std::size_t n, std::size_t len, std::size_t want, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        if (len < want) {
                return len;
        }
        auto const blocks = c.blocks();
        auto const flip   = flip_for<block_type>(value);
        auto const first  = n / digits;
        auto const last   = (n + len - 1UZ) / digits;
        auto const below  = shl(static_cast<block_type>(~block_type{}), n % digits);
        auto const above  = partial_block_mask<block_type>(((n + len - 1UZ) % digits) + 1UZ);
        auto const width  = std::ranges::min(want, digits);
        auto const held   = [&](std::size_t i) -> block_type {
                auto block = static_cast<block_type>(blocks[i] ^ flip);
                if (i == first) {
                        block = static_cast<block_type>(block & below);
                }
                if (i == last) {
                        block = static_cast<block_type>(block & above);
                }
                return block;
        };
        // The first start stands for its block: a run over a block long that ends too soon ends past every later start.
        auto const confirm = [&](std::size_t i, block_type starts) -> std::size_t {
                if (starts == block_type{}) {
                        return len;
                }
                auto const s = (i * digits) + xstd::ranges::countr_zero(starts);
                return want <= digits or find_value(c, s, n + len - s, not value) >= want ? s - n : len;
        };
        auto const scan = [&](std::size_t i) -> std::size_t { return confirm(i, i == last ? run_starts(held(i), width) : run_starts(held(i), held(i + 1UZ), width)); };
        if (auto const found = scan(first); found != len) {
                return found;
        }
        if (last - first < 2UZ) {
                return first == last ? len : scan(last);
        }
        // A run of want positions holds an aligned lane of the widest power of two bits with 2 * lane - 1 <= want.
        auto const lane     = std::ranges::min(std::bit_floor((want + 1UZ) / 2UZ), digits);
        auto const lows     = lane_lows<block_type>(lane);
        auto const highs    = shl(lows, lane - 1UZ);
        auto const has_lane = [&](block_type ones) -> block_type {
                auto const zeros = static_cast<block_type>(~ones);
                return static_cast<block_type>(static_cast<block_type>(static_cast<block_type>(zeros - lows) & static_cast<block_type>(~zeros)) & highs);
        };
        auto i = first + 1UZ;
        while (true) {
                i = skip_groups(blocks, i, last, [&](block_type block) -> block_type { return has_lane(static_cast<block_type>(block ^ flip)); });
                // A run whose first whole lane is in block i may start in block i - 1.
                auto const stop = std::ranges::min(i + blocks_per_group, last + 1UZ);
                for (auto from = i - 1UZ; from < stop; ++from) {
                        if (auto const found = scan(from); found != len) {
                                return found;
                        }
                }
                i = stop;
                if (i > last) {
                        return len;
                }
        }
}

// The start of the first run of at most a block's want positions holding value, over a storage of one or two blocks.
template<one_or_two_blocks Bits>
[[nodiscard]] constexpr auto search_run_in_two(Bits const& c, std::size_t n, std::size_t len, std::size_t want, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        auto const flip       = flip_for<block_type>(value);
        auto const held       = [&](std::size_t k) -> block_type { return static_cast<block_type>(static_cast<block_type>(c.block_at(n + k) ^ flip) & partial_block_mask<block_type>(std::ranges::min(len - k, digits))); };
        auto const start      = [&](std::size_t k, block_type starts) -> std::size_t { return starts == block_type{} ? len : k + xstd::ranges::countr_zero(starts); };
        if (len <= digits) {
                return len < want ? len : start(0UZ, run_starts(held(0UZ), want));
        }
        auto const hi    = held(digits);
        auto const found = start(0UZ, run_starts(held(0UZ), hi, want));
        return found != len ? found : start(digits, run_starts(hi, want));
}

// The start of the first run of want positions holding value among the len from n, counted from n, or len where none.
template<class Bits>
[[nodiscard]] constexpr auto search_run(Bits const& c, std::size_t n, std::size_t len, std::size_t want, bool value) noexcept
        -> std::size_t
{
        if constexpr (one_or_two_blocks<Bits>) {
                if (want <= Bits::bits_per_block) {
                        return search_run_in_two(c, n, len, want, value);
                }
        }
        return search_run_in_blocks(c, n, len, want, value);
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP
