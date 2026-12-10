//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_SAMPLE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_SAMPLE_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/bit_algorithm/detail/random.hpp>          // sample_bools
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <algorithm>                                          // min
#include <cstddef>                                            // ptrdiff_t, size_t
#include <iterator>                                           // iter_difference_t
#include <random>                                             // uniform_random_bit_generator
#include <ranges>                                             // range_difference_t, size
#include <type_traits>                                        // remove_reference_t
#include <utility>                                            // forward

namespace xstd::ranges {

// std::ranges::sample(r, out, n, gen), by selection sampling: uniform, though not std's draws for a seed.
template<bits::detail::reads_bools R, bits::detail::bool_output_iterator O, class Gen>
        requires std::uniform_random_bit_generator<std::remove_reference_t<Gen>>
auto bit_sample(R&& r, O out, std::ranges::range_difference_t<R> n, Gen&& gen)
        -> O
{
        using bits::detail::storage_access;
        auto const len  = std::ranges::size(r);
        auto const need = n <= 0 ? 0UZ : std::ranges::min(static_cast<std::size_t>(n), len);
        bits::detail::sample_bools(storage_access::iterated_bits(out), storage_access::position(out), storage_access::bits(r), bits::detail::first_position(r), len, need, gen);
        return out + static_cast<std::ptrdiff_t>(need);
}

// std::ranges::sample(first, last, out, n, gen), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, bits::detail::bool_output_iterator O, class Gen>
        requires std::uniform_random_bit_generator<std::remove_reference_t<Gen>>
auto bit_sample(I first, S last, O out, std::iter_difference_t<I> n, Gen&& gen)
        -> O
{
        auto w = bits::detail::iterator_window(first, last);
        return xstd::ranges::bit_sample(w, out, n, std::forward<Gen>(gen));
}

} // namespace xstd::ranges

namespace xstd {

// std::sample(first, last, out, n, gen): the end of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O, class Gen>
        requires std::uniform_random_bit_generator<std::remove_reference_t<Gen>>
auto bit_sample(I first, I last, O out, std::iter_difference_t<I> n, Gen&& gen)
        -> O
{
        return xstd::ranges::bit_sample(first, last, out, n, std::forward<Gen>(gen));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_SAMPLE_HPP
