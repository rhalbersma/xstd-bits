//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_ADJACENT_FIND_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_ADJACENT_FIND_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/bit_algorithm/detail/mismatch.hpp>        // match_bools
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::adjacent_find(r), a block at a time: r against itself one position on, to the first place the two agree.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_adjacent_find(R&& r) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        using result_type = std::ranges::borrowed_iterator_t<R>;
        auto const n      = std::ranges::size(r);
        if (n < 2UZ) {
                return result_type(std::ranges::end(r));
        }
        auto const& c = bits::detail::storage_access::bits(r);
        auto const p  = bits::detail::first_position(r);
        auto const i  = bits::detail::match_bools(c, p, c, p + 1UZ, n - 1UZ);
        return i == n - 1UZ ? result_type(std::ranges::end(r)) : result_type(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(i));
}

// std::ranges::adjacent_find(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_adjacent_find(I first, S last) noexcept
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_adjacent_find(w));
}

} // namespace xstd::ranges

namespace xstd {

// std::adjacent_find(first, last).
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_adjacent_find(I first, I last) noexcept
        -> I
{
        return xstd::ranges::bit_adjacent_find(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_ADJACENT_FIND_HPP
