//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FIND_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FIND_IF_HPP

#include <xstd/bits/bit_algorithm/detail/find_if.hpp>         // find_if_iterator
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <concepts>                                           // predicate
#include <ranges>                                             // borrowed_iterator_t, range_value_t
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::find_if(r, pred), a block at a time: the first key or bool, in the order r iterates, that pred accepts.
template<class R, class Pred>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and std::predicate<Pred&, std::ranges::range_value_t<R>>
[[nodiscard]] constexpr auto bit_find_if(R&& r, Pred pred)
        -> std::ranges::borrowed_iterator_t<R>
{
        return bits::detail::find_if_iterator<false>(r, pred);
}

// std::ranges::find_if(first, last, pred), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_find_if(I first, S last, Pred pred)
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_find_if(w, pred));
}

} // namespace xstd::ranges

namespace xstd {

// std::find_if(first, last, pred).
template<bits::detail::bool_iterator I, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_find_if(I first, I last, Pred pred)
        -> I
{
        return xstd::ranges::bit_find_if(first, last, std::move(pred));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FIND_IF_HPP
