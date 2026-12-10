//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_LEFT_FIRST_WITH_ITER_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_LEFT_FIRST_WITH_ITER_HPP

#include <xstd/bits/bit_algorithm/detail/fold.hpp>            // fold_first, left_fold_t, left_foldable
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <algorithm>                                          // fold_left_first_with_iter_result
#include <optional>                                           // optional
#include <ranges>                                             // borrowed_iterator_t, end, range_value_t
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::fold_left_first_with_iter(r, f), bit_fold_left_first, with the end of r beside the fold.
template<class R, class F>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and bits::detail::left_foldable<F, std::ranges::range_value_t<R const>, std::ranges::range_value_t<R const>>
[[nodiscard]] constexpr auto bit_fold_left_first_with_iter(R&& r, F f)
        -> std::ranges::fold_left_first_with_iter_result<std::ranges::borrowed_iterator_t<R>, std::optional<bits::detail::left_fold_t<F, std::ranges::range_value_t<R const>, std::ranges::range_value_t<R const>>>>
{
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), bits::detail::fold_first<false, bits::detail::left_fold_t<F, std::ranges::range_value_t<R const>, std::ranges::range_value_t<R const>>>(r, f)};
}

// std::ranges::fold_left_first_with_iter(first, last, f), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class F>
        requires bits::detail::left_foldable<F, bool, bool>
[[nodiscard]] constexpr auto bit_fold_left_first_with_iter(I first, S last, F f)
        -> std::ranges::fold_left_first_with_iter_result<I, std::optional<bits::detail::left_fold_t<F, bool, bool>>>
{
        auto w           = bits::detail::iterator_window(first, last);
        auto [in, value] = xstd::ranges::bit_fold_left_first_with_iter(w, std::move(f));
        return {bits::detail::rebased(first, in), std::move(value)};
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FOLD_LEFT_FIRST_WITH_ITER_HPP
