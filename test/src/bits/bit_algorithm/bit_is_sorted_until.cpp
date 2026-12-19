//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                    // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences, sorted
#include <test/for_each_type.hpp>                          // for_each_type
#include <xstd/bits/bit_algorithm/bit_is_sorted_until.hpp> // bit_is_sorted_until
#include <xstd/bits/bit_array.hpp>                         // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>             // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                 // bit_span
#include <boost/test/unit_test.hpp>                        // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                       // is_sorted_until
#include <concepts>                                        // same_as
#include <cstdint>                                         // uint8_t
#include <ranges>                                          // begin, dangling, end, iterator_t
#include <vector>                                          // vector

BOOST_AUTO_TEST_SUITE(BitIsSortedUntil)

namespace {

template<class I>
concept is_sorted_until_between = requires (I i) { xstd::ranges::bit_is_sorted_until(i, i); xstd::bit_is_sorted_until(i, i); };

template<class R>
concept askable = requires (R const& r) { xstd::ranges::bit_is_sorted_until(r); };

// The algorithm and std::ranges::is_sorted_until over the same bools.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        auto const model = std::vector<bool>(std::ranges::begin(r), std::ranges::end(r));
        return xstd::ranges::bit_is_sorted_until(r) - std::ranges::begin(r) == std::ranges::is_sorted_until(model) - model.begin();
}

} // namespace

// Every input of every column of ours, owners and whole views, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesIsSortedUntilOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees(x)) + static_cast<int>(not agrees(xstd::bit_span(x))); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window asks its own positions alone, at every offset and length across three narrow blocks.
BOOST_AUTO_TEST_CASE(AWindowAsksItsOwnPositions)
{
        auto wrong = 0;
        for (auto const& a : {test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 9UZ)}) {
                test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees(w)); });
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, over bools of ours alone, and an rvalue owner's iterator dangles as in std::ranges.
BOOST_AUTO_TEST_CASE(AnswersAsRangesIsSortedUntilDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 65UZ)));
        static_assert([] -> bool {
                auto const a = test::algorithm::sorted(xstd::bit_array<70>(), 65UZ);
                return xstd::ranges::bit_is_sorted_until(a) == a.end();
        }());
        static_assert(askable<xstd::bit_array<8>> and not askable<std::vector<bool>> and not askable<xstd::bit_fixed_set<8>>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_is_sorted_until(xstd::bit_array<8>())), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::is_sorted_until and as std::is_sorted_until.
BOOST_AUTO_TEST_CASE(IsSortedUntilBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const at = xstd::ranges::bit_is_sorted_until(w) - std::ranges::begin(w);
                return xstd::ranges::bit_is_sorted_until(first, last) - first == at and xstd::bit_is_sorted_until(first, last) - first == at;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(is_sorted_until_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not is_sorted_until_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
