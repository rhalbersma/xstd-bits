//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FOR_EACH_N_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FOR_EACH_N_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/bit_algorithm/detail/walk.hpp>            // walk
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <algorithm>                                          // for_each_n_result
#include <concepts>                                           // invocable
#include <iterator>                                           // iter_difference_t
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::for_each_n(first, n, f), a block at a time: f takes each of the n bools from first by value, in order.
template<bits::detail::bool_iterator I, class F>
        requires std::invocable<F&, bool>
constexpr auto bit_for_each_n(I first, std::iter_difference_t<I> n, F f)
        -> std::ranges::for_each_n_result<I, F>
{
        auto const last = first + n;
        bits::detail::walk<false>(bits::detail::iterator_window(first, last), f);
        return {last, std::move(f)};
}

} // namespace xstd::ranges

namespace xstd {

// std::for_each_n(first, n, f): the iterator n past first.
template<bits::detail::bool_iterator I, class Size, class F>
        requires std::invocable<F&, bool>
constexpr auto bit_for_each_n(I first, Size n, F f)
        -> I
{
        return xstd::ranges::bit_for_each_n(first, static_cast<std::iter_difference_t<I>>(n), std::move(f)).in;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FOR_EACH_N_HPP
