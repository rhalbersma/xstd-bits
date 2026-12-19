//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>           // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/for_each_type.hpp>                 // for_each_type
#include <xstd/bits/bit_algorithm/bit_search.hpp> // bit_search
#include <xstd/bits/bit_array.hpp>                // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>    // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>        // bit_span
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                              // ranges::search
#include <cstddef>                                // ptrdiff_t
#include <cstdint>                                // uint16_t, uint8_t
#include <iterator>                               // distance
#include <ranges>                                 // begin, iterator_t
#include <utility>                                // pair
#include <vector>                                 // vector

BOOST_AUTO_TEST_SUITE(BitSearch)

namespace {

template<class I>
concept between = requires (I i) { xstd::ranges::bit_search(i, i, i, i); xstd::bit_search(i, i, i, i); };

template<class R1, class R2>
concept callable = requires (R1 const& r1, R2 const& r2) { xstd::ranges::bit_search(r1, r2); };

// Where a found subrange starts and ends in r, as offsets from its first position.
template<class R, class Sub>
[[nodiscard]] constexpr auto offsets(R const& r, Sub const& sub)
        -> std::pair<std::ptrdiff_t, std::ptrdiff_t>
{
        return {std::ranges::distance(std::ranges::begin(r), sub.begin()), std::ranges::distance(std::ranges::begin(r), sub.end())};
}

// The algorithm on r1 and r2 and std::ranges::search on their bools: the same subrange.
template<class R1, class R2>
[[nodiscard]] constexpr auto agrees(R1 const& r1, R2 const& r2)
        -> bool
{
        auto const x = std::vector<bool>(r1.begin(), r1.end());
        auto const y = std::vector<bool>(r2.begin(), r2.end());
        return offsets(r1, xstd::ranges::bit_search(r1, r2)) == offsets(x, std::ranges::search(x, y));
}

// The algorithm over every pair of windows of a and of b, against std::ranges::search.
template<class A, class B>
[[nodiscard]] auto disagreements_over_windows(A const& a, B const& b)
        -> int
{
        auto wrong = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w1) -> void {
                test::algorithm::for_each_window(xstd::bit_span(b), [&](auto const& w2) -> void { wrong += static_cast<int>(not agrees(w1, w2)); });
        });
        return wrong;
}

} // namespace

// Every input of every sequence column of ours against its own windows and the short patterns.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySequenceColumn)
{
        auto const patterns = std::vector<xstd::bit_array<3>>{xstd::bit_array<3>{true}, xstd::bit_array<3>{false, true}, xstd::bit_array<3>{true, false, true}, xstd::bit_array<3>()};
        test::for_each_type<test::algorithm::sequences>([&]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void {
                        auto const s    = xstd::bit_span(x);
                        auto const half = s.size() / 2UZ;
                        wrong += static_cast<int>(not agrees(x, x)) + static_cast<int>(not agrees(x, s.subspan(half / 2UZ, half))) + static_cast<int>(not agrees(x, xstd::bit_array<0>()));
                        for (auto const& p : patterns) {
                                wrong += static_cast<int>(not agrees(x, p)) + static_cast<int>(not agrees(x, xstd::bit_span(p).subspan(0UZ, 2UZ)));
                        }
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// Every window of one narrow-block sequence against every window of another, offsets and lengths both ways.
BOOST_AUTO_TEST_CASE(EveryPairOfWindowsAgrees)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
        auto const b = test::algorithm::patterned(xstd::basic_bit_array<std::uint16_t, 5>());
        BOOST_CHECK_EQUAL(disagreements_over_windows(a, b), 0);
        BOOST_CHECK_EQUAL(disagreements_over_windows(a, a), 0);
}

// In a constant expression too, across block types, and over bools of ours alone.
BOOST_AUTO_TEST_CASE(AnswersAsTheStandardDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 3>())));
        static_assert(agrees(xstd::bit_array<0>(), xstd::bit_array<0>()) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), xstd::bit_array<0>()));
        static_assert(callable<xstd::bit_array<8>, xstd::basic_bit_array<std::uint8_t, 3>> and not callable<std::vector<bool>, xstd::bit_array<8>> and not callable<xstd::bit_fixed_set<8>, xstd::bit_fixed_set<8>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two pairs of iterators, in both namespaces, against the same windows.
BOOST_AUTO_TEST_CASE(AnswersBetweenTwoPairsOfIterators)
{
        auto const a              = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
        auto const b              = xstd::bit_array<2>{true, false};
        auto const agrees_between = [&](auto first, auto last, auto const& w) -> bool {
                auto const sub   = xstd::ranges::bit_search(w, b);
                auto const found = xstd::ranges::bit_search(first, last, b.begin(), b.end());
                return std::ranges::distance(first, found.begin()) == std::ranges::distance(w.begin(), sub.begin()) and std::ranges::distance(first, found.end()) == std::ranges::distance(w.begin(), sub.end()) and xstd::bit_search(first, last, b.begin(), b.end()) == found.begin();
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(a, agrees_between), 0);
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(xstd::basic_bit_array<std::uint8_t, 13>(), agrees_between), 0); // no window holds a true
        static_assert(between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
