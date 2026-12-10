//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_GENERATE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_GENERATE_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp>            // bool_function
#include <xstd/bits/bit_algorithm/detail/generate.hpp>        // generate_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, writable_bools
#include <ranges>                                             // borrowed_iterator_t, end, size
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::generate(r, gen), gen called once a position in order, each block written once it is full.
template<bits::detail::writable_bools R, bits::detail::bool_function F>
constexpr auto bit_generate(R&& r, F gen)
        -> std::ranges::borrowed_iterator_t<R>
{
        bits::detail::generate_bools(bits::detail::storage_access::bits(r), bits::detail::first_position(r), std::ranges::size(r), gen);
        return std::ranges::borrowed_iterator_t<R>(std::ranges::end(r));
}

// std::ranges::generate(first, last, gen), over the positions [first, last) as a window.
template<bits::detail::bool_iterator O, bits::detail::bool_sentinel_for<O> S, bits::detail::bool_function F>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<O>>
constexpr auto bit_generate(O first, S last, F gen)
        -> O
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_generate(w, std::move(gen)));
}

} // namespace xstd::ranges

namespace xstd {

// std::generate(first, last, gen).
template<bits::detail::bool_iterator O, bits::detail::bool_function F>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<O>>
constexpr auto bit_generate(O first, O last, F gen)
        -> void
{
        xstd::ranges::bit_generate(first, last, std::move(gen));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_GENERATE_HPP
