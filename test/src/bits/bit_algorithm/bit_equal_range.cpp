//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                // agrees_through_iterators, for_each_sequence, for_each_window, sequences, sorted
#include <test/for_each_type.hpp>                      // for_each_type
#include <xstd/bits/bit_algorithm/bit_equal_range.hpp> // bit_equal_range
#include <xstd/bits/bit_array.hpp>                     // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>         // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>             // bit_span
#include <boost/test/unit_test.hpp>                    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                   // equal_range, is_sorted
#include <concepts>                                    // same_as
#include <cstdint>                                     // uint8_t
#include <ranges>                                      // begin, dangling, end, iterator_t
#include <utility>                                     // declval, pair
#include <vector>                                      // vector

BOOST_AUTO_TEST_SUITE(BitEqualRange)

namespace {

template<class I>
concept equal_range_between = requires (I i) { xstd::ranges::bit_equal_range(i, i, true); xstd::bit_equal_range(i, i, true); };

template<class R>
concept askable = requires (R const& r) { xstd::ranges::bit_equal_range(r, true); };

// The algorithm and std::ranges::equal_range for either value, where the bools are sorted at all.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        auto const model = std::vector<bool>(std::ranges::begin(r), std::ranges::end(r));
        if (not std::ranges::is_sorted(model)) {
                return true;
        }
        auto const answers = [&](bool value) -> bool { return [&] -> bool {
                                                               auto const [lo, hi] = xstd::ranges::bit_equal_range(r, value);
                                                               auto const want     = std::ranges::equal_range(model, value);
                                                               return lo - std::ranges::begin(r) == want.begin() - model.begin() and hi - std::ranges::begin(r) == want.end() - model.begin();
                                                       }(); };
        return answers(false) and answers(true);
}

} // namespace

// Every sorted input of every column of ours, owners and whole views, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesEqualRangeOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees(x)) + static_cast<int>(not agrees(xstd::bit_span(x))); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window of zeros then ones is sorted wherever it is cut, at every offset and length across three narrow blocks.
BOOST_AUTO_TEST_CASE(AWindowAsksItsOwnPositions)
{
        auto const a = test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 10UZ);
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees(w)); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, over bools of ours alone, at every split of a sorted owner across two wide blocks.
BOOST_AUTO_TEST_CASE(AnswersAsRangesEqualRangeDoes)
{
        static_assert(agrees(test::algorithm::sorted(xstd::bit_array<70>(), 0UZ)) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 65UZ)) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 70UZ)));
        static_assert(askable<xstd::bit_array<8>> and not askable<std::vector<bool>> and not askable<xstd::bit_fixed_set<8>>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_equal_range(xstd::bit_array<8>(), true)), std::ranges::dangling>);
        static_assert(std::same_as<decltype(xstd::bit_equal_range(std::declval<std::ranges::iterator_t<xstd::bit_array<8>>>(), std::declval<std::ranges::iterator_t<xstd::bit_array<8>>>(), true)), std::pair<std::ranges::iterator_t<xstd::bit_array<8>>, std::ranges::iterator_t<xstd::bit_array<8>>>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::equal_range and as std::equal_range, answering what the window over them answers.
BOOST_AUTO_TEST_CASE(EqualRangeBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const answers = [&](bool value) -> bool {
                        auto const [lo, hi] = xstd::ranges::bit_equal_range(w, value);
                        auto const [a, b]   = xstd::ranges::bit_equal_range(first, last, value);
                        auto const [c, d]   = xstd::bit_equal_range(first, last, value);
                        auto const at       = std::ranges::begin(w);
                        return a - first == lo - at and b - first == hi - at and c - first == lo - at and d - first == hi - at;
                };
                return answers(false) and answers(true);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 10UZ), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 9>(), 4UZ), agrees) == 0);
        static_assert(equal_range_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not equal_range_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
