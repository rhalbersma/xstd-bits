//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_ANY_BLOCK_HPP
#define XSTD_BITS_DETAIL_ANY_BLOCK_HPP

#include <algorithm> // min, transform
#include <array>     // array
#include <cstddef>   // ptrdiff_t, size_t
#include <numeric>   // accumulate, inner_product
#include <span>      // span

namespace xstd::bits::detail {

// The blocks of a group or'd together: libstdc++ writes reduce as four lanes by hand, which GCC does not vectorize.
template<class Block, std::size_t K>
[[nodiscard]] constexpr auto either_block(std::array<Block, K> const& group) noexcept
        -> Block
{
        return std::accumulate(group.begin(), group.end(), Block{}, [](Block lhs, Block rhs) -> Block { return static_cast<Block>(lhs | rhs); });
}

// Whether op leaves a bit set in any pair of blocks, as far as the shorter span goes.
template<class Block, std::size_t E1, std::size_t E2, class Op>
[[nodiscard]] constexpr auto any_block(std::span<Block const, E1> xs, std::span<Block const, E2> ys, Op op) noexcept
        -> bool
{
        // Standard libraries vectorize no search for a predicate, but a transform of a fixed group and its reduction.
        constexpr std::ptrdiff_t group = 16;
        auto const n                   = static_cast<std::ptrdiff_t>(std::ranges::min(xs.size(), ys.size()));
        auto x                         = xs.begin();
        auto y                         = ys.begin();
        auto const last                = x + n;
        for (; last - x >= group; x += group, y += group) {
                std::array<Block, group> met; // NOLINT(cppcoreguidelines-pro-type-member-init): each block read is written first
                std::transform(x, x + group, y, met.begin(), op);
                if (either_block(met) != Block{}) {
                        return true;
                }
        }
        return std::inner_product(x, last, y, Block{}, [](Block lhs, Block rhs) -> Block { return static_cast<Block>(lhs | rhs); }, op) != Block{};
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_ANY_BLOCK_HPP
