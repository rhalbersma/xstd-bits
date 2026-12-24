//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_WALK_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_WALK_HPP

#include <xstd/bits/detail/block_chunks.hpp>        // for_each_chunk, for_each_chunk_down
#include <xstd/bits/detail/key_order.hpp>           // descends
#include <xstd/bits/detail/ownership.hpp>           // reads_keys, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>    // first_position
#include <xstd/bits/detail/shift.hpp>               // shr
#include <xstd/bits/detail/walk_block.hpp>          // drop_highest
#include <xstd/ints/bit/bit_reset_lowest_one.hpp>   // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/countl_zero.hpp>     // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_zero.hpp>     // ranges::countr_zero
#include <xstd/misc/concepts/specialization_of.hpp> // specialization_of
#include <cstddef>                                  // size_t
#include <ranges>                                   // iota, ref_view, reverse_view, size
#include <type_traits>                              // remove_cvref_t
#include <utility>                                  // declval

namespace xstd::bits::detail {

// A prvalue from a named parameter: MSVC 17 has no auto(x), which is [P0849R8]'s spelling of this.
template<class T>
[[nodiscard]] constexpr auto decay_copy(T value) noexcept
        -> T
{
        return value;
}

// A set's keys, lowest position first: one call to f, so an unrolled loop over the blocks inlines it once.
template<class Key, class KeyMapping, class Bits, class F>
constexpr auto walk_keys_up(Bits const& c, F& f)
        -> void
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        auto const blocks     = c.num_blocks();
        auto index            = 0UZ;
        auto block            = blocks == 0UZ ? block_type{} : c[index];
        while (true) {
                while (block == block_type{}) {
                        if (++index >= blocks) {
                                return;
                        }
                        block = c[index];
                }
                f(decay_copy<Key>(KeyMapping::from_index((digits * index) + xstd::ranges::countr_zero(block))));
                block = xstd::bit_reset_lowest_one(block);
        }
}

// The mirror, highest position first.
template<class Key, class KeyMapping, class Bits, class F>
constexpr auto walk_keys_down(Bits const& c, F& f)
        -> void
{
        using block_type        = Bits::block_type;
        constexpr auto digits   = Bits::bits_per_block;
        constexpr auto left_bit = digits - 1UZ;
        auto const blocks       = c.num_blocks();
        auto index              = blocks - 1UZ;
        auto block              = blocks == 0UZ ? block_type{} : c[index];
        while (true) {
                while (block == block_type{}) {
                        if (--index >= blocks) {
                                return;
                        }
                        block = c[index];
                }
                f(decay_copy<Key>(KeyMapping::from_index((digits * index) + left_bit - xstd::ranges::countl_zero(block))));
                block = drop_highest(block);
        }
}

// A sequence's len bools from position n, a block at a time: the reload is the inner loop's exit test.
template<class Bits, class F>
constexpr auto walk_bools_up(Bits const& c, std::size_t n, std::size_t len, F& f)
        -> void
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        for_each_chunk<digits>(n, len, [&](std::size_t k, std::size_t count) -> void {
                auto const block = c.block_at(n + k);
                auto const visit = [&](std::size_t i) -> void { f(decay_copy((shr(block, i) & block_type{1}) != block_type{})); };
                // A whole block's loop has a constant trip count, which Clang unrolls and vectorizes.
                if (count == digits) {
                        for (auto const i : std::views::iota(0UZ, digits)) {
                                visit(i);
                        }
                } else {
                        for (auto const i : std::views::iota(0UZ, count)) {
                                visit(i);
                        }
                }
        });
}

// The mirror, the last bool first, its block's bits from the top.
template<class Bits, class F>
constexpr auto walk_bools_down(Bits const& c, std::size_t n, std::size_t len, F& f)
        -> void
{
        using block_type      = Bits::block_type;
        constexpr auto digits = Bits::bits_per_block;
        for_each_chunk_down<digits>(n, len, [&](std::size_t k, std::size_t count) -> void {
                auto const block = c.block_at(n + k);
                auto const visit = [&](std::size_t i) -> void { f(decay_copy((shr(block, i) & block_type{1}) != block_type{})); };
                if (count == digits) {
                        for (auto i = digits - 1UZ; i < digits; --i) {
                                visit(i);
                        }
                } else {
                        for (auto i = count - 1UZ; i < count; --i) {
                                visit(i);
                        }
                }
        });
}

// Every element of r handed to f by value, in the order r iterates or, Reverse, against it.
template<bool Reverse, class R, class F>
constexpr auto walk(R const& r, F& f)
        -> void
{
        auto const& c   = storage_access::bits(r);
        using bits_type = std::remove_cvref_t<decltype(c)>;
        if constexpr (bits_type::has_zero_capacity or bits_type::extent == 0UZ) {
                return;
        } else if constexpr (reads_keys<R>) {
                using key_type     = std::remove_cvref_t<R>::key_type;
                using mapping_type = std::remove_cvref_t<R>::key_mapping_type;
                if constexpr (Reverse != descends<R>) {
                        walk_keys_down<key_type, mapping_type>(c, f);
                } else {
                        walk_keys_up<key_type, mapping_type>(c, f);
                }
        } else if constexpr (Reverse) {
                walk_bools_down(c, first_position(r), std::ranges::size(r), f);
        } else {
                walk_bools_up(c, first_position(r), std::ranges::size(r), f);
        }
}

// The same walk over a non-empty r with the first element it meets left out.
template<bool Reverse, class R, class F>
constexpr auto walk_after_first(R const& r, F& f)
        -> void
{
        using bits_type = std::remove_cvref_t<decltype(storage_access::bits(r))>;
        if constexpr (reads_keys<R>) {
                auto is_first = true;
                auto g        = [&](auto x) -> void {
                        if (is_first) {
                                is_first = false;
                        } else {
                                f(x);
                        }
                };
                walk<Reverse>(r, g);
        } else if constexpr (bits_type::has_zero_capacity or bits_type::extent == 0UZ) {
                // A storage with no bits has no non-empty sequence, so nothing reaches this.
        } else if constexpr (Reverse) {
                walk_bools_down(storage_access::bits(r), first_position(r), std::ranges::size(r) - 1UZ, f);
        } else {
                walk_bools_up(storage_access::bits(r), first_position(r) + 1UZ, std::ranges::size(r) - 1UZ, f);
        }
}

// What std::views::reverse was applied to, where that is a view of ours: the view itself.
template<class V>
struct reversed_base
{
        using type = V;

        [[nodiscard]] static constexpr auto get(std::ranges::reverse_view<V> const& r) noexcept
                -> V
        {
                return r.base();
        }
};

// Or a container of ours, which std::views::reverse holds through a ref_view.
template<class S>
struct reversed_base<std::ranges::ref_view<S>>
{
        using type = S&;

        [[nodiscard]] static constexpr auto get(std::ranges::reverse_view<std::ranges::ref_view<S>> const& r) noexcept
                -> S&
        {
                return r.base().base();
        }
};

template<class R>
using reversed_base_t = reversed_base<decltype(std::declval<std::remove_cvref_t<R> const&>().base())>;

// A std::views::reverse over one of ours, held by reference or as a view, which a walk takes against its order.
template<class R>
concept reversed_reading = xstd::specialization_of<std::remove_cvref_t<R>, std::ranges::reverse_view> and (reads_keys<typename reversed_base_t<R>::type> or reads_bools<typename reversed_base_t<R>::type>);

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_WALK_HPP
