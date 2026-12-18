//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_STABLE_PARTITION_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_STABLE_PARTITION_HPP

#include <xstd/bits/bit_algorithm/detail/bit_partition.hpp>   // bit_partition
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window_t
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <ranges>                                             // borrowed_subrange_t, subrange

namespace xstd::ranges {

// std::ranges::stable_partition(r, identity()): every true is like every other, so the partition is stable.
template<bits::detail::writable_bools R>
constexpr auto bit_stable_partition(R&& r) noexcept
        -> std::ranges::borrowed_subrange_t<R>
{
        return xstd::ranges::bit_partition(r);
}

// std::ranges::stable_partition(first, last, identity()), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_stable_partition(I first, S last) noexcept
        -> std::ranges::subrange<I>
{
        return xstd::ranges::bit_partition(first, last);
}

} // namespace xstd::ranges

namespace xstd {

// std::stable_partition(first, last, identity()).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_stable_partition(I first, I last) noexcept
        -> I
{
        return xstd::ranges::bit_stable_partition(first, last).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_STABLE_PARTITION_HPP
