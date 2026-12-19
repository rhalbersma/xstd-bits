//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FILL_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FILL_HPP

#include <xstd/bits/detail/ownership.hpp>        // storage_access
#include <xstd/bits/detail/sequence_storage.hpp> // first_position, whole_sequence, writable_bools
#include <ranges>                                // size

namespace xstd::bits::detail {

// Every position of r set to value, a block at a time: a whole sequence's every block, a window's masked at its ends.
template<writable_bools R>
constexpr auto fill_bools(R&& r, bool value) noexcept
        -> void
{
        if constexpr (whole_sequence<R>) {
                storage_access::bits(r).fill(value);
        } else {
                storage_access::bits(r).set(first_position(r), std::ranges::size(r), value);
        }
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FILL_HPP
