//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FIND_END_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FIND_END_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/bit_algorithm/detail/mismatch.hpp>        // mismatch_bools
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t, size_t
#include <ranges>                                             // begin, borrowed_subrange_t, size, subrange

namespace xstd::ranges {

// std::ranges::find_end(r1, r2), the last offset where a non-empty r2 matches, a block of each candidate at a time.
template<bits::detail::reads_bools R1, bits::detail::reads_bools R2>
[[nodiscard]] constexpr auto bit_find_end(R1&& r1, R2 const& r2) noexcept
        -> std::ranges::borrowed_subrange_t<R1>
{
        using bits::detail::storage_access;
        auto const n1      = std::ranges::size(r1);
        auto const n2      = std::ranges::size(r2);
        auto const at      = [&](std::size_t i) -> auto { return std::ranges::begin(r1) + static_cast<std::ptrdiff_t>(i); };
        auto const matches = [&](std::size_t k) -> bool { return bits::detail::mismatch_bools(storage_access::bits(r1), bits::detail::first_position(r1) + k, storage_access::bits(r2), bits::detail::first_position(r2), n2) == n2; };
        if (n2 == 0UZ) {
                return {at(n1), at(n1)};
        }
        if (n2 <= n1) {
                for (auto k = n1 - n2, N = n1 - n2 + 1UZ; k < N; --k) {
                        if (matches(k)) {
                                return {at(k), at(k + n2)};
                        }
                }
        }
        return {at(n1), at(n1)};
}

// std::ranges::find_end(first1, last1, first2, last2), over both pairs' positions as windows.
template<bits::detail::bool_iterator I1, bits::detail::bool_sentinel_for<I1> S1, bits::detail::bool_iterator I2, bits::detail::bool_sentinel_for<I2> S2>
[[nodiscard]] constexpr auto bit_find_end(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> std::ranges::subrange<I1>
{
        auto const w        = bits::detail::iterator_window(first1, last1);
        auto const [lo, hi] = xstd::ranges::bit_find_end(w, bits::detail::iterator_window(first2, last2));
        return {bits::detail::rebased(first1, lo), bits::detail::rebased(first1, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::find_end(first1, last1, first2, last2), an empty second range found at last1.
template<bits::detail::bool_iterator I1, bits::detail::bool_iterator I2>
[[nodiscard]] constexpr auto bit_find_end(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
        -> I1
{
        return xstd::ranges::bit_find_end(first1, last1, first2, last2).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FIND_END_HPP
