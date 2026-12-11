//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_IS_HEAP_UNTIL_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_IS_HEAP_UNTIL_HPP

#include <xstd/bits/bit_algorithm/detail/heap.hpp>            // find_heap_violation
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_iterator_t, size

namespace xstd::ranges {

// std::ranges::is_heap_until(r), a block of parents at a time: the first true under a false parent.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_is_heap_until(R&& r) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        auto const until = bits::detail::find_heap_violation(bits::detail::storage_access::bits(r), bits::detail::first_position(r), std::ranges::size(r));
        return std::ranges::borrowed_iterator_t<R>(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(until));
}

// std::ranges::is_heap_until(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_is_heap_until(I first, S last) noexcept
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_is_heap_until(w));
}

} // namespace xstd::ranges

namespace xstd {

// std::is_heap_until(first, last).
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_is_heap_until(I first, I last) noexcept
        -> I
{
        return xstd::ranges::bit_is_heap_until(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_IS_HEAP_UNTIL_HPP
