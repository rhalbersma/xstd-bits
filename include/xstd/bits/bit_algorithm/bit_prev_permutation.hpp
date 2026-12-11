//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_PREV_PERMUTATION_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_PREV_PERMUTATION_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/bit_algorithm/detail/permutation.hpp>     // step_permutation
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, writable_bools
#include <algorithm>                                          // prev_permutation_result
#include <ranges>                                             // borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::prev_permutation(r), in three fills at most: the last true before a false turns false and the bools after it are sorted down.
template<bits::detail::writable_bools R>
constexpr auto bit_prev_permutation(R&& r) noexcept
        -> std::ranges::prev_permutation_result<std::ranges::borrowed_iterator_t<R>>
{
        auto const found = bits::detail::step_permutation(bits::detail::storage_access::bits(r), bits::detail::first_position(r), std::ranges::size(r), true);
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), found};
}

// std::ranges::prev_permutation(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_prev_permutation(I first, S last) noexcept
        -> std::ranges::prev_permutation_result<I>
{
        auto w                 = bits::detail::iterator_window(first, last);
        auto const [in, found] = xstd::ranges::bit_prev_permutation(w);
        return {bits::detail::rebased(first, in), found};
}

} // namespace xstd::ranges

namespace xstd {

// std::prev_permutation(first, last): whether a prev arrangement was there to step to.
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_prev_permutation(I first, I last) noexcept
        -> bool
{
        return xstd::ranges::bit_prev_permutation(first, last).found;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_PREV_PERMUTATION_HPP
