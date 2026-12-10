//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_DISJOINT_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_DISJOINT_HPP

#include <xstd/bits/bit_algorithm/detail/bit_intersects.hpp> // bit_intersects
#include <xstd/bits/bit_algorithm/detail/key_window.hpp>     // key_sentinel_for, same_key_iterators
#include <xstd/bits/detail/comparable_readings.hpp>          // comparable_readings
#include <xstd/bits/detail/iterator_concepts.hpp>            // key_iterator
#include <xstd/bits/detail/ownership.hpp>                    // reads_keys
#include <concepts>                                          // same_as
#include <type_traits>                                       // remove_cvref_t, type_identity_t

namespace xstd::ranges {

// Whether std::ranges::set_intersection(s1, s2) would be empty, a block at a time; s2 converts to s1's type.
template<bits::detail::reads_keys S>
[[nodiscard]] constexpr auto bit_disjoint(S const& s1, std::type_identity_t<S> const& s2) noexcept
        -> bool
{
        return not xstd::ranges::bit_intersects(s1, s2);
}

// Whether std::ranges::set_intersection(s1, s2) would be empty, across block types and storages of one width.
template<bits::detail::reads_keys S1, bits::detail::reads_keys S2>
        requires bits::detail::comparable_readings<S1, S2> and (not std::same_as<std::remove_cvref_t<S1>, std::remove_cvref_t<S2>>)
[[nodiscard]] constexpr auto bit_disjoint(S1 const& s1, S2 const& s2) noexcept
        -> bool
{
        return not xstd::ranges::bit_intersects(s1, s2);
}

// Whether std::ranges::set_intersection(first1, last1, first2, last2) would be empty, a word at a time.
template<bits::detail::key_iterator I1, bits::detail::key_sentinel_for<I1> S1, bits::detail::key_iterator I2, bits::detail::key_sentinel_for<I2> S2>
        requires bits::detail::same_key_iterators<I1, I2>
[[nodiscard]] constexpr auto bit_disjoint(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> bool
{
        return not xstd::ranges::bit_intersects(first1, last1, first2, last2);
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_DISJOINT_HPP
