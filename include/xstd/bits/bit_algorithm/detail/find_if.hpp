//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_IF_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp> // find_last_value, find_value
#include <xstd/bits/bit_algorithm/detail/walk.hpp> // decay_copy
#include <xstd/bits/detail/key_order.hpp>          // descends
#include <xstd/bits/detail/ownership.hpp>          // reads_keys, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>   // first_position
#include <xstd/bits/detail/walk_block.hpp>         // drop_highest
#include <xstd/ints/bit/bit_reset_lowest_one.hpp>  // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/countl_zero.hpp>    // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_zero.hpp>    // ranges::countr_zero
#include <cstddef>                                 // ptrdiff_t, size_t
#include <functional>                              // invoke
#include <optional>                                // nullopt, optional
#include <ranges>                                  // begin, borrowed_iterator_t, end, iota, size
#include <type_traits>                             // remove_cvref_t

namespace xstd::bits::detail {

// A set's first key, in the order it iterates or, Reverse, against it, that pred accepts: the walk, left at a hit.
template<bool Reverse, class R, class Pred>
[[nodiscard]] constexpr auto find_key_if(R const& r, Pred& pred)
        -> std::optional<typename std::remove_cvref_t<R>::key_type>
{
        using key_type        = std::remove_cvref_t<R>::key_type;
        using mapping_type    = std::remove_cvref_t<R>::key_mapping_type;
        auto const& c         = storage_access::bits(r);
        using bits_type       = std::remove_cvref_t<decltype(c)>;
        using block_type      = bits_type::block_type;
        constexpr auto digits = bits_type::bits_per_block;
        if constexpr (Reverse != descends<R>) {
                auto const blocks = c.num_blocks();
                for (auto index = blocks - 1UZ; index < blocks; --index) {
                        auto block = c[index];
                        while (block != block_type{}) {
                                auto const offset = digits - 1UZ - xstd::ranges::countl_zero(block);
                                auto const key    = decay_copy<key_type>(mapping_type::from_index((digits * index) + offset));
                                if (std::invoke(pred, key)) {
                                        return key;
                                }
                                block = drop_highest(block);
                        }
                }
        } else {
                for (auto const index : std::views::iota(0UZ, c.num_blocks())) {
                        auto block = c[index];
                        while (block != block_type{}) {
                                auto const key = decay_copy<key_type>(mapping_type::from_index((digits * index) + xstd::ranges::countr_zero(block)));
                                if (std::invoke(pred, key)) {
                                        return key;
                                }
                                block = xstd::bit_reset_lowest_one(block);
                        }
                }
        }
        return std::nullopt;
}

// The first element, in the order r iterates, or Reverse the last, that pred accepts: a set's key or a sequence's bool.
template<bool Reverse, class R, class Pred>
[[nodiscard]] constexpr auto find_if_iterator(R&& r, Pred& pred)
        -> std::ranges::borrowed_iterator_t<R>
{
        using result_type = std::ranges::borrowed_iterator_t<R>;
        if constexpr (reads_keys<R>) {
                auto const key = find_key_if<Reverse>(r, pred);
                return key ? result_type(r.find(*key)) : result_type(std::ranges::end(r));
        } else {
                // An equality-preserving pred answers each bool alike, so two calls decide what one per element would.
                auto const n = std::ranges::size(r);
                if (n < 2UZ) {
                        return n == 1UZ and std::invoke(pred, static_cast<bool>(*std::ranges::begin(r))) ? result_type(std::ranges::begin(r)) : result_type(std::ranges::end(r));
                }
                auto const on_false = static_cast<bool>(std::invoke(pred, false));
                auto const on_true  = static_cast<bool>(std::invoke(pred, true));
                auto const at       = [&](std::size_t i) -> result_type { return result_type(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(i)); };
                auto const search   = [&] -> std::size_t {
                        if constexpr (Reverse) {
                                return find_last_value(storage_access::bits(r), first_position(r), n, on_true);
                        } else {
                                return find_value(storage_access::bits(r), first_position(r), n, on_true);
                        }
                };
                // A conditional, not an if: a stateless pred makes both answers constant, which C4127 refuses in an if.
                return on_false != on_true ? at(search()) : on_true ? at(Reverse ? n - 1UZ : 0UZ)
                                                                    : result_type(std::ranges::end(r));
        }
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FIND_IF_HPP
