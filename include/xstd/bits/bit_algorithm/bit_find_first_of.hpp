//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FIND_FIRST_OF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FIND_FIRST_OF_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp>           // all_true, any_true
#include <xstd/bits/bit_algorithm/detail/find.hpp>            // find_value
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::find_first_of(r1, r2), a block at a time: r2 holds at most the two values, and r1 is searched for those.
template<bits::detail::reads_bools R1, bits::detail::reads_bools R2>
[[nodiscard]] constexpr auto bit_find_first_of(R1&& r1, R2 const& r2) noexcept
        -> std::ranges::borrowed_iterator_t<R1>
{
        using result_type    = std::ranges::borrowed_iterator_t<R1>;
        auto const has_true  = bits::detail::any_true(r2);
        auto const has_false = not bits::detail::all_true(r2);
        if (has_true == has_false) {
                return has_true ? result_type(std::ranges::begin(r1)) : result_type(std::ranges::end(r1));
        }
        auto const i = bits::detail::find_value(bits::detail::storage_access::bits(r1), bits::detail::first_position(r1), std::ranges::size(r1), has_true);
        return result_type(std::ranges::begin(r1) + static_cast<std::ptrdiff_t>(i));
}

// std::ranges::find_first_of(first1, last1, first2, last2), over both pairs' positions as windows.
template<bits::detail::bool_iterator I1, bits::detail::bool_sentinel_for<I1> S1, bits::detail::bool_iterator I2, bits::detail::bool_sentinel_for<I2> S2>
[[nodiscard]] constexpr auto bit_find_first_of(I1 first1, S1 last1, I2 first2, S2 last2) noexcept
        -> I1
{
        auto w1 = bits::detail::iterator_window(first1, last1);
        return bits::detail::rebased(first1, xstd::ranges::bit_find_first_of(w1, bits::detail::iterator_window(first2, last2)));
}

} // namespace xstd::ranges

namespace xstd {

// std::find_first_of(first1, last1, first2, last2).
template<bits::detail::bool_iterator I1, bits::detail::bool_iterator I2>
[[nodiscard]] constexpr auto bit_find_first_of(I1 first1, I1 last1, I2 first2, I2 last2) noexcept
        -> I1
{
        return xstd::ranges::bit_find_first_of(first1, last1, first2, last2);
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FIND_FIRST_OF_HPP
