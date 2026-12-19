//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_COUNT_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_COUNT_IF_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // count_true
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/bit_algorithm/detail/walk.hpp>            // walk
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys
#include <concepts>                                           // predicate
#include <functional>                                         // invoke
#include <iterator>                                           // iter_difference_t
#include <ranges>                                             // begin, range_difference_t, range_value_t, size
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::count_if(r, pred): over a sequence, pred's answer for each bool weighs the ones and zeros counted.
template<class R, class Pred>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and std::predicate<Pred&, std::ranges::range_value_t<R const>>
[[nodiscard]] constexpr auto bit_count_if(R const& r, Pred pred)
        -> std::ranges::range_difference_t<R const>
{
        using result_type = std::ranges::range_difference_t<R const>;
        if constexpr (bits::detail::reads_keys<R>) {
                auto count = result_type{0};
                auto tally = [&](std::ranges::range_value_t<R const> key) -> void { count += static_cast<result_type>(static_cast<bool>(std::invoke(pred, key))); };
                bits::detail::walk<false>(r, tally);
                return count;
        } else {
                // An equality-preserving pred answers each bool alike, so two calls decide what one per element would.
                auto const n = std::ranges::size(r);
                if (n < 2UZ) {
                        return static_cast<result_type>(n == 1UZ and std::invoke(pred, static_cast<bool>(*std::ranges::begin(r))));
                }
                auto const ones = bits::detail::count_true(r);
                return static_cast<result_type>((std::invoke(pred, true) ? ones : 0UZ) + (std::invoke(pred, false) ? n - ones : 0UZ));
        }
}

// std::ranges::count_if(first, last, pred), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_count_if(I first, S last, Pred pred)
        -> std::iter_difference_t<I>
{
        return static_cast<std::iter_difference_t<I>>(xstd::ranges::bit_count_if(bits::detail::iterator_window(first, last), std::move(pred)));
}

} // namespace xstd::ranges

namespace xstd {

// std::count_if(first, last, pred).
template<bits::detail::bool_iterator I, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_count_if(I first, I last, Pred pred)
        -> std::iter_difference_t<I>
{
        return xstd::ranges::bit_count_if(first, last, std::move(pred));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_COUNT_IF_HPP
