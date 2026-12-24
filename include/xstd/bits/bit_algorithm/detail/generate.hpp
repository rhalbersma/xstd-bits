//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_GENERATE_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_GENERATE_HPP

#include <xstd/bits/detail/blit.hpp>       // write_up
#include <xstd/bits/detail/pack_bools.hpp> // pack_bools
#include <xstd/bits/detail/shift.hpp>      // shl
#include <cstddef>                         // size_t
#include <functional>                      // invoke
#include <ranges>                          // iota
#include <type_traits>                     // remove_cvref_t

namespace xstd::bits::detail {

// The len positions of dst from d, each the next bool gen gives, lowest first, written a block at a time.
template<class Dst, class Gen>
constexpr auto generate_bools(Dst&& dst, std::size_t d, std::size_t len, Gen& gen)
        -> void
{
        using block_type      = std::remove_cvref_t<Dst>::block_type;
        constexpr auto digits = std::remove_cvref_t<Dst>::bits_per_block;
        auto const next       = [&] -> bool { return static_cast<bool>(std::invoke(gen)); };
        write_up(dst, d, len, [&](std::size_t, std::size_t count) -> block_type {
                if (count == digits) {
                        return pack_bools<block_type, digits>(next);
                }
                auto block = block_type{};
                for (auto const j : std::views::iota(0UZ, count)) {
                        if (next()) {
                                block = static_cast<block_type>(block | shl(block_type{1}, j));
                        }
                }
                return block;
        });
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_GENERATE_HPP
