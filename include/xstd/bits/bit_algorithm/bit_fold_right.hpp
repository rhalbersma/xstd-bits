//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_RIGHT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_RIGHT_HPP

#include <xstd/bits/bit_algorithm/detail/fold.hpp>            // fold, right_fold_t, right_foldable
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <ranges>                                             // range_value_t
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::fold_right(r, init, f), from the end: f takes each key or bool by value and the fold so far.
template<class R, class T, class F>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and bits::detail::right_foldable<F, T, std::ranges::range_value_t<R const>>
[[nodiscard]] constexpr auto bit_fold_right(R&& r, T init, F f)
        -> bits::detail::right_fold_t<F, T, std::ranges::range_value_t<R const>>
{
        return bits::detail::fold<true, bits::detail::right_fold_t<F, T, std::ranges::range_value_t<R const>>>(r, std::move(init), f);
}

// std::ranges::fold_right(first, last, init, f), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class T, class F>
        requires bits::detail::right_foldable<F, T, bool>
[[nodiscard]] constexpr auto bit_fold_right(I first, S last, T init, F f)
        -> bits::detail::right_fold_t<F, T, bool>
{
        auto const w = bits::detail::iterator_window(first, last);
        return xstd::ranges::bit_fold_right(w, std::move(init), std::move(f));
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_RIGHT_HPP
