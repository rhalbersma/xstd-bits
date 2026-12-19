//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_PUSH_HEAP_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_PUSH_HEAP_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <cstddef>                                            // ptrdiff_t, size_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::push_heap(r): a last true rises past the false parents above it, as std's sift-up moves it.
template<bits::detail::writable_bools R>
constexpr auto bit_push_heap(R&& r) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        auto const first = std::ranges::begin(r);
        auto const at    = [&](std::size_t i) -> auto { return first[static_cast<std::ptrdiff_t>(i)]; };
        auto const n     = std::ranges::size(r);
        if (n != 0UZ and at(n - 1UZ)) {
                auto hole = n - 1UZ;
                for (; hole != 0UZ and not at((hole - 1UZ) / 2UZ); hole = (hole - 1UZ) / 2UZ) {
                        at(hole) = false;
                }
                at(hole) = true;
        }
        return std::ranges::borrowed_iterator_t<R>(std::ranges::end(r));
}

// std::ranges::push_heap(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_push_heap(I first, S last) noexcept
        -> I
{
        auto const w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_push_heap(w));
}

} // namespace xstd::ranges

namespace xstd {

// std::push_heap(first, last).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_push_heap(I first, I last) noexcept
        -> void
{
        xstd::ranges::bit_push_heap(first, last);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_PUSH_HEAP_HPP
