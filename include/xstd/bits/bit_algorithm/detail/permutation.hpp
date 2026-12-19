//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_PERMUTATION_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_PERMUTATION_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp> // find_last_value
#include <cstddef>                                 // size_t

namespace xstd::bits::detail {

// The len bools of c from s stepped to the next arrangement in the order that puts low before high, wrapping at the last.
template<class Bits>
constexpr auto step_permutation(Bits&& c, std::size_t s, std::size_t len, bool low) noexcept
        -> bool
{
        auto const high = not low;
        auto const last = find_last_value(c, s, len, high);
        if (last == len) {
                return false;
        }
        auto const pivot = find_last_value(c, s, last, low);
        if (pivot == last) {
                c.set(s, len - last - 1UZ, low);
                c.set(s + len - last - 1UZ, last + 1UZ, high);
                return false;
        }
        auto const highs = last - pivot;
        auto const lows  = len - last;
        c.set(s + pivot, 1UZ, high);
        c.set(s + pivot + 1UZ, lows, low);
        c.set(s + pivot + 1UZ + lows, highs - 1UZ, high);
        return true;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_PERMUTATION_HPP
