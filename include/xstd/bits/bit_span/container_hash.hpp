//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_SPAN_CONTAINER_HASH_HPP
#define XSTD_BITS_BIT_SPAN_CONTAINER_HASH_HPP

#include <xstd/bits/bit_span/detail/bit_span.hpp>    // bit_span
#include <xstd/bits/bit_span/detail/bit_subspan.hpp> // bit_subspan
#include <boost/container_hash/is_range.hpp>         // is_range
#include <boost/container_hash/is_tuple_like.hpp>    // is_tuple_like
#include <cstddef>                                   // size_t
#include <type_traits>                               // false_type

namespace boost::container_hash {

template<class Blocks, std::size_t N>
struct is_range<xstd::bit_span<Blocks, N>> : std::false_type
{};

template<class Blocks, std::size_t N>
struct is_tuple_like<xstd::bit_span<Blocks, N>> : std::false_type
{};

} // namespace boost::container_hash

namespace boost::container_hash {

template<class Blocks, std::size_t Extent, std::size_t N>
struct is_range<xstd::bit_subspan<Blocks, Extent, N>> : std::false_type
{};

template<class Blocks, std::size_t Extent, std::size_t N>
struct is_tuple_like<xstd::bit_subspan<Blocks, Extent, N>> : std::false_type
{};

} // namespace boost::container_hash

#endif // XSTD_BITS_BIT_SPAN_CONTAINER_HASH_HPP
