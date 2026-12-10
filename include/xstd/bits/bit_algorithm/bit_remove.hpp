//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/bit_algorithm/detail/select.hpp>          // keep_bools_in_place, kept_values
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_subrange_t, end, subrange

namespace xstd::ranges {

// std::ranges::remove(r, value), the other value counted and filled in at the front, the positions after it untouched.
template<bits::detail::writable_bools R>
constexpr auto bit_remove(R&& r, bool value) noexcept
        -> std::ranges::borrowed_subrange_t<R>
{
        auto const kept = bits::detail::keep_bools_in_place(r, bits::detail::kept_values{.if_false = value, .if_true = not value});
        return std::ranges::borrowed_subrange_t<R>(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(kept), std::ranges::end(r));
}

// std::ranges::remove(first, last, value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_remove(I first, S last, bool value) noexcept
        -> std::ranges::subrange<I>
{
        auto w              = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_remove(w, value);
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::remove(first, last, value): the end of what is kept.
template<bits::detail::bool_iterator I>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>>
constexpr auto bit_remove(I first, I last, bool value) noexcept
        -> I
{
        return xstd::ranges::bit_remove(first, last, value).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_HPP
