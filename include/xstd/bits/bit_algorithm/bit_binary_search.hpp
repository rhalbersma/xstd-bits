//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_BINARY_SEARCH_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_BINARY_SEARCH_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, size

namespace xstd::ranges {

// std::ranges::binary_search(r, value) of sorted bools: a false leads them, a true ends them.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_binary_search(R const& r, bool value) noexcept
        -> bool
{
        auto const n = std::ranges::size(r);
        if (n == 0UZ) {
                return false;
        }
        return static_cast<bool>(std::ranges::begin(r)[static_cast<std::ptrdiff_t>(value ? n - 1UZ : 0UZ)]) == value;
}

// std::ranges::binary_search(first, last, value) of sorted bools, over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_binary_search(I first, S last, bool value) noexcept
        -> bool
{
        return xstd::ranges::bit_binary_search(bits::detail::iterator_window(first, last), value);
}

} // namespace xstd::ranges

namespace xstd {

// std::binary_search(first, last, value) of sorted bools.
template<bits::detail::bool_iterator I>
[[nodiscard]] constexpr auto bit_binary_search(I first, I last, bool value) noexcept
        -> bool
{
        return xstd::ranges::bit_binary_search(first, last, value);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_BINARY_SEARCH_HPP
