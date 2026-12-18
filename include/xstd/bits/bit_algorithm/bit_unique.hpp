//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_UNIQUE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_UNIQUE_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/bit_algorithm/detail/runs.hpp>            // count_runs, write_alternating
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, writable_bools
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_subrange_t, end, size, subrange

namespace xstd::ranges {

// std::ranges::unique(r): one bool for each run, so the first bool and the runs counted, then alternate bools written.
template<bits::detail::writable_bools R>
constexpr auto bit_unique(R&& r) noexcept
        -> std::ranges::borrowed_subrange_t<R>
{
        auto&& c        = bits::detail::storage_access::bits(r);
        auto const s    = bits::detail::first_position(r);
        auto const runs = bits::detail::count_runs(c, s, std::ranges::size(r));
        if (runs != 0UZ) {
                bits::detail::write_alternating(c, s, runs, static_cast<bool>(*std::ranges::begin(r)));
        }
        return std::ranges::borrowed_subrange_t<R>(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(runs), std::ranges::end(r));
}

// std::ranges::unique(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_unique(I first, S last) noexcept
        -> std::ranges::subrange<I>
{
        auto w              = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_unique(w);
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::unique(first, last): the end of what is kept.
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_unique(I first, I last) noexcept
        -> I
{
        return xstd::ranges::bit_unique(first, last).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_UNIQUE_HPP
