//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_PARTITION_COPY_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_PARTITION_COPY_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // count_true
#include <xstd/bits/bit_algorithm/detail/fill_out.hpp>        // fill_out
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools
#include <algorithm>                                          // partition_copy_result
#include <ranges>                                             // borrowed_iterator_t, end, size
#include <utility>                                            // pair

namespace xstd::ranges {

// std::ranges::partition_copy(r, out_true, out_false, std::identity()), a block at a time: the ones counted, two fills.
template<bits::detail::reads_bools R, bits::detail::bool_output_iterator O1, bits::detail::bool_output_iterator O2>
constexpr auto bit_partition_copy(R&& r, O1 out_true, O2 out_false) noexcept
        -> std::ranges::partition_copy_result<std::ranges::borrowed_iterator_t<R>, O1, O2>
{
        auto const ones = bits::detail::count_true(r);
        auto const end1 = bits::detail::fill_out(out_true, ones, true);
        auto const end2 = bits::detail::fill_out(out_false, std::ranges::size(r) - ones, false);
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), end1, end2};
}

// std::ranges::partition_copy(first, last, out_true, out_false, std::identity()), over [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, bits::detail::bool_output_iterator O1, bits::detail::bool_output_iterator O2>
constexpr auto bit_partition_copy(I first, S last, O1 out_true, O2 out_false) noexcept
        -> std::ranges::partition_copy_result<I, O1, O2>
{
        auto w                      = bits::detail::iterator_window(first, last);
        auto const [in, end1, end2] = xstd::ranges::bit_partition_copy(w, out_true, out_false);
        return {bits::detail::rebased(first, in), end1, end2};
}

} // namespace xstd::ranges

namespace xstd {

// std::partition_copy(first, last, out_true, out_false, std::identity()): the ends of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O1, bits::detail::bool_output_iterator O2>
constexpr auto bit_partition_copy(I first, I last, O1 out_true, O2 out_false) noexcept
        -> std::pair<O1, O2>
{
        auto const [in, end1, end2] = xstd::ranges::bit_partition_copy(first, last, out_true, out_false);
        return {end1, end2};
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_PARTITION_COPY_HPP
