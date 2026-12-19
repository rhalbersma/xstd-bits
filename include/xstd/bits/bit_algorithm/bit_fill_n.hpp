//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FILL_N_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FILL_N_HPP

#include <xstd/bits/bit_algorithm/detail/fill.hpp>            // fill_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // iterator_window, iterator_window_t
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <iterator>                                           // iter_difference_t

namespace xstd::ranges {

// std::ranges::fill_n(first, n, value), the n positions from first filled a block at a time, and none for n <= 0.
template<bits::detail::bool_iterator O>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<O>>
constexpr auto bit_fill_n(O first, std::iter_difference_t<O> n, bool value) noexcept
        -> O
{
        auto last = first;
        if (n > 0) {
                last += n;
                auto w = bits::detail::iterator_window(first, last);
                bits::detail::fill_bools(w, value);
        }
        return last;
}

} // namespace xstd::ranges

namespace xstd {

// std::fill_n(first, n, value): the end of what was written.
template<bits::detail::bool_iterator O>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<O>>
constexpr auto bit_fill_n(O first, std::iter_difference_t<O> n, bool value) noexcept
        -> O
{
        return xstd::ranges::bit_fill_n(first, n, value);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FILL_N_HPP
