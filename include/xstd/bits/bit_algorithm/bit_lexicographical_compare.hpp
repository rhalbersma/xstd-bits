//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_LEXICOGRAPHICAL_COMPARE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_LEXICOGRAPHICAL_COMPARE_HPP

#include <xstd/bits/bit_algorithm/detail/bit_lexicographical_compare_three_way.hpp> // bit_lexicographical_compare_three_way
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp>                       // bool_sentinel_for
#include <xstd/bits/bit_algorithm/detail/key_window.hpp>                            // key_sentinel_for, same_key_iterators
#include <xstd/bits/detail/comparable_readings.hpp>                                 // comparable_readings
#include <xstd/bits/detail/iterator_concepts.hpp>                                   // bool_iterator, key_iterator

namespace xstd::ranges {

// std::ranges::lexicographical_compare(r1, r2): whether the three-way comparison of the two answers less.
template<class R1, class R2>
        requires bits::detail::comparable_readings<R1, R2>
[[nodiscard]] constexpr auto bit_lexicographical_compare(R1 const& r1, R2 const& r2) noexcept
        -> bool
{
        return xstd::ranges::bit_lexicographical_compare_three_way(r1, r2) < 0;
}

// std::ranges::lexicographical_compare(first1, last1, first2, last2), over both pairs' positions as windows.
template<bits::detail::bool_iterator I1, bits::detail::bool_sentinel_for<I1> S1, bits::detail::bool_iterator I2, bits::detail::bool_sentinel_for<I2> S2>
[[nodiscard]] constexpr auto bit_lexicographical_compare(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> bool
{
        return xstd::ranges::bit_lexicographical_compare_three_way(first1, last1, first2, last2) < 0;
}

// std::ranges::lexicographical_compare(first1, last1, first2, last2) over two ranges of keys in the order they share.
template<bits::detail::key_iterator I1, bits::detail::key_sentinel_for<I1> S1, bits::detail::key_iterator I2, bits::detail::key_sentinel_for<I2> S2>
        requires bits::detail::same_key_iterators<I1, I2>
[[nodiscard]] constexpr auto bit_lexicographical_compare(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> bool
{
        return xstd::ranges::bit_lexicographical_compare_three_way(first1, last1, first2, last2) < 0;
}

} // namespace xstd::ranges

namespace xstd {

// std::lexicographical_compare(first1, last1, first2, last2).
template<bits::detail::bool_iterator I1, bits::detail::bool_iterator I2>
[[nodiscard]] constexpr auto bit_lexicographical_compare(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
        -> bool
{
        return xstd::ranges::bit_lexicographical_compare(first1, last1, first2, last2);
}

// std::lexicographical_compare(first1, last1, first2, last2) over two ranges of keys.
template<bits::detail::key_iterator I1, bits::detail::key_iterator I2>
        requires bits::detail::same_key_iterators<I1, I2>
[[nodiscard]] constexpr auto bit_lexicographical_compare(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
        -> bool
{
        return xstd::ranges::bit_lexicographical_compare(first1, last1, first2, last2);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_LEXICOGRAPHICAL_COMPARE_HPP
