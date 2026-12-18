//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>             // agrees_through_iterators, for_each_sequence, patterned, sequences
#include <test/for_each_type.hpp>                   // for_each_type
#include <xstd/bits/bit_algorithm/bit_search_n.hpp> // bit_search_n
#include <xstd/bits/bit_array.hpp>                  // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>      // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>          // bit_span
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                // ranges::search_n
#include <cstddef>                                  // ptrdiff_t
#include <cstdint>                                  // uint8_t
#include <iterator>                                 // distance
#include <ranges>                                   // begin, iota, iterator_t, ssize
#include <utility>                                  // pair
#include <vector>                                   // vector

BOOST_AUTO_TEST_SUITE(BitSearchN)

namespace {

template<class I>
concept between = requires (I i) { xstd::ranges::bit_search_n(i, i, 1, true); xstd::bit_search_n(i, i, 1, true); };

template<class R>
concept callable = requires (R const& r) { xstd::ranges::bit_search_n(r, 1, true); };

// Where a found subrange starts and ends in r, as offsets from its first position.
template<class R, class Sub>
[[nodiscard]] constexpr auto offsets(R const& r, Sub const& sub)
        -> std::pair<std::ptrdiff_t, std::ptrdiff_t>
{
        return {std::ranges::distance(std::ranges::begin(r), sub.begin()), std::ranges::distance(std::ranges::begin(r), sub.end())};
}

// The algorithm and std::ranges::search_n on r's bools, for every count from -1 past the size and both values.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        auto const x = std::vector<bool>(r.begin(), r.end());
        auto right   = true;
        for (auto const count : std::views::iota(std::ptrdiff_t{-1}, std::ranges::ssize(x) + 2)) {
                for (auto const value : {false, true}) {
                        right = right and offsets(r, xstd::ranges::bit_search_n(r, count, value)) == offsets(x, std::ranges::search_n(x, count, value));
                }
        }
        return right;
}

} // namespace

// Every input of every sequence column of ours, as an owner and through a whole view.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees(x)) + static_cast<int>(not agrees(xstd::bit_span(x))); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// In a constant expression too, and over bools of ours alone.
BOOST_AUTO_TEST_CASE(AnswersAsTheStandardDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and agrees(xstd::bit_array<0>()));
        static_assert(callable<xstd::bit_array<8>> and not callable<std::vector<bool>> and not callable<xstd::bit_fixed_set<8>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, in both namespaces, against the window over the same positions.
BOOST_AUTO_TEST_CASE(AnswersBetweenTwoIterators)
{
        auto const a              = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
        auto const agrees_between = [](auto first, auto last, auto const& w) -> bool {
                auto right = true;
                for (auto const count : {std::ptrdiff_t{0}, std::ptrdiff_t{1}, std::ptrdiff_t{2}, std::ptrdiff_t{3}}) {
                        auto const sub   = xstd::ranges::bit_search_n(w, count, true);
                        auto const found = xstd::ranges::bit_search_n(first, last, count, true);
                        right            = right and std::ranges::distance(first, found.begin()) == std::ranges::distance(w.begin(), sub.begin()) and std::ranges::distance(first, found.end()) == std::ranges::distance(w.begin(), sub.end()) and xstd::bit_search_n(first, last, count, true) == found.begin();
                }
                return right;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(a, agrees_between), 0);
        static_assert(between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
