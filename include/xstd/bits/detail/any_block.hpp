//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_ANY_BLOCK_HPP
#define XSTD_BITS_DETAIL_ANY_BLOCK_HPP

#include <algorithm> // min
#include <cstddef>   // ptrdiff_t, size_t
#include <numeric>   // transform_reduce
#include <span>      // span

namespace xstd::bits::detail {

// Whether op leaves a bit set in any pair of blocks, as far as the shorter span goes.
template<class Block, std::size_t E1, std::size_t E2, class Op>
[[nodiscard]] constexpr auto any_block(std::span<Block const, E1> xs, std::span<Block const, E2> ys, Op op) noexcept
        -> bool
{
        // Standard libraries vectorize a reduction, not a search for a predicate, so the search stops between groups.
        constexpr auto group = 16UZ;
        auto const n         = std::ranges::min(xs.size(), ys.size());
        for (auto k = 0UZ; k < n; k += group) {
                auto const first  = xs.begin() + static_cast<std::ptrdiff_t>(k);
                auto const last   = first + static_cast<std::ptrdiff_t>(std::ranges::min(group, n - k));
                auto const either = [](Block lhs, Block rhs) -> Block { return static_cast<Block>(lhs | rhs); };
                if (std::transform_reduce(first, last, ys.begin() + static_cast<std::ptrdiff_t>(k), Block{}, either, op) != Block{}) {
                        return true;
                }
        }
        return false;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_ANY_BLOCK_HPP
