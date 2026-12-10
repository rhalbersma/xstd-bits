//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>             // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/for_each_type.hpp>                   // for_each_type
#include <xstd/bits/bit_algorithm/bit_contains.hpp> // bit_contains
#include <xstd/bits/bit_array.hpp>                  // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>      // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>          // bit_span
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                // contains
#include <cstdint>                                  // uint8_t
#include <ranges>                                   // iterator_t
#include <vector>                                   // vector

BOOST_AUTO_TEST_SUITE(BitContains)

namespace {

template<class I>
concept contains_between = requires (I i) { xstd::ranges::bit_contains(i, i, true); };

template<class R>
concept containable = requires (R const& r) { xstd::ranges::bit_contains(r, true); };

// Both values, as std::ranges::contains finds them.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        return xstd::ranges::bit_contains(r, true) == std::ranges::contains(r, true) and xstd::ranges::bit_contains(r, false) == std::ranges::contains(r, false);
}

} // namespace

// Every input of every sequence column of ours, owners and the whole views over them.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees(x)) + static_cast<int>(not agrees(xstd::bit_span(x))); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window answers over its own positions alone, at every offset and length across two narrow blocks.
BOOST_AUTO_TEST_CASE(AWindowAnswersOverItsOwnPositions)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees(w)); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression too, and over bools of ours alone: a set has no bools to look for.
BOOST_AUTO_TEST_CASE(AnswersAsRangesContainsDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and agrees(xstd::bit_array<0>()));
        static_assert(containable<xstd::bit_array<8>> and not containable<std::vector<bool>> and not containable<xstd::bit_fixed_set<8>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::contains(first, last, value), for either value.
BOOST_AUTO_TEST_CASE(ContainsBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                return xstd::ranges::bit_contains(first, last, true) == xstd::ranges::bit_contains(w, true) and xstd::ranges::bit_contains(first, last, false) == xstd::ranges::bit_contains(w, false);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(contains_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not contains_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
