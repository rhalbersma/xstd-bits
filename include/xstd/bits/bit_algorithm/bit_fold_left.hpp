//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_LEFT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_LEFT_HPP

#include <xstd/bits/bit_algorithm/detail/fold.hpp>            // fold, left_fold_t, left_foldable
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <ranges>                                             // range_value_t
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::fold_left(r, init, f), a block at a time: f takes the fold so far and each key or bool by value.
template<class R, class T, class F>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and bits::detail::left_foldable<F, T, std::ranges::range_value_t<R const>>
[[nodiscard]] constexpr auto bit_fold_left(R&& r, T init, F f)
        -> bits::detail::left_fold_t<F, T, std::ranges::range_value_t<R const>>
{
        return bits::detail::fold<false, bits::detail::left_fold_t<F, T, std::ranges::range_value_t<R const>>>(r, std::move(init), f);
}

// std::ranges::fold_left(first, last, init, f), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class T, class F>
        requires bits::detail::left_foldable<F, T, bool>
[[nodiscard]] constexpr auto bit_fold_left(I first, S last, T init, F f)
        -> bits::detail::left_fold_t<F, T, bool>
{
        auto const w = bits::detail::iterator_window(first, last);
        return xstd::ranges::bit_fold_left(w, std::move(init), std::move(f));
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_LEFT_HPP
