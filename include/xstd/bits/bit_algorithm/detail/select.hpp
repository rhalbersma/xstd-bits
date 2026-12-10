//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_SELECT_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_SELECT_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp>  // copy_bools
#include <xstd/bits/bit_algorithm/detail/count.hpp> // count_true
#include <xstd/bits/detail/ownership.hpp>           // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>    // first_position, writable_bools
#include <cstddef>                                  // size_t
#include <functional>                               // invoke
#include <ranges>                                   // begin, size

namespace xstd::bits::detail {

// Which of the two bools a predicate keeps.
struct kept_values
{
        bool if_false;
        bool if_true;
};

// What pred keeps: asked of false and of true once each, of a singleton's one element alone, and of nothing when empty.
template<reads_bools R, class Pred>
[[nodiscard]] constexpr auto kept_by(R const& r, Pred&& pred)
        -> kept_values
{
        auto const n = std::ranges::size(r);
        if (n < 2UZ) {
                auto const only = n == 1UZ and static_cast<bool>(std::invoke(pred, static_cast<bool>(*std::ranges::begin(r))));
                return {.if_false = only, .if_true = only};
        }
        return {.if_false = static_cast<bool>(std::invoke(pred, false)), .if_true = static_cast<bool>(std::invoke(pred, true))};
}

// The bools of r that keep admits, in order, written to dst from position d: copied whole, or the kept value filled.
template<reads_bools R, class Dst>
constexpr auto keep_bools(R const& r, Dst&& dst, std::size_t d, kept_values keep) noexcept
        -> std::size_t
{
        auto const n = std::ranges::size(r);
        if (keep.if_false and keep.if_true) {
                copy_bools(dst, d, storage_access::bits(r), first_position(r), n);
                return n;
        }
        if (not keep.if_false and not keep.if_true) {
                return 0UZ;
        }
        auto const ones = count_true(r);
        auto const kept = keep.if_true ? ones : n - ones;
        dst.set(d, kept, keep.if_true);
        return kept;
}

// The bools of r that keep admits, moved to its front in order: how many they are, the positions after them untouched.
template<writable_bools R>
constexpr auto keep_bools_in_place(R&& r, kept_values keep) noexcept
        -> std::size_t
{
        auto const n = std::ranges::size(r);
        if (keep.if_false == keep.if_true) {
                return keep.if_true ? n : 0UZ;
        }
        auto const ones = count_true(r);
        auto const kept = keep.if_true ? ones : n - ones;
        storage_access::bits(r).set(first_position(r), kept, keep.if_true);
        return kept;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_SELECT_HPP
