//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_RIGHT_LAST_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_RIGHT_LAST_HPP

#include <xstd/bits/bit_algorithm/detail/fold.hpp>            // fold_first, right_fold_t, right_foldable
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <optional>                                           // optional
#include <ranges>                                             // range_value_t
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::fold_right_last(r, f), bit_fold_right from the last element, or nothing over an empty range.
template<class R, class F>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and bits::detail::right_foldable<F, std::ranges::range_value_t<R const>, std::ranges::range_value_t<R const>>
[[nodiscard]] constexpr auto bit_fold_right_last(R&& r, F f)
        -> std::optional<bits::detail::right_fold_t<F, std::ranges::range_value_t<R const>, std::ranges::range_value_t<R const>>>
{
        return bits::detail::fold_first<true, bits::detail::right_fold_t<F, std::ranges::range_value_t<R const>, std::ranges::range_value_t<R const>>>(r, f);
}

// std::ranges::fold_right_last(first, last, f), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class F>
        requires bits::detail::right_foldable<F, bool, bool>
[[nodiscard]] constexpr auto bit_fold_right_last(I first, S last, F f)
        -> std::optional<bits::detail::right_fold_t<F, bool, bool>>
{
        auto const w = bits::detail::iterator_window(first, last);
        return xstd::ranges::bit_fold_right_last(w, std::move(f));
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_RIGHT_LAST_HPP
