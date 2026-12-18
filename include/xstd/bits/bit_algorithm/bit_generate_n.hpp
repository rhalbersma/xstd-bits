//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_GENERATE_N_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_GENERATE_N_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp>            // bool_function
#include <xstd/bits/bit_algorithm/detail/generate.hpp>        // generate_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // iterator_window, iterator_window_t
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, writable_bools
#include <iterator>                                           // iter_difference_t
#include <ranges>                                             // size
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::generate_n(first, n, gen), gen called once for each of the n positions from first, and none for n <= 0.
template<bits::detail::bool_iterator O, bits::detail::bool_function F>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<O>>
constexpr auto bit_generate_n(O first, std::iter_difference_t<O> n, F gen)
        -> O
{
        if (n <= 0) {
                return first;
        }
        auto const last = first + n;
        auto w          = bits::detail::iterator_window(first, last);
        bits::detail::generate_bools(bits::detail::storage_access::bits(w), bits::detail::first_position(w), std::ranges::size(w), gen);
        return last;
}

} // namespace xstd::ranges

namespace xstd {

// std::generate_n(first, n, gen): the end of what was written.
template<bits::detail::bool_iterator O, bits::detail::bool_function F>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<O>>
constexpr auto bit_generate_n(O first, std::iter_difference_t<O> n, F gen)
        -> O
{
        return xstd::ranges::bit_generate_n(first, n, std::move(gen));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_GENERATE_N_HPP
