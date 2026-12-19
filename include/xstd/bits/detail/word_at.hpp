//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_WORD_AT_HPP
#define XSTD_BITS_DETAIL_WORD_AT_HPP

#include <xstd/bits/detail/shift.hpp> // partial_block_mask
#include <algorithm>                  // min
#include <cassert>                    // assert
#include <cstddef>                    // size_t
#include <cstdint>                    // uint64_t
#include <limits>                     // numeric_limits

namespace xstd::bits::detail {

// What two storages of different block types are compared in, a word at a time.
inline constexpr auto word_digits = static_cast<std::size_t>(std::numeric_limits<std::uint64_t>::digits);

// Bits [n, n + 64) of c as one word, any at or past last reading as zero, assembled from c's own blocks.
template<class Bits>
[[nodiscard]] constexpr auto word_at(Bits const& c, std::size_t n, std::size_t last) noexcept
        -> std::uint64_t
{
        if (last <= n) {
                return 0U;
        }
        auto const count = std::ranges::min(word_digits, last - n);
        auto word        = std::uint64_t{0};
        for (auto j = 0UZ; j < count; j += Bits::bits_per_block) {
                assert(j < word_digits);
                word |= static_cast<std::uint64_t>(c.block_at(n + j)) << j;
        }
        return word & partial_block_mask<std::uint64_t>(count);
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_WORD_AT_HPP
