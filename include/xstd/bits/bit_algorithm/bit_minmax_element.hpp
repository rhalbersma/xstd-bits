//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_MINMAX_ELEMENT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_MINMAX_ELEMENT_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp>            // find_last_value, find_value
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <algorithm>                                          // minmax_element_result
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, size
#include <utility>                                            // pair

namespace xstd::ranges {

// std::ranges::minmax_element(r), a block at a time: the first false and the last true, or the first and the last bool.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_minmax_element(R&& r) noexcept
        -> std::ranges::minmax_element_result<std::ranges::borrowed_iterator_t<R>>
{
        using I      = std::ranges::borrowed_iterator_t<R>;
        auto const n = std::ranges::size(r);
        if (n == 0UZ) {
                return {I(std::ranges::end(r)), I(std::ranges::end(r))};
        }
        auto const& c    = bits::detail::storage_access::bits(r);
        auto const first = bits::detail::first_position(r);
        auto const zero  = bits::detail::find_value(c, first, n, false);
        auto const one   = bits::detail::find_last_value(c, first, n, true);
        auto const at    = [&](std::size_t i) -> I { return I(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(i)); };
        return {at(zero == n ? 0UZ : zero), at(one == n ? n - 1UZ : one)};
}

// std::ranges::minmax_element(first, last), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_minmax_element(I first, S last) noexcept
        -> std::ranges::minmax_element_result<I>
{
        auto w                = bits::detail::iterator_window(first, last);
        auto const [min, max] = xstd::ranges::bit_minmax_element(w);
        return {bits::detail::rebased(first, min), bits::detail::rebased(first, max)};
}

} // namespace xstd::ranges

namespace xstd {

// std::minmax_element(first, last): the least and the greatest as a pair.
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_minmax_element(I first, I last) noexcept
        -> std::pair<I, I>
{
        auto const [min, max] = xstd::ranges::bit_minmax_element(first, last);
        return {min, max};
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_MINMAX_ELEMENT_HPP
