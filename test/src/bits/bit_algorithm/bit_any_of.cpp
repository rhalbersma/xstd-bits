//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>           // agrees_through_iterators, for_each_window, patterned
#include <xstd/bits/bit_algorithm/bit_any_of.hpp> // bit_any_of
#include <xstd/bits/bit_array.hpp>                // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>    // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>        // bit_span
#include <xstd/bits/bit_vector.hpp>               // bit_vector
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                              // any_of
#include <cstddef>                                // size_t
#include <cstdint>                                // uint8_t
#include <functional>                             // identity
#include <ranges>                                 // iterator_t
#include <vector>                                 // vector

BOOST_AUTO_TEST_SUITE(BitAnyOf)

namespace {

template<class I>
concept any_of_between = requires (I i) { xstd::ranges::bit_any_of(i, i); xstd::bit_any_of(i, i); };

template<class R>
concept quantifiable = requires (R const& r) { xstd::ranges::bit_any_of(r); };

// The algorithm and std::ranges::any_of with the identity predicate, on one sequence.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        return xstd::ranges::bit_any_of(r) == std::ranges::any_of(r, std::identity());
}

} // namespace

// Empty, clear, full, one position set at either end, and a pattern: across a block boundary and an exact block.
BOOST_AUTO_TEST_CASE(AgreesWithRangesOverOwnersAndViews)
{
        for (auto const n : {0UZ, 1UZ, 7UZ, 8UZ, 9UZ, 64UZ, 65UZ, 130UZ}) {
                auto first = xstd::bit_vector(n);
                auto last  = xstd::bit_vector(n);
                if (n != 0UZ) {
                        first[0]      = true;
                        last[n - 1UZ] = true;
                }
                BOOST_CHECK(agrees(xstd::bit_vector(n)));
                BOOST_CHECK(agrees(xstd::bit_vector(n, true)));
                BOOST_CHECK(agrees(first) and agrees(last));
                BOOST_CHECK(agrees(test::algorithm::patterned(xstd::bit_vector(n))));
                BOOST_CHECK(agrees(xstd::bit_span(last)));
        }
        static_assert(xstd::ranges::bit_any_of(xstd::bit_array<0>()) == false);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// A window asks its own positions alone, at every offset and length across two narrow blocks, full or patterned.
BOOST_AUTO_TEST_CASE(AWindowAsksItsOwnPositions)
{
        auto wrong      = 0;
        auto const asks = [&]<std::size_t N>(xstd::basic_bit_array<std::uint8_t, N> full) -> void {
                full.fill(true);
                for (auto const& a : {test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, N>()), full}) {
                        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees(w)); });
                }
        };
        // Width 21 ends no window on a block boundary; width 16 ends many there, the last on the storage's own end.
        asks(xstd::basic_bit_array<std::uint8_t, 21>());
        asks(xstd::basic_bit_array<std::uint8_t, 16>());
        BOOST_CHECK_EQUAL(wrong, 0);
}

// The one true in the last whole block of a window that starts past the storage's first, and one just before the window.
BOOST_AUTO_TEST_CASE(AWindowFindsATrueInItsLastWholeBlock)
{
        constexpr auto asks = [](std::size_t held) -> bool {
                auto a  = xstd::basic_bit_array<std::uint8_t, 40>();
                a[held] = true;
                return xstd::ranges::bit_any_of(xstd::bit_span(a).subspan(9UZ));
        };
        static_assert(asks(24UZ) and not asks(8UZ));
        BOOST_CHECK(asks(24UZ) and not asks(8UZ));
}

// In a constant expression, and over bools of ours alone.
BOOST_AUTO_TEST_CASE(AsksOurSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())));
        static_assert(quantifiable<xstd::bit_array<8>> and not quantifiable<std::vector<bool>> and not quantifiable<xstd::bit_fixed_set<8>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::any_of(first, last) and as std::any_of, at every offset and length.
BOOST_AUTO_TEST_CASE(AnyOfBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                return xstd::ranges::bit_any_of(first, last) == xstd::ranges::bit_any_of(w) and xstd::bit_any_of(first, last) == xstd::ranges::bit_any_of(w);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(any_of_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not any_of_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
