//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_STABLE_SORT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_STABLE_SORT_HPP

#include <xstd/bits/bit_algorithm/detail/bit_sort.hpp>        // bit_sort
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <ranges>                                             // borrowed_iterator_t

namespace xstd::ranges {

// std::ranges::stable_sort(r), which bit_sort is: every false is like every other.
template<bits::detail::writable_bools R>
constexpr auto bit_stable_sort(R&& r) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        return xstd::ranges::bit_sort(r);
}

// std::ranges::stable_sort(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_stable_sort(I first, S last) noexcept
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_stable_sort(w));
}

} // namespace xstd::ranges

namespace xstd {

// std::stable_sort(first, last).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_stable_sort(I first, I last) noexcept
        -> void
{
        xstd::ranges::bit_stable_sort(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_STABLE_SORT_HPP
