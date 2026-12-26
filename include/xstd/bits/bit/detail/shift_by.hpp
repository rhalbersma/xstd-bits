//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_DETAIL_SHIFT_BY_HPP
#define XSTD_BITS_BIT_DETAIL_SHIFT_BY_HPP

#include <xstd/bits/detail/ownership.hpp>        // owner, reads_keys, storage_access
#include <xstd/ints/concepts/signed_integer.hpp> // signed_integer
#include <xstd/ints/cstdlib/uabs.hpp>            // uabs
#include <xstd/ints/limits/numeric_limits.hpp>   // numeric_limits
#include <concepts>                              // same_as
#include <cstddef>                               // size_t
#include <limits>                                // numeric_limits
#include <utility>                               // move

namespace xstd::bits::detail {

template<class X>
concept shiftable_set = owner<X> and reads_keys<X> and requires (X& x, std::size_t n) {
        storage_access::move_up(x, n);
        storage_access::move_down(x, n);
        x.clear();
        { x.max_size() } -> std::same_as<std::size_t>;
};

// The magnitude of a count, saturated at the top of size_t, which no max_size() exceeds.
template<class U>
[[nodiscard]] constexpr auto saturated_size(U magnitude) noexcept
        -> std::size_t
{
        if constexpr (xstd::numeric_limits<U>::digits > std::numeric_limits<std::size_t>::digits) {
                if (magnitude > static_cast<U>(std::numeric_limits<std::size_t>::max())) {
                        return std::numeric_limits<std::size_t>::max();
                }
        }
        return static_cast<std::size_t>(magnitude);
}

// The keys moved n positions one way: a direction fixed at compile time costs a caller only the one shift it makes.
template<bool Upward, class X>
[[nodiscard]] constexpr auto shift_one_way(X x, std::size_t n) noexcept(noexcept(storage_access::move_up(x, n)) and noexcept(storage_access::move_down(x, n)))
        -> X
{
        if (n >= x.max_size()) {
                x.clear();
        } else if constexpr (Upward) {
                storage_access::move_up(x, n);
        } else {
                storage_access::move_down(x, n);
        }
        return x;
}

// A negative count turns the direction, tested against the count alone so that a constant count decides it.
template<bool Upward, class X, class S>
[[nodiscard]] constexpr auto shift_by(X x, S s) noexcept(noexcept(shift_one_way<Upward>(std::move(x), std::size_t{})))
        -> X
{
        auto const n = saturated_size(xstd::uabs(s));
        if constexpr (xstd::signed_integer<S>) {
                if (s < S{0}) {
                        return shift_one_way<not Upward>(std::move(x), n);
                }
        }
        return shift_one_way<Upward>(std::move(x), n);
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_DETAIL_SHIFT_BY_HPP
