//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_CONTAINS_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_CONTAINS_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // all_true, any_true
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools

namespace xstd::ranges {

// std::ranges::contains(r, value), a block at a time: any one for true, and anything short of all ones for false.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_contains(R const& r, bool value) noexcept
        -> bool
{
        return value ? bits::detail::any_true(r) : not bits::detail::all_true(r);
}

// std::ranges::contains(first, last, value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S>
[[nodiscard]] constexpr auto bit_contains(I first, S last, bool value) noexcept
        -> bool
{
        return xstd::ranges::bit_contains(bits::detail::iterator_window(first, last), value);
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_CONTAINS_HPP
