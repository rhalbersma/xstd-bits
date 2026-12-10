//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_STARTS_WITH_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_STARTS_WITH_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/bit_algorithm/detail/mismatch.hpp>        // mismatch_bools
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <ranges>                                             // size

namespace xstd::ranges {

// std::ranges::starts_with(r1, r2), a block at a time: r2 no longer than r1, and equal to as much of it from the front.
template<bits::detail::reads_bools R1, bits::detail::reads_bools R2>
[[nodiscard]] constexpr auto bit_starts_with(R1 const& r1, R2 const& r2) noexcept
        -> bool
{
        using bits::detail::storage_access;
        auto const n1 = std::ranges::size(r1);
        auto const n2 = std::ranges::size(r2);
        return n2 <= n1 and bits::detail::mismatch_bools(storage_access::bits(r1), bits::detail::first_position(r1) + 0UZ, storage_access::bits(r2), bits::detail::first_position(r2), n2) == n2;
}

// std::ranges::starts_with(first1, last1, first2, last2), over both pairs' positions as windows.
template<bits::detail::bool_iterator I1, bits::detail::bool_sentinel_for<I1> S1, bits::detail::bool_iterator I2, bits::detail::bool_sentinel_for<I2> S2>
[[nodiscard]] constexpr auto bit_starts_with(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> bool
{
        return xstd::ranges::bit_starts_with(bits::detail::iterator_window(first1, last1), bits::detail::iterator_window(first2, last2));
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_STARTS_WITH_HPP
