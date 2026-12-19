//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_INPLACE_MERGE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_INPLACE_MERGE_HPP

#include <xstd/bits/bit_algorithm/detail/bit_sort.hpp>        // bit_sort
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window_t
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <ranges>                                             // borrowed_iterator_t, iterator_t

namespace xstd::ranges {

// std::ranges::inplace_merge(r, middle), which bit_sort is: the merge of two sorted runs is their sort.
template<bits::detail::writable_bools R>
constexpr auto bit_inplace_merge(R&& r, [[maybe_unused]] std::ranges::iterator_t<R> middle) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        return xstd::ranges::bit_sort(r);
}

// std::ranges::inplace_merge(first, middle, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_inplace_merge(I first, [[maybe_unused]] I middle, S last) noexcept
        -> I
{
        return xstd::ranges::bit_sort(first, last);
}

} // namespace xstd::ranges

namespace xstd {

// std::inplace_merge(first, middle, last).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_inplace_merge(I first, I middle, I last) noexcept
        -> void
{
        xstd::ranges::bit_inplace_merge(first, middle, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_INPLACE_MERGE_HPP
