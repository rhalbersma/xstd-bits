//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_COPY_N_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_COPY_N_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp>            // copy_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <algorithm>                                          // copy_n_result
#include <iterator>                                           // iter_difference_t
#include <ranges>                                             // size

namespace xstd::ranges {

// std::ranges::copy_n(first, n, out), the n positions from first copied a block of the destination at a time.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O>
constexpr auto bit_copy_n(I first, std::iter_difference_t<I> n, O out) noexcept
        -> std::ranges::copy_n_result<I, O>
{
        using bits::detail::storage_access;
        if (n <= 0) {
                return {first, out};
        }
        auto const last = first + n;
        auto const w    = bits::detail::iterator_window(first, last);
        bits::detail::copy_bools(storage_access::iterated_bits(out), storage_access::position(out), storage_access::bits(w), bits::detail::first_position(w), std::ranges::size(w));
        return {last, out + n};
}

} // namespace xstd::ranges

namespace xstd {

// std::copy_n(first, n, out): the end of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O>
constexpr auto bit_copy_n(I first, std::iter_difference_t<I> n, O out) noexcept
        -> O
{
        return xstd::ranges::bit_copy_n(first, n, out).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_COPY_N_HPP
