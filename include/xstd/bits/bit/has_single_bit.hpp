//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_HAS_SINGLE_BIT_HPP
#define XSTD_BITS_BIT_HAS_SINGLE_BIT_HPP

#include <xstd/bits/detail/ownership.hpp>          // owner, storage_access
#include <xstd/ints/bit/has_single_bit.hpp>        // IWYU pragma: export; has_single_bit
#include <xstd/ints/bit/ranges/has_single_bit.hpp> // ranges::has_single_bit

// [bit.pow.two]'s has_single_bit over one owner, of any width, beside xstd-ints' over one integer.
namespace xstd {

// Exactly one position set, the blocks read as one wide integer.
template<class T>
        requires bits::detail::owner<T>
[[nodiscard]] constexpr auto has_single_bit(T const& x) noexcept
        -> bool
{
        return xstd::ranges::has_single_bit(bits::detail::storage_access::bits(x).blocks());
}

} // namespace xstd

#endif // XSTD_BITS_BIT_HAS_SINGLE_BIT_HPP
