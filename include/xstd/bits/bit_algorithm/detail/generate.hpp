//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_GENERATE_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_GENERATE_HPP

#include <xstd/bits/detail/blit.hpp>  // write_up
#include <xstd/bits/detail/shift.hpp> // shl
#include <cstddef>                    // size_t
#include <functional>                 // invoke
#include <ranges>                     // iota
#include <type_traits>                // remove_cvref_t

namespace xstd::bits::detail {

// The len positions of dst from d, each the next bool gen gives, lowest first, written a block at a time.
template<class Dst, class Gen>
constexpr auto generate_bools(Dst&& dst, std::size_t d, std::size_t len, Gen& gen)
        -> void
{
        using block_type      = std::remove_cvref_t<Dst>::block_type;
        constexpr auto digits = std::remove_cvref_t<Dst>::bits_per_block;
        // Every position is or'd in, set or not: a branch on what gen gives would be one no processor predicts.
        auto const draw = [&](std::size_t count) -> block_type {
                auto block = block_type{};
                for (auto const j : std::views::iota(0UZ, count)) {
                        block = static_cast<block_type>(block | shl(static_cast<block_type>(static_cast<bool>(std::invoke(gen))), j));
                }
                return block;
        };
        // A whole block's loop has a constant trip count, which compilers unroll.
        write_up(dst, d, len, [&](std::size_t, std::size_t count) -> block_type { return count == digits ? draw(digits) : draw(count); });
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_GENERATE_HPP
