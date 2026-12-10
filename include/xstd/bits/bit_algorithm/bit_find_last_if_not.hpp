//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FIND_LAST_IF_NOT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FIND_LAST_IF_NOT_HPP

#include <xstd/bits/bit_algorithm/detail/find_if.hpp>         // find_if_iterator
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <concepts>                                           // predicate
#include <functional>                                         // invoke
#include <ranges>                                             // borrowed_subrange_t, end, range_value_t, subrange
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::find_last_if_not(r, pred), from the end: the last key or bool that pred refuses, to the end.
template<class R, class Pred>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and std::predicate<Pred&, std::ranges::range_value_t<R>>
[[nodiscard]] constexpr auto bit_find_last_if_not(R&& r, Pred pred)
        -> std::ranges::borrowed_subrange_t<R>
{
        auto not_pred = [&pred](std::ranges::range_value_t<R> x) -> bool { return not std::invoke(pred, x); };
        auto const i  = bits::detail::find_if_iterator<true>(r, not_pred);
        return {i, std::ranges::end(r)};
}

// std::ranges::find_last_if_not(first, last, pred), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_find_last_if_not(I first, S last, Pred pred)
        -> std::ranges::subrange<I>
{
        auto w              = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_find_last_if_not(w, std::move(pred));
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FIND_LAST_IF_NOT_HPP
