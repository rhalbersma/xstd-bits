//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_SET_COMPLEMENT_HPP
#define XSTD_BITS_BIT_SET_COMPLEMENT_HPP

#include <xstd/bits/bit_set/detail/set_adaptor.hpp> // complement

namespace xstd {

// The keys at the first n positions that a set does not hold, by its qualified name; ADL finds it too.
using bits::detail::complement;

} // namespace xstd

#endif // XSTD_BITS_BIT_SET_COMPLEMENT_HPP
