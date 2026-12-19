//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FILL_OUT_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FILL_OUT_HPP

#include <xstd/bits/detail/iterator_concepts.hpp> // bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>         // storage_access
#include <cstddef>                                // ptrdiff_t, size_t

namespace xstd::bits::detail {

// The n positions from out set to value, a block at a time, and the iterator past them.
template<bool_output_iterator O>
constexpr auto fill_out(O out, std::size_t n, bool value) noexcept
        -> O
{
        storage_access::iterated_bits(out).set(storage_access::position(out), n, value);
        return out + static_cast<std::ptrdiff_t>(n);
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FILL_OUT_HPP
