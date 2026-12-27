//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_BLIT_HPP
#define XSTD_BITS_DETAIL_BLIT_HPP

#include <xstd/bits/detail/bit_block_container.hpp> // bit_block_container
#include <xstd/bits/detail/block_chunks.hpp>        // for_each_chunk, for_each_chunk_down, min_count
#include <xstd/bits/detail/num_blocks.hpp>          // holds_width
#include <xstd/bits/detail/shift.hpp>               // partial_block_mask, shl, shr
#include <xstd/bits/detail/side_by_side_blocks.hpp> // side_by_side_blocks
#include <xstd/ints/bit/ranges/bit_reverse.hpp>     // ranges::bit_reverse
#include <xstd/ints/limits.hpp>                     // numeric_limits
#include <algorithm>                                // ranges::copy, ranges::copy_backward, ranges::for_each, swap_ranges, transform
#include <array>                                    // array
#include <concepts>                                 // convertible_to, invocable, same_as
#include <cstddef>                                  // ptrdiff_t, size_t
#include <functional>                               // less
#include <iterator>                                 // make_reverse_iterator, reverse_iterator, ssize
#include <ranges>                                   // views::iota
#include <span>                                     // span
#include <type_traits>                              // invoke_result_t, remove_cvref_t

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

// At most a block of dst from d, as one block(0, len): what the kernels inline, leaving a longer window to a call.
template<class Dst, class F>
constexpr auto write_short(Dst&& dst, std::size_t d, std::size_t len, F block) noexcept
        -> void
{
        if (len != 0UZ) {
                dst.block_at(d, block(0UZ, len), partial_block_mask<typename std::remove_cvref_t<Dst>::block_type>(len));
        }
}

// At most a block of c from s, read once and written back as update of its len bools.
template<class Bits, class F>
constexpr auto update_short(Bits&& c, std::size_t s, std::size_t len, F update) noexcept
        -> void
{
        using block_type = std::remove_cvref_t<Bits>::block_type;
        write_short(c, s, len, [&](std::size_t, std::size_t count) -> block_type { return update(static_cast<block_type>(read_block<block_type>(c, s, count) & partial_block_mask<block_type>(count))); });
}

// More than a block of dst from d: a head and a tail from block(k, count), and between them middle(head, whole blocks).
template<class Dst, class F, class Middle>
constexpr auto write_whole(Dst&& dst, std::size_t d, std::size_t len, F const& block, Middle const& middle) noexcept
        -> void
{
        using block_type      = std::remove_cvref_t<Dst>::block_type;
        constexpr auto digits = std::remove_cvref_t<Dst>::bits_per_block;
        auto const write      = [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, block(k, count), partial_block_mask<block_type>(count)); };
        auto const head       = (digits - (d % digits)) % digits;
        auto const whole      = (len - head) / digits;
        auto const tail       = head + (whole * digits);
        if (head != 0UZ) {
                write(0UZ, head);
        }
        if (whole != 0UZ) {
                middle(head, dst.blocks().subspan((d + head) / digits, whole));
        }
        if (tail < len) {
                write(tail, len - tail);
        }
}

// The blocks of to from those of from, each joining two of from where shift, less than a block's width, is not zero.
template<bool Backward, class Block>
constexpr auto copy_blocks(std::span<Block> to, std::span<Block const> from, std::size_t shift) noexcept
        -> void
{
        if (shift == 0UZ) {
                if constexpr (Backward) {
                        std::ranges::copy_backward(from, to.end());
                } else {
                        std::ranges::copy(from, to.begin());
                }
        } else {
                auto const up   = static_cast<std::size_t>(xstd::numeric_limits<Block>::digits) - shift;
                auto const join = [=](Block lo, Block hi) noexcept -> Block { return static_cast<Block>(shr(lo, shift) | shl(hi, up)); };
                // Shared storage is read off to's base, so the compiler sees the distance.
                auto const in = [&] -> Block const* {
                        if consteval {
                                return from.data();
                        } else {
                                auto const before = std::less<>();
                                if (before(to.data(), from.data() + from.size()) and before(from.data(), to.data() + to.size())) {
                                        return to.data() + (from.data() - to.data());
                                }
                                return from.data();
                        }
                }();
                auto const n = std::ssize(to);
                // The iterator form lets libstdc++ count the trips.
                if constexpr (Backward) {
                        using reversed = std::reverse_iterator<Block const*>;
                        std::transform(reversed(in + n), reversed(in), reversed(in + n + 1), std::make_reverse_iterator(to.end()), join);
                } else {
                        std::transform(in, in + n, in + 1, to.begin(), join);
                }
        }
}

// More than a block of bools copied where both store blocks of one type: a head, the whole blocks between, and a tail.
template<bool Backward, class Dst, class Src>
constexpr auto copy_longer(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len) noexcept
        -> void
{
        using block_type      = std::remove_cvref_t<Dst>::block_type;
        constexpr auto digits = std::remove_cvref_t<Dst>::bits_per_block;
        auto const read       = [&](std::size_t k, std::size_t count) -> block_type { return read_block<block_type>(src, s + k, count); };
        auto const write      = [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, read(k, count), partial_block_mask<block_type>(count)); };
        // The head brings dst to a block boundary, so each whole block of dst is written as stored.
        auto const head  = (digits - (d % digits)) % digits;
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
                copy_blocks<Backward, block_type>(dst.blocks().subspan((d + head) / digits, whole), src.blocks().subspan((s + head) / digits, whole + static_cast<std::size_t>(shift != 0UZ)), shift);
        }
        if constexpr (Backward) {
                if (head != 0UZ) {
                        write(0UZ, head);
                }
        } else if (tail < len) {
                write(tail, len - tail);
        }
}

// The len bools of src from position s, as copy writes them to dst from position d: lowest first, or Backward highest.
template<bool Backward = false, class Dst, class Src>
constexpr auto copy_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len) noexcept
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        auto const read  = [&](std::size_t k, std::size_t count) -> block_type { return read_block<block_type>(src, s + k, count); };
        if constexpr (side_by_side_blocks<std::remove_cvref_t<Dst>, Src>) {
                if (std::remove_cvref_t<Dst>::bits_per_block < len) {
                        copy_longer<Backward>(dst, d, src, s, len);
                } else {
                        write_short(dst, d, len, read);
                }
        } else if constexpr (Backward) {
                write_down(dst, d, len, read);
        } else {
                write_up(dst, d, len, read);
        }
}

// More than a block of bools reversed where both store blocks of one type: a head, whole blocks between, and a tail.
template<class Dst, class Src>
constexpr auto reverse_copy_longer(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len) noexcept
        -> void
{
        using bits_type       = std::remove_cvref_t<Dst>;
        using block_type      = bits_type::block_type;
        constexpr auto digits = bits_type::bits_per_block;
        // The count read from below the reversed position k land at the top, and come down to the bottom.
        auto const reversed_from = [&](std::size_t k, std::size_t count) -> block_type { return shr(bits_type::reversed(read_block<block_type>(src, s + len - k - count, count)), digits - count); };
        auto const write         = [&](std::size_t k, std::size_t count) -> void { dst.block_at(d + k, reversed_from(k, count), partial_block_mask<block_type>(count)); };
        // The head brings dst to a block boundary, so each whole block of dst is one block of src reversed.
        auto const head  = (digits - (d % digits)) % digits;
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
                auto const last  = std::make_reverse_iterator(from.begin() + static_cast<std::ptrdiff_t>(whole));
                if (shift == 0UZ) {
                        std::transform(last, from.rend(), to.begin(), [](block_type b) noexcept -> block_type { return bits_type::reversed(b); });
                } else {
                        auto const join = [=](block_type lo, block_type hi) noexcept -> block_type { return bits_type::reversed(static_cast<block_type>(shr(lo, shift) | shl(hi, up))); };
                        std::transform(last, from.rend(), std::make_reverse_iterator(from.end()), to.begin(), join);
                }
        }
        if (tail < len) {
                write(tail, len - tail);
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
        if constexpr (side_by_side_blocks<std::remove_cvref_t<Dst>, Src>) {
                if (digits < len) {
                        reverse_copy_longer(dst, d, src, s, len);
                } else {
                        write_short(dst, d, len, reversed_from);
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
        if (len > 2UZ * digits) {
                // Every block the window touches reversed whole, then the shifted window copied into place.
                auto const blocks    = c.blocks();
                auto const first     = s / digits;
                auto const last      = ((s + len - 1UZ) / digits) + 1UZ;
                auto const low_kept  = blocks[first];
                auto const high_kept = blocks[last - 1UZ];
                auto const span      = last - first;
                auto const touched   = blocks.subspan(first, span);
                xstd::ranges::bit_reverse(touched, touched);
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

// The count bools of x from position i and of y from position j traded, at most a block of the narrower.
template<class X, class Y>
constexpr auto swap_short(X&& x, std::size_t i, Y&& y, std::size_t j, std::size_t count) noexcept
        -> void
{
        using x_block     = std::remove_cvref_t<X>::block_type;
        using y_block     = std::remove_cvref_t<Y>::block_type;
        auto const from_x = read_block<y_block>(x, i, count);
        x.block_at(i, read_block<x_block>(y, j, count), partial_block_mask<x_block>(count));
        y.block_at(j, from_x, partial_block_mask<y_block>(count));
}

// More than a block of bools traded where both store blocks of one type: a head, the whole blocks between, and a tail.
template<class X, class Y>
constexpr auto swap_longer(X&& x, std::size_t i, Y&& y, std::size_t j, std::size_t len) noexcept
        -> void
{
        using x_block       = std::remove_cvref_t<X>::block_type;
        constexpr auto step = std::remove_cvref_t<X>::bits_per_block;
        // The head brings x to a block boundary, so each whole block of x trades as stored.
        auto const head  = (step - (i % step)) % step;
        auto const whole = (len - head) / step;
        auto const tail  = head + (whole * step);
        auto const shift = (j + head) % step;
        if (head != 0UZ) {
                swap_short(x, i, y, j, head);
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
                auto const down      = [=](x_block lo, x_block hi) noexcept -> x_block { return static_cast<x_block>(shr(lo, shift) | shl(hi, up)); };
                auto const lift      = [=](x_block lo, x_block hi) noexcept -> x_block { return static_cast<x_block>(shr(lo, up) | shl(hi, shift)); };
                std::ranges::for_each(std::views::iota(0UZ, (whole + chunk - 1UZ) / chunk), [&](std::size_t c) -> void {
                        auto const k     = c * chunk;
                        auto const count = min_count(chunk, whole - k);
                        auto const kept  = std::span(set_aside).first(count + 1UZ);
                        kept[0]          = previous;
                        std::ranges::copy(xs.subspan(k, count), kept.begin() + 1);
                        std::transform(ys.begin() + static_cast<std::ptrdiff_t>(k), ys.begin() + static_cast<std::ptrdiff_t>(k + count), ys.begin() + static_cast<std::ptrdiff_t>(k + 1UZ), xs.begin() + static_cast<std::ptrdiff_t>(k), down);
                        std::transform(kept.begin(), kept.begin() + static_cast<std::ptrdiff_t>(count), kept.begin() + 1, ys.begin() + static_cast<std::ptrdiff_t>(k), lift);
                        previous = kept[count];
                });
                ys[whole] = static_cast<x_block>(last | shr(previous, up));
        }
        if (tail < len) {
                swap_short(x, i + tail, y, j + tail, len - tail);
        }
}

// The len bools of x from position i and of y from position j traded, a block of the narrower at a time.
template<class X, class Y>
constexpr auto swap_bools(X&& x, std::size_t i, Y&& y, std::size_t j, std::size_t len) noexcept
        -> void
{
        constexpr auto step = min_count(std::remove_cvref_t<X>::bits_per_block, std::remove_cvref_t<Y>::bits_per_block);
        if constexpr (side_by_side_blocks<std::remove_cvref_t<X>, std::remove_cvref_t<Y>>) {
                if (step < len) {
                        swap_longer(x, i, y, j, len);
                } else if (len != 0UZ) {
                        swap_short(x, i, y, j, len);
                }
        } else {
                for_each_chunk<step>(i, len, [&](std::size_t k, std::size_t count) -> void { swap_short(x, i + k, y, j + k, count); });
        }
}

// The len bools of c from position s rotated so that the one at s + n comes first, as Hinnant rotates vector<bool>.
template<class Bits>
constexpr auto rotate_bools(Bits&& c, std::size_t s, std::size_t n, std::size_t len) noexcept
        -> void
{
        using bits_type       = std::remove_cvref_t<Bits>;
        using block_type      = bits_type::block_type;
        constexpr auto digits = bits_type::bits_per_block;
        // Within one block's width the turn is two shifts, as std::rotr turns an unsigned integer.
        if (0UZ < n and n < len and len <= digits) {
                auto const mask  = partial_block_mask<block_type>(len);
                auto const bools = static_cast<block_type>(read_block<block_type>(c, s, len) & mask);
                c.block_at(s, static_cast<block_type>(shr(bools, n) | shl(bools, len - n)), mask);
                return;
        }
        // Hinnant's buffer at 64 blocks, not his 4: a shorter side that fits moves in one copy, not swap by swap.
        constexpr auto blocks   = 64UZ;
        constexpr auto capacity = blocks * digits;
        // A block too narrow to tile wider owners holds every sequence of its own, which the two shifts have turned.
        if constexpr (holds_width<block_type, capacity>) {
                using buffer_type = bit_block_container<std::array<block_type, blocks>, capacity>;
                auto first        = s;
                auto middle       = s + n;
                auto const last   = s + len;
                while (first < middle and middle < last) {
                        auto const left  = middle - first;
                        auto const right = last - middle;
                        if (left <= right) {
                                if (left <= capacity) {
                                        // The shorter side waits in the buffer while the longer one moves over it.
                                        auto buffer = buffer_type();
                                        copy_bools(buffer, 0UZ, c, first, left);
                                        copy_bools(c, first, c, middle, right);
                                        copy_bools(c, first + right, buffer, 0UZ, left);
                                        return;
                                }
                                // Gries and Mills: the shorter side swaps into place, and a smaller rotate remains.
                                swap_bools(c, first, c, middle, left);
                                first = middle;
                                middle += left;
                        } else {
                                if (right <= capacity) {
                                        auto buffer = buffer_type();
                                        copy_bools(buffer, 0UZ, c, middle, right);
                                        copy_bools<true>(c, first + right, c, first, left);
                                        copy_bools(c, first, buffer, 0UZ, right);
                                        return;
                                }
                                swap_bools(c, first, c, middle, right);
                                first += right;
                        }
                }
        }
}

// The len bools of c from position s moved n < len positions down, lowest first, and false into the n vacated.
template<class Bits>
constexpr auto shift_down(Bits&& c, std::size_t s, std::size_t len, std::size_t n) noexcept
        -> void
{
        using bits_type  = std::remove_cvref_t<Bits>;
        using block_type = bits_type::block_type;
        // A window over all of its storage takes the storage's own shift.
        if constexpr (requires { c >>= n; }) {
                if (s == 0UZ and len == c.size()) {
                        c >>= n;
                        return;
                }
        }
        if (len <= bits_type::bits_per_block) {
                update_short(c, s, len, [=](block_type block) -> block_type { return shr(block, n); });
        } else {
                copy_bools(c, s, c, s + n, len - n);
                c.set(s + len - n, n, false);
        }
}

// The len bools of c from position s moved n < len positions up, highest first, and false into the n vacated.
template<class Bits>
constexpr auto shift_up(Bits&& c, std::size_t s, std::size_t len, std::size_t n) noexcept
        -> void
{
        using bits_type  = std::remove_cvref_t<Bits>;
        using block_type = bits_type::block_type;
        // A window over all of its storage takes the storage's own shift.
        if constexpr (requires { c <<= n; }) {
                if (s == 0UZ and len == c.size()) {
                        c <<= n;
                        return;
                }
        }
        if (len <= bits_type::bits_per_block) {
                update_short(c, s, len, [=](block_type block) -> block_type { return shl(block, n); });
        } else {
                copy_bools<true>(c, s + n, c, s, len - n);
                c.set(s, n, false);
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

// use given the k-th of src's whole blocks from position p: as stored on a block boundary, else joined from two.
template<class Src, class F>
constexpr auto with_whole_blocks(Src const& src, std::size_t p, F use) noexcept
        -> void
{
        using block_type      = Src::block_type;
        constexpr auto digits = Src::bits_per_block;
        auto const from       = src.blocks().data() + (p / digits);
        auto const shift      = p % digits;
        if (shift == 0UZ) {
                use([=](std::size_t k) noexcept -> block_type { return from[k]; });
        } else {
                auto const up = digits - shift;
                use([=](std::size_t k) noexcept -> block_type { return static_cast<block_type>(shr(from[k], shift) | shl(from[k + 1UZ], up)); });
        }
}

// More than a block of bools of src, each through f, where both store blocks of one type.
template<class Dst, class Src, class F>
constexpr auto transform_longer(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len, F& f)
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        auto const op    = unary_table<block_type>(f);
        auto const block = [&](std::size_t k, std::size_t count) -> block_type { return op(read_block<block_type>(src, s + k, count)); };
        write_whole(dst, d, len, block, [&](std::size_t head, auto to) -> void {
                with_whole_blocks(src, s + head, [&](auto x) -> void {
                        auto const k = std::views::iota(0UZ, to.size());
                        std::transform(k.begin(), k.end(), to.begin(), [&op, x](std::size_t i) -> block_type { return op(x(i)); });
                });
        });
}

// The len bools of src from position s, each through f, written to dst from position d a block at a time.
template<class Dst, class Src, class F>
constexpr auto transform_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len, F& f)
        -> void
{
        using bits_type  = std::remove_cvref_t<Dst>;
        using block_type = bits_type::block_type;
        if constexpr (side_by_side_blocks<bits_type, Src>) {
                if (bits_type::bits_per_block < len) {
                        transform_longer(dst, d, src, s, len, f);
                        return;
                }
        }
        auto const op    = unary_table<block_type>(f);
        auto const block = [&](std::size_t k, std::size_t count) -> block_type { return op(read_block<block_type>(src, s + k, count)); };
        if constexpr (side_by_side_blocks<bits_type, Src>) {
                write_short(dst, d, len, block);
        } else {
                write_up(dst, d, len, block);
        }
}

// More than a block of pairs of bools of x and y, each through f, where all three store blocks of one type.
template<class Dst, class X, class Y, class F>
constexpr auto transform_longer(Dst&& dst, std::size_t d, X const& x, std::size_t i, Y const& y, std::size_t j, std::size_t len, F& f)
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        auto const op    = binary_table<block_type>(f);
        auto const block = [&](std::size_t k, std::size_t count) -> block_type { return op(read_block<block_type>(x, i + k, count), read_block<block_type>(y, j + k, count)); };
        write_whole(dst, d, len, block, [&](std::size_t head, auto to) -> void {
                with_whole_blocks(x, i + head, [&](auto xs) -> void {
                        with_whole_blocks(y, j + head, [&](auto ys) -> void {
                                auto const k = std::views::iota(0UZ, to.size());
                                std::transform(k.begin(), k.end(), to.begin(), [&op, xs, ys](std::size_t n) -> block_type { return op(xs(n), ys(n)); });
                        });
                });
        });
}

// The len bools of x from position i and of y from position j, each pair through f, written to dst from position d.
template<class Dst, class X, class Y, class F>
constexpr auto transform_bools(Dst&& dst, std::size_t d, X const& x, std::size_t i, Y const& y, std::size_t j, std::size_t len, F& f)
        -> void
{
        using bits_type  = std::remove_cvref_t<Dst>;
        using block_type = bits_type::block_type;
        if constexpr (side_by_side_blocks<bits_type, X, Y>) {
                if (bits_type::bits_per_block < len) {
                        transform_longer(dst, d, x, i, y, j, len, f);
                        return;
                }
        }
        auto const op    = binary_table<block_type>(f);
        auto const block = [&](std::size_t k, std::size_t count) -> block_type { return op(read_block<block_type>(x, i + k, count), read_block<block_type>(y, j + k, count)); };
        if constexpr (side_by_side_blocks<bits_type, X, Y>) {
                write_short(dst, d, len, block);
        } else {
                write_up(dst, d, len, block);
        }
}

// A function std::ranges::transform could write into a sequence of bools: called with bools, answering a bool.
template<class F, class... Args>
concept bool_function = std::invocable<F&, Args...> and std::convertible_to<std::invoke_result_t<F&, Args...>, bool>;

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_BLIT_HPP
