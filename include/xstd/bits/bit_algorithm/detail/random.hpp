//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP

#include <xstd/bits/detail/blit.hpp>  // write_up
#include <xstd/bits/detail/shift.hpp> // shl
#include <algorithm>                  // min
#include <cstddef>                    // size_t
#include <limits>                     // numeric_limits
#include <random>                     // uniform_int_distribution
#include <ranges>                     // iota
#include <type_traits>                // remove_cvref_t

namespace xstd::bits::detail {

// Whether to take the next of left candidates while need are still wanted: true with probability need / left.
template<class Gen>
[[nodiscard]] auto take_next(Gen& gen, std::size_t need, std::size_t left)
        -> bool
{
        using distribution = std::uniform_int_distribution<std::size_t>;
        return distribution()(gen, distribution::param_type(0UZ, left - 1UZ)) < need;
}

// need of the len bools of src from position s, each len choose need choice as likely, written in order to dst from d.
template<class Dst, class Src, class Gen>
auto sample_bools(Dst&& dst, std::size_t d, Src const& src, std::size_t s, std::size_t len, std::size_t need, Gen& gen)
        -> void
{
        using block_type = std::remove_cvref_t<Dst>::block_type;
        auto next        = s;
        auto left        = len;
        auto wanted      = need;
        write_up(dst, d, need, [&](std::size_t, std::size_t count) -> block_type {
                auto block = block_type{};
                for (auto const j : std::views::iota(0UZ, count)) {
                        while (not take_next(gen, wanted, left)) {
                                ++next;
                                --left;
                        }
                        if (src.test(next)) {
                                block = static_cast<block_type>(block | shl(block_type{1}, j));
                        }
                        ++next;
                        --left;
                        --wanted;
                }
                return block;
        });
}

// The len positions of c from s rewritten to hold ones set bools, each arrangement of them as likely.
template<class Bits, class Gen>
auto shuffle_bools(Bits&& c, std::size_t s, std::size_t len, std::size_t ones, Gen& gen)
        -> void
{
        using distribution  = std::uniform_int_distribution<std::size_t>;
        auto const minority = std::ranges::min(ones, len - ones);
        auto const placed   = minority == ones;
        c.set(s, len, not placed);
        // Floyd's sampling: the rarer value goes to a drawn position or, where that is taken, to the newest one.
        auto const place = [&](std::size_t at, std::size_t newest) -> void { c.assign(s + at + ((newest - at) * static_cast<std::size_t>(c.test(s + at) == placed)), placed); };
        auto const draw  = [&](std::size_t bound) -> std::size_t { return distribution()(gen, distribution::param_type(0UZ, bound - 1UZ)); };
        auto const first = len - minority;
        // Two positions from one draw below the product of their bounds, wherever that product fits.
        constexpr auto widest = std::size_t{1} << (std::numeric_limits<std::size_t>::digits / 2);
        auto const pairs      = len < widest ? minority / 2UZ : 0UZ;
        for (auto const i : std::views::iota(0UZ, pairs)) {
                auto const newest = first + (2UZ * i);
                auto const both   = draw((newest + 1UZ) * (newest + 2UZ));
                place(both / (newest + 2UZ), newest);
                place(both % (newest + 2UZ), newest + 1UZ);
        }
        for (auto const newest : std::views::iota(first + (2UZ * pairs), len)) {
                place(draw(newest + 1UZ), newest);
        }
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP
