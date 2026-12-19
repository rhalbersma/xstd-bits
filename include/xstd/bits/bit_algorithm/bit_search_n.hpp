//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_SEARCH_N_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_SEARCH_N_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp>            // find_value
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t, size_t
#include <iterator>                                           // iter_difference_t
#include <ranges>                                             // begin, borrowed_subrange_t, range_difference_t, size, subrange

namespace xstd::ranges {

// std::ranges::search_n(r, count, value): run by run, each end found a block at a time, the first as long as count.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_search_n(R&& r, std::ranges::range_difference_t<R> count, bool value) noexcept
        -> std::ranges::borrowed_subrange_t<R>
{
        using bits::detail::storage_access;
        auto const n  = std::ranges::size(r);
        auto const at = [&](std::size_t i) -> auto { return std::ranges::begin(r) + static_cast<std::ptrdiff_t>(i); };
        if (count <= 0) {
                return {at(0UZ), at(0UZ)};
        }
        auto const want = static_cast<std::size_t>(count);
        auto const s    = bits::detail::first_position(r);
        for (auto p = 0UZ; p < n;) {
                auto const start = p + bits::detail::find_value(storage_access::bits(r), s + p, n - p, value);
                auto const stop  = start + bits::detail::find_value(storage_access::bits(r), s + start, n - start, not value);
                if (stop - start >= want) {
                        return {at(start), at(start + want)};
                }
                p = stop;
        }
        return {at(n), at(n)};
}

// std::ranges::search_n(first, last, count, value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_search_n(I first, S last, std::iter_difference_t<I> count, bool value) noexcept
        -> std::ranges::subrange<I>
{
        auto const w        = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_search_n(w, count, value);
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::search_n(first, last, count, value).
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_search_n(I first, I last, std::iter_difference_t<I> count, bool value) noexcept
        -> I
{
        return xstd::ranges::bit_search_n(first, last, count, value).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_SEARCH_N_HPP
