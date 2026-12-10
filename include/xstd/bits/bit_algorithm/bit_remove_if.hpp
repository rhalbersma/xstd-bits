//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_IF_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/bit_algorithm/detail/select.hpp>          // kept_by, keep_bools_in_place
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/sequence_storage.hpp>              // writable_bools
#include <concepts>                                           // predicate
#include <cstddef>                                            // ptrdiff_t
#include <functional>                                         // not_fn
#include <ranges>                                             // begin, borrowed_subrange_t, end, subrange
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::remove_if(r, pred), pred asked of false and of true once each, what it keeps filled in at the front.
template<bits::detail::writable_bools R, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_remove_if(R&& r, Pred pred)
        -> std::ranges::borrowed_subrange_t<R>
{
        auto const kept = bits::detail::keep_bools_in_place(r, bits::detail::kept_by(r, std::not_fn(pred)));
        return std::ranges::borrowed_subrange_t<R>(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(kept), std::ranges::end(r));
}

// std::ranges::remove_if(first, last, pred), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Pred>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>> and std::predicate<Pred&, bool>
constexpr auto bit_remove_if(I first, S last, Pred pred)
        -> std::ranges::subrange<I>
{
        auto w              = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_remove_if(w, std::move(pred));
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::remove_if(first, last, pred): the end of what is kept.
template<bits::detail::bool_iterator I, class Pred>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I>> and std::predicate<Pred&, bool>
constexpr auto bit_remove_if(I first, I last, Pred pred)
        -> I
{
        return xstd::ranges::bit_remove_if(first, last, std::move(pred)).begin();
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_IF_HPP
