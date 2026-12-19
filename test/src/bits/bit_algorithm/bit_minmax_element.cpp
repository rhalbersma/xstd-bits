//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                   // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences, sorted
#include <test/for_each_type.hpp>                         // for_each_type
#include <xstd/bits/bit_algorithm/bit_minmax_element.hpp> // bit_minmax_element
#include <xstd/bits/bit_array.hpp>                        // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>            // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                // bit_span
#include <boost/test/unit_test.hpp>                       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                      // minmax_element, minmax_element_result
#include <concepts>                                       // same_as
#include <cstdint>                                        // uint8_t
#include <ranges>                                         // begin, dangling, end, iterator_t
#include <utility>                                        // declval, pair
#include <vector>                                         // vector

BOOST_AUTO_TEST_SUITE(BitMinmaxElement)

namespace {

template<class I>
concept minmax_element_between = requires (I i) { xstd::ranges::bit_minmax_element(i, i); xstd::bit_minmax_element(i, i); };

template<class R>
concept askable = requires (R const& r) { xstd::ranges::bit_minmax_element(r); };

// The algorithm and std::ranges::minmax_element over the same bools: the first least and the last greatest.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        auto const model      = std::vector<bool>(std::ranges::begin(r), std::ranges::end(r));
        auto const [min, max] = xstd::ranges::bit_minmax_element(r);
        auto const want       = std::ranges::minmax_element(model);
        return min - std::ranges::begin(r) == want.min - model.begin() and max - std::ranges::begin(r) == want.max - model.begin();
}

} // namespace

// Every input of every column of ours, owners and whole views, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesMinmaxElementOverEveryColumn)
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
        for (auto const& a : {test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 9UZ), test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 21UZ)}) {
                test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees(w)); });
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, over bools of ours alone, and an rvalue owner's iterators dangle as in std::ranges.
BOOST_AUTO_TEST_CASE(AnswersAsRangesMinmaxElementDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 0UZ)) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 70UZ)));
        static_assert(askable<xstd::bit_array<8>> and not askable<std::vector<bool>> and not askable<xstd::bit_fixed_set<8>>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_minmax_element(xstd::bit_array<8>())), std::ranges::minmax_element_result<std::ranges::dangling>>);
        using I = std::ranges::iterator_t<xstd::bit_array<8>>;
        static_assert(std::same_as<decltype(xstd::bit_minmax_element(std::declval<I>(), std::declval<I>())), std::pair<I, I>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::minmax_element and as std::minmax_element.
BOOST_AUTO_TEST_CASE(MinmaxElementBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const [min, max] = xstd::ranges::bit_minmax_element(w);
                auto const [a, b]     = xstd::ranges::bit_minmax_element(first, last);
                auto const [c, d]     = xstd::bit_minmax_element(first, last);
                auto const at         = std::ranges::begin(w);
                return a - first == min - at and b - first == max - at and c - first == min - at and d - first == max - at;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(minmax_element_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not minmax_element_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
