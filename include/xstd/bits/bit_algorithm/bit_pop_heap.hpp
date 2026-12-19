//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_POP_HEAP_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_POP_HEAP_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <cstddef>                                            // ptrdiff_t, size_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::pop_heap(r): the root swapped to the end, and a false put in its place sinks along the true children.
template<bits::detail::writable_bools R>
constexpr auto bit_pop_heap(R&& r) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        auto const first = std::ranges::begin(r);
        auto const at    = [&](std::size_t i) -> auto { return first[static_cast<std::ptrdiff_t>(i)]; };
        auto const n     = std::ranges::size(r);
        if (n > 1UZ) {
                auto const len   = n - 1UZ;
                auto const value = static_cast<bool>(at(len));
                at(len)          = static_cast<bool>(at(0UZ));
                auto hole        = 0UZ;
                for (auto child = 1UZ; not value and child < len; child = (2UZ * hole) + 1UZ) {
                        if (child + 1UZ < len and not at(child) and at(child + 1UZ)) {
                                ++child;
                        }
                        if (not at(child)) {
                                break;
                        }
                        at(hole) = true;
                        hole     = child;
                }
                at(hole) = value;
        }
        return std::ranges::borrowed_iterator_t<R>(std::ranges::end(r));
}

// std::ranges::pop_heap(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_pop_heap(I first, S last) noexcept
        -> I
{
        auto const w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_pop_heap(w));
}

} // namespace xstd::ranges

namespace xstd {

// std::pop_heap(first, last).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_pop_heap(I first, I last) noexcept
        -> void
{
        xstd::ranges::bit_pop_heap(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_POP_HEAP_HPP
