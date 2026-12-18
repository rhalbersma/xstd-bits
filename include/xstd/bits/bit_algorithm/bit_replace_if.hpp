//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_IF_HPP

#include <xstd/bits/bit_algorithm/detail/fill.hpp>            // fill_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <concepts>                                           // predicate
#include <functional>                                         // invoke
#include <ranges>                                             // borrowed_iterator_t, empty, end
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::replace_if(r, pred, new_value): pred asked of the bool a replacement changes; all filled if so.
template<bits::detail::writable_bools R, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_replace_if(R&& r, Pred pred, bool new_value)
        -> std::ranges::borrowed_iterator_t<R>
{
        if (not std::ranges::empty(r) and static_cast<bool>(std::invoke(pred, not new_value))) {
                bits::detail::fill_bools(r, new_value);
        }
        return std::ranges::borrowed_iterator_t<R>(std::ranges::end(r));
}

// std::ranges::replace_if(first, last, pred, new_value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Pred>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>> and std::predicate<Pred&, bool>
constexpr auto bit_replace_if(I first, S last, Pred pred, bool new_value)
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_replace_if(w, std::move(pred), new_value));
}

} // namespace xstd::ranges

namespace xstd {

// std::replace_if(first, last, pred, new_value).
template<bits::detail::bool_iterator I, class Pred>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>> and std::predicate<Pred&, bool>
constexpr auto bit_replace_if(I first, I last, Pred pred, bool new_value)
        -> void
{
        xstd::ranges::bit_replace_if(first, last, std::move(pred), new_value);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_IF_HPP
