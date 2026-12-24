//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP

#include <xstd/bits/detail/any_block.hpp>           // either_block
#include <xstd/bits/detail/block_chunks.hpp>        // find_chunk, find_chunk_down
#include <xstd/bits/detail/shift.hpp>               // partial_block_mask, shl, shr
#include <xstd/bits/detail/side_by_side_blocks.hpp> // one_or_two_blocks
#include <xstd/ints/bit/ranges/countl_one.hpp>      // ranges::countl_one
#include <xstd/ints/bit/ranges/countl_zero.hpp>     // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_one.hpp>      // ranges::countr_one
#include <xstd/ints/bit/ranges/countr_zero.hpp>     // ranges::countr_zero
#include <xstd/ints/bit/ranges/popcount.hpp>        // ranges::popcount
#include <algorithm>                                // min, partition_point, transform
#include <array>                                    // array
#include <bit>                                      // bit_floor
#include <cstddef>                                  // size_t
#include <limits>                                   // numeric_limits
#include <ranges>                                   // iota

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
        auto const flip = flip_for<block_type>(value);
        if constexpr (requires { c.blocks(); }) {
                auto const blocks = c.blocks();
                auto const first  = n / digits;
                auto const last   = (n + len - 1UZ) / digits;
                auto const head   = shr(static_cast<block_type>(blocks[first] ^ flip), n % digits);
                if (first == last or head != block_type{}) {
                        return head == block_type{} ? len : std::ranges::min(static_cast<std::size_t>(xstd::ranges::countr_zero(head)), len);
                }
                auto const rest  = blocks.subspan(first + 1UZ, last - first);
                auto const split = std::ranges::partition_point(rest.first(rest.size() - 1UZ), [&](block_type block) -> bool { return block == flip; });
                auto const i     = static_cast<std::size_t>(split - rest.begin());
                auto const block = static_cast<block_type>(rest[i] ^ flip);
                return std::ranges::min(((first + 1UZ + i) * digits) + xstd::ranges::countr_zero(block) - n, len);
        } else {
                auto const block_from = [&](std::size_t i) -> block_type {
                        auto const k = i * digits;
                        return static_cast<block_type>(static_cast<block_type>(c.block_at(n + k) ^ flip) & partial_block_mask<block_type>(std::ranges::min(digits, len - k)));
                };
                auto const chunks = std::views::iota(0UZ, ((len - 1UZ) / digits) + 1UZ);
                auto const split  = std::ranges::partition_point(chunks, [&](std::size_t i) -> bool { return block_from(i) == block_type{}; });
                return split == chunks.end() ? len : (*split * digits) + xstd::ranges::countr_zero(block_from(*split));
        }
}

// The last of the len positions from n that holds value, counted from n, or len where none does, over stored blocks.
template<class Bits>
[[nodiscard]] constexpr auto find_last_value_in_blocks(Bits const& c, std::size_t n, std::size_t len, bool value) noexcept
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

// The starts in lo whose next width positions, read on into hi, all hold ones, for a width of at most a block.
template<class Block>
[[nodiscard]] constexpr auto run_starts(Block lo, Block hi, std::size_t width) noexcept
        -> Block
{
        constexpr auto digits = static_cast<std::size_t>(std::numeric_limits<Block>::digits);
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

// The start of the first run of want positions holding value among the len from n, counted from n, over stored blocks.
template<class Bits>
[[nodiscard]] constexpr auto search_run_in_blocks(Bits const& c, std::size_t n, std::size_t len, std::size_t want, bool value) noexcept
        -> std::size_t
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        constexpr auto group  = 8UZ;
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
                if (i > last) {
                        return block_type{};
                }
                auto block = static_cast<block_type>(blocks[i] ^ flip);
                if (i == first) {
                        block = static_cast<block_type>(block & below);
                }
                if (i == last) {
                        block = static_cast<block_type>(block & above);
                }
                return block;
        };
        // A start of width positions is a start of want positions where a search for the other value goes far enough.
        auto const confirm = [&](std::size_t i, block_type starts) -> std::size_t {
                while (starts != block_type{}) {
                        auto const s = (i * digits) + xstd::ranges::countr_zero(starts);
                        if (want <= digits) {
                                return s - n;
                        }
                        auto const run = find_value_in_blocks(c, s, n + len - s, not value);
                        if (run >= want) {
                                return s - n;
                        }
                        if (s + run >= (i + 1UZ) * digits) {
                                return len;
                        }
                        starts = static_cast<block_type>(starts & shl(static_cast<block_type>(~block_type{}), (s + run) % digits));
                }
                return len;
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
        auto const lows     = lane == digits ? block_type{1} : static_cast<block_type>(static_cast<block_type>(~block_type{}) / partial_block_mask<block_type>(lane));
        auto const highs    = shl(lows, lane - 1UZ);
        auto const has_lane = [&](block_type ones) -> block_type {
                auto const zeros = static_cast<block_type>(~ones);
                return static_cast<block_type>(static_cast<block_type>(zeros - lows) & static_cast<block_type>(~zeros) & highs);
        };
        auto i = first + 1UZ;
        while (true) {
                // Lanes or'd in groups of eight: standard libraries vectorize a search for a value, not a predicate.
                for (; i + group < last; i += group) {
                        auto const lanes = blocks.subspan(i, group);
                        std::array<block_type, group> starts; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                        std::transform(lanes.begin(), lanes.end(), starts.begin(), [&](block_type block) -> block_type { return has_lane(static_cast<block_type>(block ^ flip)); });
                        if (either_block(starts) != block_type{}) {
                                break;
                        }
                }
                // A run whose first whole lane is in block i may start in block i - 1.
                auto const stop = std::ranges::min(i + group, last + 1UZ);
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
        if constexpr (requires { c.blocks(); }) {
                return search_run_in_blocks(c, n, len, want, value);
        }
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        auto const flip       = flip_for<block_type>(value);
        auto run              = 0UZ;
        auto found            = len;
        find_chunk<digits>(n, len, [&](std::size_t k, std::size_t count) -> bool {
                auto const block = static_cast<block_type>(static_cast<block_type>(c.block_at(n + k) ^ flip) & partial_block_mask<block_type>(count));
                auto const lead  = std::ranges::min(static_cast<std::size_t>(xstd::ranges::countr_one(block)), count);
                if (run + lead >= want) {
                        found = k - run;
                        return true;
                }
                if (lead == count) {
                        run += count;
                        return false;
                }
                // A run inside the block survives the shifted ands; popcount skips the blocks too sparse to hold one.
                if (want <= count and static_cast<std::size_t>(xstd::ranges::popcount(block)) >= want) {
                        auto starts = block;
                        for (auto covered = 1UZ; covered < want;) {
                                auto const step = std::ranges::min(covered, want - covered);
                                starts          = static_cast<block_type>(starts & shr(starts, step));
                                covered += step;
                        }
                        if (starts != block_type{}) {
                                found = k + xstd::ranges::countr_zero(starts);
                                return true;
                        }
                }
                run = xstd::ranges::countl_one(shl(block, digits - count));
                return false;
        });
        return found;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_HPP
