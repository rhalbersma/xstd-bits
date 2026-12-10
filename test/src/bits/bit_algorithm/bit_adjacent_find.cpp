//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                  // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/for_each_type.hpp>                        // for_each_type
#include <xstd/bits/bit_algorithm/bit_adjacent_find.hpp> // bit_adjacent_find
#include <xstd/bits/bit_vector.hpp>                      // bit_vector
#include <xstd/bits/bit_array.hpp>                       // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>           // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>               // bit_span
#include <boost/test/unit_test.hpp>                      // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                     // adjacent_find
#include <cstdint>                                       // uint8_t
#include <ranges>                                        // begin, iterator_t
#include <vector>                                        // vector

BOOST_AUTO_TEST_SUITE(BitAdjacentFind)

namespace {

template<class I>
concept between = requires (I i) { xstd::ranges::bit_adjacent_find(i, i); xstd::bit_adjacent_find(i, i); };

template<class R>
concept callable = requires (R const& r) { xstd::ranges::bit_adjacent_find(r); };

// The first of two equal neighbours, as std::ranges::adjacent_find finds it.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        return xstd::ranges::bit_adjacent_find(r) == std::ranges::adjacent_find(r);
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

// Alternating bools have no equal neighbours, whatever their width; in a constant expression too.
BOOST_AUTO_TEST_CASE(AnswersAsRangesAdjacentFindDoes)
{
        for (auto const n : {0UZ, 1UZ, 2UZ, 63UZ, 64UZ, 65UZ, 130UZ}) {
                auto v = xstd::bit_vector(n);
                for (auto i = 1UZ; i < n; i += 2UZ) {
                        v[i] = true;
                }
                BOOST_CHECK(xstd::ranges::bit_adjacent_find(v) == v.end());
        }
        auto a = xstd::bit_array<130>();
        for (auto i = 1UZ; i < xstd::bit_array<130>::size(); i += 2UZ) {
                a[i] = true;
        }
        BOOST_CHECK(xstd::ranges::bit_adjacent_find(a) == a.end());
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and agrees(xstd::bit_array<1>()) and agrees(xstd::bit_array<0>()));
        static_assert(callable<xstd::bit_array<8>> and not callable<std::vector<bool>> and not callable<xstd::bit_fixed_set<8>>);
}

// Between two iterators, as std::ranges::adjacent_find(first, last) and as std::adjacent_find.
BOOST_AUTO_TEST_CASE(FindsBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const at = xstd::ranges::bit_adjacent_find(w) - std::ranges::begin(w);
                return xstd::ranges::bit_adjacent_find(first, last) - first == at and xstd::bit_adjacent_find(first, last) - first == at;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
