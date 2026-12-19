//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp> // write_up
#include <xstd/bits/detail/shift.hpp>              // shl
#include <cstddef>                                 // size_t
#include <random>                                  // uniform_int_distribution
#include <ranges>                                  // iota
#include <type_traits>                             // remove_cvref_t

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
        using block_type = std::remove_cvref_t<Bits>::block_type;
        auto left        = len;
        auto wanted      = ones;
        write_up(c, s, len, [&](std::size_t, std::size_t count) -> block_type {
                auto block = block_type{};
                for (auto const j : std::views::iota(0UZ, count)) {
                        if (take_next(gen, wanted, left)) {
                                block = static_cast<block_type>(block | shl(block_type{1}, j));
                                --wanted;
                        }
                        --left;
                }
                return block;
        });
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_RANDOM_HPP
