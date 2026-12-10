//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/bits/bit_span.hpp>                 // bit_span, bit_subspan
#include <xstd/bits/bit_span/container_hash.hpp>  // IWYU pragma: keep; is_range, is_tuple_like
#include <boost/container_hash/is_range.hpp>      // is_range
#include <boost/container_hash/is_tuple_like.hpp> // is_tuple_like
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END
#include <array>                                  // array
#include <cstddef>                                // size_t
#include <span>                                   // dynamic_extent

BOOST_AUTO_TEST_SUITE(BitSpanContainerHash)

// Neither range nor tuple to Boost, as the owners it views are not, though it has iterators and a static extent.
BOOST_AUTO_TEST_CASE(BoostSeesNeitherRangeNorTuple)
{
        using Blocks = std::array<std::size_t, 2>;
        static_assert(not boost::container_hash::is_range<xstd::bit_span<Blocks>>::value);
        static_assert(not boost::container_hash::is_tuple_like<xstd::bit_span<Blocks>>::value);
        static_assert(not boost::container_hash::is_range<xstd::bit_subspan<Blocks, std::dynamic_extent, 20>>::value);
        static_assert(not boost::container_hash::is_tuple_like<xstd::bit_subspan<Blocks, std::dynamic_extent, 20>>::value);
}

BOOST_AUTO_TEST_SUITE_END
#include <cstddef> // size_t
#include <span>    // dynamic_extent

BOOST_AUTO_TEST_SUITE(BitSpanContainerHash)

// Neither range nor tuple to Boost, as the owners it views are not, though it has iterators and a static extent.
BOOST_AUTO_TEST_CASE(BoostSeesNeitherRangeNorTuple)
{
        static_assert(not boost::container_hash::is_range<xstd::bit_span<std::size_t*, 70>>::value);
        static_assert(not boost::container_hash::is_tuple_like<xstd::bit_span<std::size_t*, 70>>::value);
        static_assert(not boost::container_hash::is_range<xstd::bit_span<std::size_t*, std::dynamic_extent>>::value);
}

BOOST_AUTO_TEST_SUITE_END()
