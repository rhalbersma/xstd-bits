//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_MAKE_HEAP_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_MAKE_HEAP_HPP

#include <xstd/bits/bit_algorithm/detail/bit_partition.hpp>   // bit_partition
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <ranges>                                             // borrowed_iterator_t

namespace xstd::ranges {

// std::ranges::make_heap(r), the trues before the falses: no true then sits under a false parent.
template<bits::detail::writable_bools R>
constexpr auto bit_make_heap(R&& r) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        return std::ranges::borrowed_iterator_t<R>(xstd::ranges::bit_partition(r).end());
}

// std::ranges::make_heap(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_make_heap(I first, S last) noexcept
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_make_heap(w));
}

} // namespace xstd::ranges

namespace xstd {

// std::make_heap(first, last).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_make_heap(I first, I last) noexcept
        -> void
{
        xstd::ranges::bit_make_heap(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_MAKE_HEAP_HPP
