//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_IS_HEAP_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_IS_HEAP_HPP

#include <xstd/bits/bit_algorithm/detail/heap.hpp>            // find_heap_violation
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <ranges>                                             // size

namespace xstd::ranges {

// std::ranges::is_heap(r), a block of parents at a time: no true under a false parent.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_is_heap(R const& r) noexcept
        -> bool
{
        auto const n = std::ranges::size(r);
        return bits::detail::find_heap_violation(bits::detail::storage_access::bits(r), bits::detail::first_position(r), n) == n;
}

// std::ranges::is_heap(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_is_heap(I first, S last) noexcept
        -> bool
{
        return xstd::ranges::bit_is_heap(bits::detail::iterator_window(first, last));
}

} // namespace xstd::ranges

namespace xstd {

// std::is_heap(first, last).
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_is_heap(I first, I last) noexcept
        -> bool
{
        return xstd::ranges::bit_is_heap(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_IS_HEAP_HPP
