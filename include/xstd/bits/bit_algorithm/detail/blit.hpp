//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_BLIT_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_BLIT_HPP

#include <xstd/bits/detail/block_chunks.hpp> // for_each_chunk, for_each_chunk_down, min_count
#include <xstd/bits/detail/shift.hpp>        // partial_block_mask, shl, shr
#include <xstd/ints/limits.hpp>              // numeric_limits
#include <algorithm>                         // ranges::copy, ranges::copy_backward, ranges::reverse, ranges::transform, swap_ranges
#include <array>                             // array
#include <concepts>                          // convertible_to, invocable, same_as
#include <cstddef>                           // size_t
#include <functional>                        // less
#include <ranges>                            // ranges::swap, views::iota
#include <type_traits>                       // invoke_result_t, remove_cvref_t

namespace xstd::bits::detail {

// The count bits of c from position n at the bottom of a Block: c's own block, or c's blocks assembled or cut.
template<class Block, class Bits>
[[nodiscard]] constexpr auto read_block(Bits const& c, std::size_t n, std::size_t count) noexcept
        -> Block
{
        if constexpr (std::same_as<Block, typename Bits::block_type>) {
                return c.block_at(n);
        } else if constexpr (static_cast<std::size_t>(xstd::numeric_limits<Block>::digits) <= Bits::bits_per_block) {
                return static_cast<Block>(c.block_at(n));
        } else {
                auto block = Block{};
                for (auto j = 0UZ; j < count; j += Bits::bits_per_block) {
                        block = static_cast<Block>(block | shl(static_cast<Block>(c.block_at(n + j)), j));
                }
                return block;
        }
}

// The len positions of dst from d written a block at a time, lowest first, each block(k, count) giving those from k.
template<class Dst, class F>
constexpr auto write_up(Dst&& dst, std::size_t d, std::size_t len, F block) noexcept
        -> void
{
        using bits_type = std::remove_cvref_t<Dst>;
        for_each_chunk<bits_type::bits_per_block>(d, len, [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, block(k, count), partial_block_mask<typename bits_type::block_type>(count)); });
}

// The mirror, highest first, so a destination above its source never overwrites what is still to be read.
template<class Dst, class F>
constexpr auto write_down(Dst&& dst, std::size_t d, std::size_t len, F block) noexcept
        -> void
{
        using bits_type = std::remove_cvref_t<Dst>;
        for_each_chunk_down<bits_type::bits_per_block>(d, len, [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, block(k, count), partial_block_mask<typename bits_type::block_type>(count)); });
}

// The len bools of src from position s, as copy writes them to dst from position d: lowest first, or Backward highest.
template<bool Backward = false, class Dst, class Src>
constexpr auto copy_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len) noexcept
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        auto const read  = [&](std::size_t k, std::size_t count) -> block_type { return read_block<block_type>(src, s + k, count); };
        if constexpr (std::same_as<block_type, typename Src::block_type> and requires { dst.blocks(); src.blocks(); }) {
                constexpr auto digits = std::remove_cvref_t<Dst>::bits_per_block;
                auto const write      = [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, read(k, count), partial_block_mask<block_type>(count)); };
                // The head brings dst to a block boundary, so each whole block of dst is written as stored.
                auto const head  = min_count(len, (digits - (d % digits)) % digits);
                auto const shift = (s + head) % digits;
                // Ending where both storages do, the last block's clear unused bits let it move as stored.
                auto const to_ends = shift == 0UZ and (len - head) % digits != 0UZ and d + len == dst.size() and s + len == src.size();
                auto const whole   = ((len - head) / digits) + (to_ends ? 1UZ : 0UZ);
                auto const tail    = to_ends ? len : head + (whole * digits);
                if constexpr (Backward) {
                        if (tail < len) {
                                write(tail, len - tail);
                        }
                } else if (head != 0UZ) {
                        write(0UZ, head);
                }
                if (whole != 0UZ) {
                        auto const to       = dst.blocks().subspan((d + head) / digits, whole);
                        auto const extra    = static_cast<std::size_t>(shift != 0UZ);
                        auto const from     = src.blocks().subspan((s + head) / digits, whole + extra);
                        auto const up       = digits - shift;
                        auto const overlaps = [&] -> bool {
                                if consteval {
                                        return true;
                                } else {
                                        auto const before = std::less<>();
                                        return before(to.data(), from.data() + from.size()) and before(from.data(), to.data() + to.size());
                                }
                        };
                        // Blocks a word or less apart move in one loop whose offsets are constants, so it vectorizes.
                        auto const near = [&] -> bool {
                                if consteval {
                                        return false;
                                } else {
                                        auto const blocks = to.data();
                                        auto const delta  = blocks - from.data();
                                        auto const joined = [&](block_type const* at, std::size_t k) -> block_type { return static_cast<block_type>(shr(at[k], shift) | shl(at[k + 1UZ], up)); };
                                        if (delta == 0 and shift != 0UZ) {
                                                for (auto const k : std::views::iota(0UZ, whole)) {
                                                        blocks[k] = joined(blocks, k);
                                                }
                                        } else if (delta == -1 and shift == 0UZ) {
                                                std::ranges::copy(from.first(whole), blocks);
                                        } else if (delta == -1) {
                                                auto const above = blocks + 1;
                                                for (auto const k : std::views::iota(0UZ, whole)) {
                                                        blocks[k] = joined(above, k);
                                                }
                                        } else if (delta == 1 and shift == 0UZ) {
                                                std::ranges::copy_backward(from.first(whole), blocks + whole);
                                        } else if (delta == 1) {
                                                // Ascending, with the block below carried over before it is written.
                                                auto below = from[0UZ];
                                                for (auto const k : std::views::iota(0UZ, whole)) {
                                                        auto const here = blocks[k];
                                                        blocks[k]       = static_cast<block_type>(shr(below, shift) | shl(here, up));
                                                        below           = here;
                                                }
                                        } else {
                                                return delta == 0;
                                        }
                                        return true;
                                }
                        };
                        if (not overlaps()) {
                                // Apart, either order writes the same blocks; compilers vectorize the ascending one.
                                if (shift == 0UZ) {
                                        std::ranges::copy(from, to.begin());
                                } else {
                                        for (auto const k : std::views::iota(0UZ, whole)) {
                                                to[k] = static_cast<block_type>(shr(from[k], shift) | shl(from[k + 1UZ], up));
                                        }
                                }
                        } else if (not near()) {
                                // Overlapping blocks pass through a chunk, read whole before any of it is written over.
                                constexpr auto chunk = 64UZ;
                                auto read_ahead      = std::array<block_type, chunk + 1UZ>();
                                auto const move      = [&](std::size_t k, std::size_t count) -> void {
                                        for (auto const g : std::views::iota(0UZ, count + extra)) {
                                                read_ahead[g] = from[k + g];
                                        }
                                        if (shift == 0UZ) {
                                                for (auto const g : std::views::iota(0UZ, count)) {
                                                        to[k + g] = read_ahead[g];
                                                }
                                        } else {
                                                for (auto const g : std::views::iota(0UZ, count)) {
                                                        to[k + g] = static_cast<block_type>(shr(read_ahead[g], shift) | shl(read_ahead[g + 1UZ], up));
                                                }
                                        }
                                };
                                if constexpr (Backward) {
                                        auto k = whole;
                                        for (; chunk <= k; k -= chunk) {
                                                move(k - chunk, chunk);
                                        }
                                        if (k != 0UZ) {
                                                move(0UZ, k);
                                        }
                                } else {
                                        auto k = 0UZ;
                                        for (; k + chunk <= whole; k += chunk) {
                                                move(k, chunk);
                                        }
                                        if (k < whole) {
                                                move(k, whole - k);
                                        }
                                }
                        }
                }
                if constexpr (Backward) {
                        if (head != 0UZ) {
                                write(0UZ, head);
                        }
                } else if (tail < len) {
                        write(tail, len - tail);
                }
        } else if constexpr (Backward) {
                write_down(dst, d, len, read);
        } else {
                write_up(dst, d, len, read);
        }
}

// The len bools of src from position s, last first, written to dst from position d.
template<class Dst, class Src>
constexpr auto reverse_copy_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len) noexcept
        -> void
{
        using bits_type       = std::remove_cvref_t<Dst>;
        using block_type      = bits_type::block_type;
        constexpr auto digits = bits_type::bits_per_block;
        // The count read from below the reversed position k land at the top, and come down to the bottom.
        auto const reversed_from = [&](std::size_t k, std::size_t count) -> block_type { return shr(bits_type::reversed(read_block<block_type>(src, s + len - k - count, count)), digits - count); };
        if constexpr (std::same_as<block_type, typename Src::block_type> and requires { dst.blocks(); src.blocks(); }) {
                auto const write = [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, reversed_from(k, count), partial_block_mask<block_type>(count)); };
                // The head brings dst to a block boundary, so each whole block of dst is one block of src reversed.
                auto const head  = min_count(len, (digits - (d % digits)) % digits);
                auto const whole = (len - head) / digits;
                auto const tail  = head + (whole * digits);
                if (head != 0UZ) {
                        write(0UZ, head);
                }
                if (whole != 0UZ) {
                        auto const low   = s + (len - tail);
                        auto const shift = low % digits;
                        auto const up    = digits - shift;
                        auto const to    = dst.blocks().subspan((d + head) / digits, whole);
                        auto const from  = src.blocks().subspan(low / digits, whole + static_cast<std::size_t>(shift != 0UZ));
                        if (shift == 0UZ) {
                                for (auto const k : std::views::iota(0UZ, whole)) {
                                        to[k] = bits_type::reversed(from[whole - 1UZ - k]);
                                }
                        } else {
                                for (auto const k : std::views::iota(0UZ, whole)) {
                                        auto const j = whole - 1UZ - k;
                                        to[k]        = bits_type::reversed(static_cast<block_type>(shr(from[j], shift) | shl(from[j + 1UZ], up)));
                                }
                        }
                }
                if (tail < len) {
                        write(tail, len - tail);
                }
        } else {
                write_up(dst, d, len, reversed_from);
        }
}

// The len bools of c from position s reversed in place: a block from each end traded, then what remains in the middle.
template<class Bits>
constexpr auto reverse_bools(Bits&& c, std::size_t s, std::size_t len) noexcept
        -> void
{
        using bits_type        = std::remove_cvref_t<Bits>;
        using block_type       = bits_type::block_type;
        constexpr auto digits  = bits_type::bits_per_block;
        auto const reversed_at = [&](std::size_t n, std::size_t count) -> block_type { return shr(bits_type::reversed(read_block<block_type>(c, n, count)), digits - count); };
        if constexpr (requires { c.blocks(); }) {
                if (len > 2UZ * digits) {
                        // Every block the window touches reversed whole, then the shifted window copied into place.
                        auto const blocks    = c.blocks();
                        auto const first     = s / digits;
                        auto const last      = ((s + len - 1UZ) / digits) + 1UZ;
                        auto const low_kept  = blocks[first];
                        auto const high_kept = blocks[last - 1UZ];
                        auto const span      = last - first;
                        auto const touched   = blocks.subspan(first, span);
                        std::ranges::reverse(touched);
                        std::ranges::transform(touched, touched.begin(), [](block_type block) -> block_type { return bits_type::reversed(block); });
                        auto const from = ((first + last) * digits) - s - len;
                        if (from < s) {
                                copy_bools<true>(c, s, c, from, len);
                        } else if (s < from) {
                                copy_bools(c, s, c, from, len);
                        }
                        // The positions either side of the window, which the whole-block pass moved, put back.
                        auto const below = partial_block_mask<block_type>(s % digits);
                        blocks[first]    = static_cast<block_type>(static_cast<block_type>(blocks[first] & static_cast<block_type>(~below)) | static_cast<block_type>(low_kept & below));
                        if (auto const top = (s + len) % digits; top != 0UZ) {
                                auto const kept    = partial_block_mask<block_type>(top);
                                blocks[last - 1UZ] = static_cast<block_type>(static_cast<block_type>(blocks[last - 1UZ] & kept) | static_cast<block_type>(high_kept & static_cast<block_type>(~kept)));
                        }
                        return;
                }
        }
        auto lo = s;
        auto hi = s + len;
        while (hi - lo > digits) {
                // Half of what remains at most, so the two ends traded never overlap.
                auto const count = min_count(digits, (hi - lo) / 2UZ);
                auto const low   = reversed_at(lo, count);
                auto const high  = reversed_at(hi - count, count);
                c.block_at(lo, high, partial_block_mask<block_type>(count));
                c.block_at(hi - count, low, partial_block_mask<block_type>(count));
                lo += count;
                hi -= count;
        }
        if (lo < hi) {
                c.block_at(lo, reversed_at(lo, hi - lo), partial_block_mask<block_type>(hi - lo));
        }
}

// The len bools of x from position i and of y from position j traded, a block of the narrower at a time.
template<class X, class Y>
constexpr auto swap_bools(X&& x, std::size_t i, Y&& y, std::size_t j, std::size_t len) noexcept
        -> void
{
        using x_block         = std::remove_cvref_t<X>::block_type;
        using y_block         = std::remove_cvref_t<Y>::block_type;
        constexpr auto step   = min_count(std::remove_cvref_t<X>::bits_per_block, std::remove_cvref_t<Y>::bits_per_block);
        auto const swap_chunk = [&](std::size_t k, std::size_t count) -> void {
                auto const from_x = read_block<y_block>(x, i + k, count);
                x.block_at(i + k, read_block<x_block>(y, j + k, count), partial_block_mask<x_block>(count));
                y.block_at(j + k, from_x, partial_block_mask<y_block>(count));
        };
        if constexpr (std::same_as<x_block, y_block> and requires { x.blocks(); y.blocks(); }) {
                // The head brings x to a block boundary, so each whole block of x trades as stored.
                auto const head  = min_count(len, (step - (i % step)) % step);
                auto const whole = (len - head) / step;
                auto const tail  = head + (whole * step);
                auto const shift = (j + head) % step;
                if (head != 0UZ) {
                        swap_chunk(0UZ, head);
                }
                auto const xs = x.blocks().subspan((i + head) / step, whole);
                if (shift == 0UZ) {
                        // The iterator form, which libstdc++ vectorizes and its ranges form does not.
                        std::swap_ranges(xs.begin(), xs.end(), y.blocks().subspan((j + head) / step, whole).begin());
                } else if (whole != 0UZ) {
                        // Each block of y that two of x straddle is written once, from those two and the bits it keeps.
                        auto const ys    = y.blocks().subspan((j + head) / step, whole + 1UZ);
                        auto const below = partial_block_mask<x_block>(shift);
                        auto const up    = step - shift;
                        auto const last  = static_cast<x_block>(ys[whole] & static_cast<x_block>(~below));
                        // A made-up block of x before the first, whose bits shifted down are the low bits y keeps.
                        auto previous = shl(static_cast<x_block>(ys[0] & below), up);
                        // x's blocks set aside a chunk at a time, then x written from y and y from what was set aside.
                        constexpr auto chunk = 64UZ;
                        auto set_aside       = std::array<x_block, chunk + 1UZ>();
                        auto k               = 0UZ;
                        for (; k + chunk <= whole; k += chunk) {
                                set_aside[0] = previous;
                                for (auto const g : std::views::iota(0UZ, chunk)) {
                                        set_aside[g + 1UZ] = xs[k + g];
                                }
                                for (auto const g : std::views::iota(0UZ, chunk)) {
                                        xs[k + g] = static_cast<x_block>(shr(ys[k + g], shift) | shl(ys[k + g + 1UZ], up));
                                }
                                for (auto const g : std::views::iota(0UZ, chunk)) {
                                        ys[k + g] = static_cast<x_block>(shr(set_aside[g], up) | shl(set_aside[g + 1UZ], shift));
                                }
                                previous = set_aside[chunk];
                        }
                        for (; k < whole; ++k) {
                                auto const from_x = xs[k];
                                xs[k]             = static_cast<x_block>(shr(ys[k], shift) | shl(ys[k + 1UZ], up));
                                ys[k]             = static_cast<x_block>(shr(previous, up) | shl(from_x, shift));
                                previous          = from_x;
                        }
                        ys[whole] = static_cast<x_block>(last | shr(previous, up));
                }
                if (tail < len) {
                        swap_chunk(tail, len - tail);
                }
        } else {
                for_each_chunk<step>(i, len, swap_chunk);
        }
}

// The len bools of c from position s rotated so that the one at s + n comes first, without reversing a block.
template<class Bits>
constexpr auto rotate_bools(Bits&& c, std::size_t s, std::size_t n, std::size_t len) noexcept
        -> void
{
        using block_type      = std::remove_cvref_t<Bits>::block_type;
        constexpr auto digits = std::remove_cvref_t<Bits>::bits_per_block;
        auto first            = s;
        auto middle           = s + n;
        auto last             = s + len;
        while (first < middle and middle < last) {
                auto const left  = middle - first;
                auto const right = last - middle;
                if (left <= digits) {
                        // The left side waits in a register while the right side moves down over it.
                        auto const saved = read_block<block_type>(c, first, left);
                        copy_bools(c, first, c, middle, right);
                        c.block_at(last - left, saved, partial_block_mask<block_type>(left));
                        return;
                }
                if (right <= digits) {
                        // The right side waits in a register while the left side moves up over it.
                        auto const saved = read_block<block_type>(c, middle, right);
                        copy_bools<true>(c, first + right, c, first, left);
                        c.block_at(first, saved, partial_block_mask<block_type>(right));
                        return;
                }
                // Gries and Mills: the shorter side swaps into its place, and what remains is a smaller rotate.
                if (left <= right) {
                        swap_bools(c, first, c, middle, left);
                        first = middle;
                        middle += left;
                } else {
                        swap_bools(c, middle - right, c, middle, right);
                        last = middle;
                        middle -= right;
                }
        }
}

// A function of one bool as a block expression: asked of false and of true, it is a constant, the identity or not.
template<class Block, class F>
[[nodiscard]] constexpr auto unary_table(F& f)
        -> auto
{
        auto const at = [&](bool x) -> Block { return static_cast<bool>(f(x)) ? static_cast<Block>(~Block{}) : Block{}; };
        return [if_false = at(false), if_true = at(true)](Block x) noexcept -> Block {
                return static_cast<Block>(static_cast<Block>(x & if_true) | static_cast<Block>(static_cast<Block>(~x) & if_false));
        };
}

// The len bools of src from position s, each through f, written to dst from position d a block at a time.
template<class Dst, class Src, class F>
constexpr auto transform_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len, F& f)
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        auto const op    = unary_table<block_type>(f);
        write_up(dst, d, len, [&](std::size_t k, std::size_t count) -> block_type { return op(read_block<block_type>(src, s + k, count)); });
}

// A function of two bools as a block expression: its truth table, asked once at each of the four pairs.
template<class Block, class F>
[[nodiscard]] constexpr auto binary_table(F& f)
        -> auto
{
        auto const at = [&](bool x, bool y) -> Block { return static_cast<bool>(f(x, y)) ? static_cast<Block>(~Block{}) : Block{}; };
        return [t00 = at(false, false), t01 = at(false, true), t10 = at(true, false), t11 = at(true, true)](Block x, Block y) noexcept -> Block {
                auto const nx      = static_cast<Block>(~x);
                auto const ny      = static_cast<Block>(~y);
                auto const both    = static_cast<Block>(static_cast<Block>(x & y) & t11);
                auto const x_only  = static_cast<Block>(static_cast<Block>(x & ny) & t10);
                auto const y_only  = static_cast<Block>(static_cast<Block>(nx & y) & t01);
                auto const neither = static_cast<Block>(static_cast<Block>(nx & ny) & t00);
                return static_cast<Block>(static_cast<Block>(both | x_only) | static_cast<Block>(y_only | neither));
        };
}

// A function std::ranges::transform could write into a sequence of bools: called with bools, answering a bool.
template<class F, class... Args>
concept bool_function = std::invocable<F&, Args...> and std::convertible_to<std::invoke_result_t<F&, Args...>, bool>;

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_BLIT_HPP
