//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_PARTIAL_SORT_COPY_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_PARTIAL_SORT_COPY_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // count_true
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, iterator_window_t, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position, writable_bools
#include <algorithm>                                          // min, partial_sort_copy_result
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::partial_sort_copy(r, result), a block at a time: the least of r fill result, its falses before its trues.
template<bits::detail::reads_bools R1, bits::detail::writable_bools R2>
constexpr auto bit_partial_sort_copy(R1&& r, R2&& result) noexcept
        -> std::ranges::partial_sort_copy_result<std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>>
{
        auto const n     = std::ranges::size(r);
        auto const k     = std::min(n, std::ranges::size(result));
        auto const zeros = std::min(k, n - bits::detail::count_true(r));
        auto const first = bits::detail::first_position(result);
        bits::detail::storage_access::bits(result).set(first, zeros, false);
        bits::detail::storage_access::bits(result).set(first + zeros, k - zeros, true);
        return {std::ranges::borrowed_iterator_t<R1>(std::ranges::end(r)), std::ranges::borrowed_iterator_t<R2>(std::ranges::begin(result) + static_cast<std::ptrdiff_t>(k))};
}

// std::ranges::partial_sort_copy(first, last, result_first, result_last), over each pair of iterators as a window.
template<bits::detail::bool_iterator I1, bits::detail::bool_sentinel_for<I1> S1, bits::detail::bool_iterator I2, bits::detail::bool_sentinel_for<I2> S2>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I2>>
constexpr auto bit_partial_sort_copy(I1 first, S1 last, I2 result_first, S2 result_last) noexcept
        -> std::ranges::partial_sort_copy_result<I1, I2>
{
        auto w1              = bits::detail::iterator_window(first, last);
        auto w2              = bits::detail::iterator_window(result_first, result_last);
        auto const [in, out] = xstd::ranges::bit_partial_sort_copy(w1, w2);
        return {bits::detail::rebased(first, in), bits::detail::rebased(result_first, out)};
}

} // namespace xstd::ranges

namespace xstd {

// std::partial_sort_copy(first, last, result_first, result_last): the end of what was written.
template<bits::detail::bool_iterator I1, bits::detail::bool_iterator I2>
        requires bits::detail::writable_bools<bits::detail::iterator_window_t<I2>>
constexpr auto bit_partial_sort_copy(I1 first, I1 last, I2 result_first, I2 result_last) noexcept
        -> I2
{
        return xstd::ranges::bit_partial_sort_copy(first, last, result_first, result_last).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_PARTIAL_SORT_COPY_HPP
