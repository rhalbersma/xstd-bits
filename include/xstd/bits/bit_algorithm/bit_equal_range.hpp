//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_EQUAL_RANGE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_EQUAL_RANGE_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp>            // find_sorted_value
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_subrange_t, end, size, subrange
#include <utility>                                            // pair

namespace xstd::ranges {

// std::ranges::equal_range(r, value) of sorted bools, split at the first true: the falses before it, the trues after.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_equal_range(R&& r, bool value) noexcept
        -> std::ranges::borrowed_subrange_t<R>
{
        auto const first_true = std::ranges::begin(r) + static_cast<std::ptrdiff_t>(bits::detail::find_sorted_value(bits::detail::storage_access::bits(r), bits::detail::first_position(r), std::ranges::size(r), true));
        if (value) {
                return std::ranges::borrowed_subrange_t<R>(first_true, std::ranges::end(r));
        }
        return std::ranges::borrowed_subrange_t<R>(std::ranges::begin(r), first_true);
}

// std::ranges::equal_range(first, last, value) of sorted bools, over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_equal_range(I first, S last, bool value) noexcept
        -> std::ranges::subrange<I>
{
        auto w              = bits::detail::iterator_window(first, last);
        auto const [lo, hi] = xstd::ranges::bit_equal_range(w, value);
        return {bits::detail::rebased(first, lo), bits::detail::rebased(first, hi)};
}

} // namespace xstd::ranges

namespace xstd {

// std::equal_range(first, last, value) of sorted bools: the bounds as a pair.
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_equal_range(I first, I last, bool value) noexcept
        -> std::pair<I, I>
{
        auto const [lo, hi] = xstd::ranges::bit_equal_range(first, last, value);
        return {lo, hi};
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_EQUAL_RANGE_HPP
