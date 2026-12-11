//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_MERGE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_MERGE_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // count_true
#include <xstd/bits/bit_algorithm/detail/fill_out.hpp>        // fill_out
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools
#include <algorithm>                                          // merge_result
#include <ranges>                                             // borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::merge(r1, r2, out) of sorted bools, a block at a time: the ones of both counted, then two fills.
template<bits::detail::reads_bools R1, bits::detail::reads_bools R2, bits::detail::bool_output_iterator O>
constexpr auto bit_merge(R1&& r1, R2&& r2, O out) noexcept
        -> std::ranges::merge_result<std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>, O>
{
        auto const ones  = bits::detail::count_true(r1) + bits::detail::count_true(r2);
        auto const zeros = std::ranges::size(r1) + std::ranges::size(r2) - ones;
        auto const end   = bits::detail::fill_out(bits::detail::fill_out(out, zeros, false), ones, true);
        return {std::ranges::borrowed_iterator_t<R1>(std::ranges::end(r1)), std::ranges::borrowed_iterator_t<R2>(std::ranges::end(r2)), end};
}

// std::ranges::merge(first1, last1, first2, last2, out) of sorted bools, over each pair of iterators as a window.
template<bits::detail::bool_iterator I1, bits::detail::bool_sentinel_for<I1> S1, bits::detail::bool_iterator I2, bits::detail::bool_sentinel_for<I2> S2, bits::detail::bool_output_iterator O>
constexpr auto bit_merge(I1 first1, S1 last1, I2 first2, S2 last2, O out) noexcept
        -> std::ranges::merge_result<I1, I2, O>
{
        auto w1                    = bits::detail::iterator_window(first1, last1);
        auto w2                    = bits::detail::iterator_window(first2, last2);
        auto const [in1, in2, end] = xstd::ranges::bit_merge(w1, w2, out);
        return {bits::detail::rebased(first1, in1), bits::detail::rebased(first2, in2), end};
}

} // namespace xstd::ranges

namespace xstd {

// std::merge(first1, last1, first2, last2, out) of sorted bools: the end of what was written.
template<bits::detail::bool_iterator I1, bits::detail::bool_iterator I2, bits::detail::bool_output_iterator O>
constexpr auto bit_merge(I1 first1, I1 last1, I2 first2, I2 last2, O out) noexcept
        -> O
{
        return xstd::ranges::bit_merge(first1, last1, first2, last2, out).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_MERGE_HPP
