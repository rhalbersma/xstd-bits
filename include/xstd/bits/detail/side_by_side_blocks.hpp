//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_SIDE_BY_SIDE_BLOCKS_HPP
#define XSTD_BITS_DETAIL_SIDE_BY_SIDE_BLOCKS_HPP

#include <concepts> // same_as

namespace xstd::bits::detail {

// A storage of one or two blocks by its type, which two reads at any position cover and compilers inline as such.
template<class Bits>
concept one_or_two_blocks = Bits::has_static_size and Bits::static_num_blocks <= 2;

// Storages whose stored blocks one loop can walk side by side, and long enough for a loop to pay.
template<class X, class... Ys>
concept side_by_side_blocks = requires (X const& x) { x.blocks(); } and (not one_or_two_blocks<X>) and (... and (std::same_as<typename X::block_type, typename Ys::block_type> and requires (Ys const& y) { y.blocks(); } and not one_or_two_blocks<Ys>));

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_SIDE_BY_SIDE_BLOCKS_HPP
