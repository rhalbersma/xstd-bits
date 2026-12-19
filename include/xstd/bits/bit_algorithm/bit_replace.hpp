//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_HPP

#include <xstd/bits/bit_algorithm/detail/fill.hpp>            // fill_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <ranges>                                             // borrowed_iterator_t, end

namespace xstd::ranges {

// std::ranges::replace(r, old_value, new_value): once each old_value is new_value, all are, so a fill does it.
template<bits::detail::writable_bools R>
constexpr auto bit_replace(R&& r, bool old_value, bool new_value) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        if (old_value != new_value) {
                bits::detail::fill_bools(r, new_value);
        }
        return std::ranges::borrowed_iterator_t<R>(std::ranges::end(r));
}

// std::ranges::replace(first, last, old_value, new_value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_replace(I first, S last, bool old_value, bool new_value) noexcept
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_replace(w, old_value, new_value));
}

} // namespace xstd::ranges

namespace xstd {

// std::replace(first, last, old_value, new_value).
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_replace(I first, I last, bool old_value, bool new_value) noexcept
        -> void
{
        xstd::ranges::bit_replace(first, last, old_value, new_value);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_HPP
