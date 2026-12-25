//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef TEST_BLOCK_TYPES_HPP
#define TEST_BLOCK_TYPES_HPP

#include <test/detail/expand.hpp>                  // expand
#include <test/ext_int128.hpp>                     // TEST_HAS_ABSL_INT128, TEST_HAS_BOOST_INT128, uint128
#include <test/uint128.hpp>                        // TEST_HAS_UINT128, uint128
#include <xstd/ints/bit.hpp>                       // countl_zero, countr_zero, popcount
#include <xstd/ints/concepts/unsigned_integer.hpp> // unsigned_integer
#include <xstd/ints/limits.hpp>                    // numeric_limits
#include <cstddef>                                 // size_t
#include <cstdint>                                 // uint8_t, uint16_t, uint32_t, uint64_t
#include <tuple>                                   // tuple, tuple_cat
#include <utility>                                 // declval

// The Block models and extents worth instantiating: all three containers take <class Block, size_t N>.
namespace test {

// What the containers require of a Block: the concept they constrain on and the three intrin functions.
template<class Block>
concept block_basis =
        xstd::unsigned_integer<Block> and
        requires (Block x) {
                xstd::countl_zero(x);
                xstd::countr_zero(x);
                xstd::popcount(x);
        };

// Each flag held to the basis it claims.
static_assert(not(has_uint128 and has_msvc_int128));

#ifdef TEST_HAS_UINT128

static_assert(block_basis<xstd::uint128>);

#endif
#ifdef TEST_HAS_MSVC_INT128

static_assert(block_basis<xstd::uint128>);

#endif
#ifdef TEST_HAS_ABSL_INT128

static_assert(block_basis<absl::uint128>);

#endif
#ifdef TEST_HAS_BOOST_INT128

static_assert(block_basis<boost::int128::uint128>);

#endif

template<class Block>
inline constexpr auto digits_v = static_cast<std::size_t>(xstd::numeric_limits<Block>::digits);

// Every Block the library is instantiated over; xstd::uint128 rides on <bit>.
using block_types = std::tuple<std::uint8_t, std::uint16_t, std::uint32_t, std::uint64_t
#ifdef TEST_HAS_UINT128

                               ,
                               xstd::uint128

#endif
                               >;

// The Blocks narrow enough to straddle block boundaries exhaustively; a bit-precise unsigned _BitInt(4) belongs here.
using narrow_block_types = std::tuple<std::uint8_t>;

// The widest Blocks, which cross a boundary for two reasons the narrow ones cannot cover.
using wide_block_types = decltype(std::tuple_cat(
        std::declval<std::tuple<
#if defined(TEST_HAS_UINT128) || defined(TEST_HAS_MSVC_INT128)

                xstd::uint128

#endif
                >>(),
        std::declval<std::tuple<
#ifdef TEST_HAS_ABSL_INT128

                absl::uint128

#endif
                >>(),
        std::declval<std::tuple<
#ifdef TEST_HAS_BOOST_INT128

                boost::int128::uint128

#endif
                >>()
));

// Every Block at all, the builtins and the integer classes alike, for the suites that pay a static_assert per type.
using all_block_types = decltype(std::tuple_cat(
        std::declval<block_types>(),
        std::declval<std::tuple<
#ifdef TEST_HAS_MSVC_INT128

                xstd::uint128

#endif
                >>(),
        std::declval<std::tuple<
#ifdef TEST_HAS_ABSL_INT128

                absl::uint128

#endif
                >>(),
        std::declval<std::tuple<
#ifdef TEST_HAS_BOOST_INT128

                boost::int128::uint128

#endif
                >>()
));

// One block's worth of extents: empty, a single bit, and exactly one full block -- the same cost at any width.
// The narrowest block and the 128-bit ones, class types among them, for the tests of windows many blocks long.
using long_window_block_types = decltype(std::tuple_cat(std::declval<narrow_block_types>(), std::declval<wide_block_types>()));

template<template<class, std::size_t> class C, class Block>
using in_block_extents = std::tuple<C<Block, 0>, C<Block, 1>, C<Block, digits_v<Block>>>;

// The extents that straddle a block boundary, at the narrowest block type: the arithmetic follows digits.
template<template<class, std::size_t> class C, class Block>
using straddling_extents = std::tuple<C<Block, digits_v<Block> - 1>, C<Block, digits_v<Block> + 1>, C<Block, (2 * digits_v<Block>)-1>, C<Block, 2 * digits_v<Block>>, C<Block, (2 * digits_v<Block>)+1>, C<Block, 3 * digits_v<Block>>>;

// Every block type at the extents it can afford: all within one block, and the narrow ones across boundaries too.
template<template<class, std::size_t> class C>
using graded_extents = decltype(std::tuple_cat(
        std::declval<decltype(detail::expand<C, in_block_extents>(std::declval<block_types>()))>(),
        std::declval<decltype(detail::expand<C, straddling_extents>(std::declval<narrow_block_types>()))>()
));

// The widest Block across block boundaries, for the suites that can afford it.
template<template<class, std::size_t> class C>
using wide_extents = decltype(detail::expand<C, straddling_extents>(std::declval<wide_block_types>()));

} // namespace test

#endif // TEST_BLOCK_TYPES_HPP
