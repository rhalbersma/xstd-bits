//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_KEY_WINDOW_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_KEY_WINDOW_HPP

#include <xstd/bits/bit_algorithm/detail/walk.hpp> // decay_copy
#include <xstd/bits/detail/iterator_concepts.hpp>  // key_iterator
#include <xstd/bits/detail/key_order.hpp>          // descends, same_keys
#include <xstd/bits/detail/ownership.hpp>          // storage_access
#include <xstd/bits/detail/shift.hpp>              // partial_block_mask
#include <xstd/bits/detail/storage_compare.hpp>    // word_at, word_digits
#include <xstd/bits/detail/walk_block.hpp>         // drop_highest
#include <xstd/ints/bit/bit_reset_lowest_one.hpp>  // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/countl_zero.hpp>    // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_zero.hpp>    // ranges::countr_zero
#include <algorithm>                               // max, min
#include <compare>                                 // strong_ordering
#include <concepts>                                // same_as
#include <cstddef>                                 // size_t
#include <cstdint>                                 // uint64_t
#include <iterator>                                // iter_reference_t
#include <optional>                                // nullopt, optional

namespace xstd::bits::detail {

// The end of a range of our set iterators: one of them itself, so the positions the range spans are known.
template<class S, class I>
concept key_sentinel_for = key_iterator<I> and std::same_as<S, I>;

// The set reading an iterator steps over, which names its keys, their mapping and their order.
template<key_iterator I>
using key_adaptor_t = std::iter_reference_t<I>::adaptor_type;

// Two iterators whose sets' keys mean the same positions in the same order, whatever storage holds them.
template<class I1, class I2>
concept same_key_iterators = key_iterator<I1> and key_iterator<I2> and same_keys<key_adaptor_t<I1>, key_adaptor_t<I2>>;

// The positions [lo, hi) whose set bits are the keys of a range, in either order of iteration.
struct key_bounds
{
        std::size_t lo;
        std::size_t hi;
};

// The positions between two iterators into one set: descending, first is the highest and last the one below the lowest.
template<key_iterator I>
[[nodiscard]] constexpr auto bounds_of(I const& first, I const& last) noexcept
        -> key_bounds
{
        if (first == last) {
                return {.lo = 0UZ, .hi = 0UZ};
        }
        auto const first_pos = storage_access::position(first);
        auto const last_pos  = storage_access::position(last);
        if constexpr (descends<key_adaptor_t<I>>) {
                return {.lo = last_pos == storage_access::iterated_bits(first).size() ? 0UZ : last_pos + 1UZ, .hi = first_pos + 1UZ};
        } else {
                return {.lo = first_pos, .hi = last_pos};
        }
}

// Every position of a storage, the bounds of a whole set.
template<class Bits>
[[nodiscard]] constexpr auto bounds_of(Bits const& c) noexcept
        -> key_bounds
{
        return {.lo = 0UZ, .hi = c.size()};
}

// The positions [k, k + 64) of c that lie within b, as one word.
template<class Bits>
[[nodiscard]] constexpr auto window_word(Bits const& c, std::size_t k, key_bounds b) noexcept
        -> std::uint64_t
{
        if (b.hi <= k or k + word_digits <= b.lo) {
                return 0U;
        }
        auto const word = word_at(c, k, b.hi);
        return b.lo <= k ? word : static_cast<std::uint64_t>(word & ~partial_block_mask<std::uint64_t>(b.lo - k));
}

// The positions two bounds span between them, from the first word either can hold a key in.
[[nodiscard]] constexpr auto joined(key_bounds b1, key_bounds b2) noexcept
        -> key_bounds
{
        if (b1.hi <= b1.lo) {
                return b2;
        }
        if (b2.hi <= b2.lo) {
                return b1;
        }
        return {.lo = std::ranges::min(b1.lo, b2.lo), .hi = std::ranges::max(b1.hi, b2.hi)};
}

// The first position within b, in the order Descending names, that stop accepts, a word at a time.
template<bool Descending, class Word, class Stop>
[[nodiscard]] constexpr auto find_position(key_bounds b, Word word, Stop& stop)
        -> std::optional<std::size_t>
{
        if (b.hi <= b.lo) {
                return std::nullopt;
        }
        constexpr auto left_bit = word_digits - 1UZ;
        auto const first_word   = b.lo / word_digits * word_digits;
        if constexpr (Descending) {
                auto const words = (b.hi - first_word + left_bit) / word_digits;
                for (auto j = words - 1UZ; j < words; --j) {
                        auto const k = first_word + (j * word_digits);
                        for (auto w = word(k); w != 0U; w = drop_highest(w)) {
                                if (auto const p = k + left_bit - xstd::ranges::countl_zero(w); stop(p)) {
                                        return p;
                                }
                        }
                }
        } else {
                for (auto k = first_word; k < b.hi; k += word_digits) {
                        for (auto w = word(k); w != 0U; w = xstd::bit_reset_lowest_one(w)) {
                                if (auto const p = k + xstd::ranges::countr_zero(w); stop(p)) {
                                        return p;
                                }
                        }
                }
        }
        return std::nullopt;
}

// Whether any word within b answers test, which takes the two storages' words at the same positions.
template<class X, class Y, class Test>
[[nodiscard]] constexpr auto any_word(X const& x, key_bounds bx, Y const& y, key_bounds by, Test test) noexcept
        -> bool
{
        auto const b = joined(bx, by);
        for (auto k = b.lo / word_digits * word_digits; k < b.hi; k += word_digits) {
                if (test(window_word(x, k, bx), window_word(y, k, by))) {
                        return true;
                }
        }
        return false;
}

// Whether c holds a key within b above p, where p may lie anywhere.
template<class Bits>
[[nodiscard]] constexpr auto holds_above(Bits const& c, key_bounds b, std::size_t p) noexcept
        -> bool
{
        auto const from = std::ranges::max(p + 1UZ, b.lo);
        return from < b.hi and c.any(from, b.hi - from);
}

// std::set's order over two ranges of keys: the first difference in iteration order decides.
template<bool Descending, class X, class Y>
[[nodiscard]] constexpr auto three_way_windows(X const& x, key_bounds bx, Y const& y, key_bounds by) noexcept
        -> std::strong_ordering
{
        auto const differs = [&](std::size_t k) -> std::uint64_t { return window_word(x, k, bx) ^ window_word(y, k, by); };
        auto first         = [](std::size_t) -> bool { return true; };
        auto const p       = find_position<Descending>(joined(bx, by), differs, first);
        if (not p) {
                return std::strong_ordering::equal;
        }
        auto const in_x = bx.lo <= *p and *p < bx.hi and x.any(*p, 1UZ);
        if constexpr (Descending) {
                // The higher key comes first, and a range that ends there is the shorter: either way, holding it is more.
                return in_x ? std::strong_ordering::greater : std::strong_ordering::less;
        } else {
                // The lower key wins, unless its range ends there and the other goes on.
                if (in_x) {
                        return holds_above(y, by, *p) ? std::strong_ordering::less : std::strong_ordering::greater;
                }
                return holds_above(x, bx, *p) ? std::strong_ordering::greater : std::strong_ordering::less;
        }
}

// The keys op keeps of two ranges, written to out in the order of iteration: a word at a time, then a key per set bit.
template<bool Descending, class Key, class KeyMapping, class X, class Y, class Op, class O>
constexpr auto write_keys(X const& x, key_bounds bx, Y const& y, key_bounds by, Op op, O out)
        -> O
{
        auto const kept = [&](std::size_t k) -> std::uint64_t { return op(window_word(x, k, bx), window_word(y, k, by)); };
        auto write      = [&](std::size_t p) -> bool {
                *out = decay_copy<Key>(KeyMapping::from_index(p));
                ++out;
                return false;
        };
        [[maybe_unused]] auto const none = find_position<Descending>(joined(bx, by), kept, write);
        return out;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_KEY_WINDOW_HPP
