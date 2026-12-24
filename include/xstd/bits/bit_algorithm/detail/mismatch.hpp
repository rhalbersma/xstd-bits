//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_MISMATCH_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_MISMATCH_HPP

#include <xstd/bits/detail/blit.hpp>                // read_block
#include <xstd/bits/detail/block_chunks.hpp>        // find_chunk
#include <xstd/bits/detail/mismatch_in_blocks.hpp>  // mismatch_in_blocks
#include <xstd/bits/detail/shift.hpp>               // partial_block_mask, shr
#include <xstd/bits/detail/side_by_side_blocks.hpp> // side_by_side_blocks
#include <xstd/ints/bit/ranges/countr_zero.hpp>     // ranges::countr_zero
#include <cstddef>                                  // size_t

namespace xstd::bits::detail {

// The first of the len positions where x from position i and y from position j differ, or len: a block of x at a time.
template<class X, class Y>
[[nodiscard]] constexpr auto mismatch_bools(X const& x, std::size_t i, Y const& y, std::size_t j, std::size_t len) noexcept
        -> std::size_t
{
        if constexpr (side_by_side_blocks<X, Y>) {
                return mismatch_in_blocks(x, i, y, j, len);
        }
        using block_type = X::block_type;
        auto found       = len;
        find_chunk<X::bits_per_block>(i, len, [&](std::size_t k, std::size_t count) -> bool {
                auto const diff = static_cast<block_type>(static_cast<block_type>(read_block<block_type>(x, i + k, count) ^ read_block<block_type>(y, j + k, count)) & partial_block_mask<block_type>(count));
                if (diff == block_type{}) {
                        return false;
                }
                found = k + xstd::ranges::countr_zero(diff);
                return true;
        });
        return found;
}

// The first of the len positions where x from position i and y from position j agree, or len: a block of x at a time.
template<class X, class Y>
[[nodiscard]] constexpr auto match_bools(X const& x, std::size_t i, Y const& y, std::size_t j, std::size_t len) noexcept
        -> std::size_t
{
        using block_type = X::block_type;
        auto found       = len;
        find_chunk<X::bits_per_block>(i, len, [&](std::size_t k, std::size_t count) -> bool {
                auto const same = static_cast<block_type>(static_cast<block_type>(~static_cast<block_type>(read_block<block_type>(x, i + k, count) ^ read_block<block_type>(y, j + k, count))) & partial_block_mask<block_type>(count));
                if (same == block_type{}) {
                        return false;
                }
                found = k + xstd::ranges::countr_zero(same);
                return true;
        });
        return found;
}

// The first start among len positions of x from i where m positions of y from j occur, counted from i, or len.
template<class X, class Y>
[[nodiscard]] constexpr auto search_bools(X const& x, std::size_t i, std::size_t len, Y const& y, std::size_t j, std::size_t m) noexcept
        -> std::size_t
{
        using block_type         = X::block_type;
        using pattern_block_type = Y::block_type;
        constexpr auto digits    = X::bits_per_block;
        constexpr auto pdigits   = Y::bits_per_block;
        if (m == 0UZ) {
                return 0UZ;
        }
        if (m > len) {
                return len;
        }
        auto const starts = len - m + 1UZ;
        auto found        = len;
        find_chunk<digits>(i, starts, [&](std::size_t k, std::size_t count) -> bool {
                // Each bit stands for one start, and each pattern position clears the starts that disagree there.
                auto alive   = partial_block_mask<block_type>(count);
                auto pattern = pattern_block_type{};
                for (auto p = 0UZ; p < m and alive != block_type{}; ++p) {
                        if (p % pdigits == 0UZ) {
                                pattern = y.block_at(j + p);
                        }
                        auto const want = (shr(pattern, p % pdigits) & pattern_block_type{1}) != pattern_block_type{} ? static_cast<block_type>(~block_type{}) : block_type{};
                        alive           = static_cast<block_type>(alive & static_cast<block_type>(~static_cast<block_type>(x.block_at(i + k + p) ^ want)));
                }
                if (alive == block_type{}) {
                        return false;
                }
                found = k + xstd::ranges::countr_zero(alive);
                return true;
        });
        return found;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_MISMATCH_HPP
