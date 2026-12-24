//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_LOWER_BOUND_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_LOWER_BOUND_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp>            // find_sorted_value
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_iterator_t, size

namespace xstd::ranges {

// std::ranges::lower_bound(r, value) of sorted bools, where value begins: the first position for false, the first true for true.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_lower_bound(R&& r, bool value) noexcept
        -> std::ranges::borrowed_iterator_t<R>
{
        auto const n          = std::ranges::size(r);
        auto const first_true = bits::detail::find_sorted_value(bits::detail::storage_access::bits(r), bits::detail::first_position(r), n, true);
        return std::ranges::borrowed_iterator_t<R>(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(value ? first_true : 0UZ));
}

// std::ranges::lower_bound(first, last, value) of sorted bools, over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_lower_bound(I first, S last, bool value) noexcept
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_lower_bound(w, value));
}

} // namespace xstd::ranges

namespace xstd {

// std::lower_bound(first, last, value) of sorted bools: the first position not less than value.
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_lower_bound(I first, I last, bool value) noexcept
        -> I
{
        return xstd::ranges::bit_lower_bound(first, last, value);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_LOWER_BOUND_HPP
