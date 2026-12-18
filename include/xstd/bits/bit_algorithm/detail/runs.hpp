//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_RUNS_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_RUNS_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp> // read_block, write_up
#include <xstd/bits/detail/block_chunks.hpp>       // for_each_chunk
#include <xstd/bits/detail/shift.hpp>              // partial_block_mask
#include <xstd/ints/bit/ranges/popcount.hpp>       // ranges::popcount
#include <cstddef>                                 // size_t
#include <type_traits>                             // remove_cvref_t

namespace xstd::bits::detail {

// The runs of equal bools among the len of c from position s: one more than the neighbours that differ.
template<class Bits>
[[nodiscard]] constexpr auto count_runs(Bits const& c, std::size_t s, std::size_t len) noexcept
        -> std::size_t
{
        if (len == 0UZ) {
                return 0UZ;
        }
        using block_type = Bits::block_type;
        auto changes     = 0UZ;
        for_each_chunk<Bits::bits_per_block>(s, len - 1UZ, [&](std::size_t k, std::size_t count) -> void {
                changes += xstd::ranges::popcount(static_cast<block_type>(static_cast<block_type>(read_block<block_type>(c, s + k, count) ^ read_block<block_type>(c, s + k + 1UZ, count)) & partial_block_mask<block_type>(count)));
        });
        return changes + 1UZ;
}

// The len positions of dst from d set to alternate, the first of them to first: one bool for each run counted.
template<class Dst>
constexpr auto write_alternating(Dst&& dst, std::size_t d, std::size_t len, bool first) noexcept
        -> void
{
        using block_type    = std::remove_cvref_t<Dst>::block_type;
        constexpr auto odd  = static_cast<block_type>(static_cast<block_type>(~block_type{}) / 3U * 2U);
        constexpr auto even = static_cast<block_type>(~odd);
        write_up(dst, d, len, [&](std::size_t k, std::size_t) -> block_type { return first != ((k % 2UZ) == 1UZ) ? even : odd; });
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_RUNS_HPP
