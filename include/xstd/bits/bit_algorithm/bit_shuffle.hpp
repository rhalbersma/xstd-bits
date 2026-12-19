//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_SHUFFLE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_SHUFFLE_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // count_true
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/bit_algorithm/detail/random.hpp>          // shuffle_bools
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, writable_bools
#include <random>                                             // uniform_random_bit_generator
#include <ranges>                                             // borrowed_iterator_t, end, size
#include <type_traits>                                        // remove_reference_t
#include <utility>                                            // forward

namespace xstd::ranges {

// std::ranges::shuffle(r, gen): the set bools counted and laid out anew, uniformly, though not std's draws.
template<bits::detail::writable_bools R, class Gen>
        requires std::uniform_random_bit_generator<std::remove_reference_t<Gen>>
auto bit_shuffle(R&& r, Gen&& gen)
        -> std::ranges::borrowed_iterator_t<R>
{
        bits::detail::shuffle_bools(bits::detail::storage_access::bits(r), bits::detail::first_position(r), std::ranges::size(r), bits::detail::count_true(r), gen);
        return std::ranges::borrowed_iterator_t<R>(std::ranges::end(r));
}

// std::ranges::shuffle(first, last, gen), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Gen>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>> and std::uniform_random_bit_generator<std::remove_reference_t<Gen>>
auto bit_shuffle(I first, S last, Gen&& gen)
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_shuffle(w, std::forward<Gen>(gen)));
}

} // namespace xstd::ranges

namespace xstd {

// std::shuffle(first, last, gen).
template<bits::detail::bool_iterator I, class Gen>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>> and std::uniform_random_bit_generator<std::remove_reference_t<Gen>>
auto bit_shuffle(I first, I last, Gen&& gen)
        -> void
{
        xstd::ranges::bit_shuffle(first, last, std::forward<Gen>(gen));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_SHUFFLE_HPP
