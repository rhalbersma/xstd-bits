//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_MINMAX_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_MINMAX_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp> // all_true, any_true
#include <xstd/bits/detail/ownership.hpp>           // reads_bools
#include <algorithm>                                // minmax_result

namespace xstd::ranges {

// std::ranges::minmax(r) of a non-empty r, a block at a time: whether every bool is true, and whether any is.
template<bits::detail::reads_bools R>
[[nodiscard]] constexpr auto bit_minmax(R const& r) noexcept
        -> std::ranges::minmax_result<bool>
{
        return {bits::detail::all_true(r), bits::detail::any_true(r)};
}

} // namespace xstd::ranges

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_MINMAX_HPP
