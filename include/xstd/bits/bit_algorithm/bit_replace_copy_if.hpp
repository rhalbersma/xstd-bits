//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_COPY_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_COPY_IF_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp>            // transform_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <algorithm>                                          // replace_copy_if_result
#include <concepts>                                           // predicate
#include <cstddef>                                            // ptrdiff_t
#include <functional>                                         // invoke
#include <ranges>                                             // borrowed_iterator_t, end, size
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::replace_copy_if(r, out, pred, new_value), pred asked of each bool once, then a block at a time.
template<bits::detail::reads_bools R, bits::detail::bool_output_iterator O, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_replace_copy_if(R&& r, O out, Pred pred, bool new_value)
        -> std::ranges::replace_copy_if_result<std::ranges::borrowed_iterator_t<R>, O>
{
        using bits::detail::storage_access;
        auto const n = std::ranges::size(r);
        auto f       = [&](bool b) -> bool { return static_cast<bool>(std::invoke(pred, b)) ? new_value : b; };
        bits::detail::transform_bools(storage_access::iterated_bits(out), storage_access::position(out), storage_access::bits(r), bits::detail::first_position(r), n, f);
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), out + static_cast<std::ptrdiff_t>(n)};
}

// std::ranges::replace_copy_if(first, last, out, pred, new_value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, bits::detail::bool_output_iterator O, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_replace_copy_if(I first, S last, O out, Pred pred, bool new_value)
        -> std::ranges::replace_copy_if_result<I, O>
{
        auto w               = bits::detail::iterator_window(first, last);
        auto const [in, end] = xstd::ranges::bit_replace_copy_if(w, out, std::move(pred), new_value);
        return {bits::detail::rebased(first, in), end};
}

} // namespace xstd::ranges

namespace xstd {

// std::replace_copy_if(first, last, out, pred, new_value): the end of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_replace_copy_if(I first, I last, O out, Pred pred, bool new_value)
        -> O
{
        return xstd::ranges::bit_replace_copy_if(first, last, out, std::move(pred), new_value).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_COPY_IF_HPP
