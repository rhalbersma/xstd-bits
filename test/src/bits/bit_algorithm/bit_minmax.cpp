//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>           // for_each_sequence, for_each_window, patterned, sequences, sorted
#include <test/for_each_type.hpp>                 // for_each_type
#include <xstd/bits/bit_algorithm/bit_max.hpp>    // bit_max
#include <xstd/bits/bit_algorithm/bit_min.hpp>    // bit_min
#include <xstd/bits/bit_algorithm/bit_minmax.hpp> // bit_minmax
#include <xstd/bits/bit_array.hpp>                // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>    // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>        // bit_span
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                              // max, min, minmax, minmax_result
#include <concepts>                               // same_as
#include <cstdint>                                // uint8_t
#include <ranges>                                 // begin, empty, end
#include <vector>                                 // vector

BOOST_AUTO_TEST_SUITE(BitMinmax)

namespace {

template<class R>
concept askable = requires (R const& r) { xstd::ranges::bit_min(r); xstd::ranges::bit_max(r); xstd::ranges::bit_minmax(r); };

// bit_min, bit_max and bit_minmax against std::ranges' over the same bools, wherever there is one.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        auto const model = std::vector<bool>(std::ranges::begin(r), std::ranges::end(r));
        if (model.empty()) {
                return true;
        }
        auto const [min, max] = xstd::ranges::bit_minmax(r);
        auto const want       = std::ranges::minmax(model);
        return xstd::ranges::bit_min(r) == std::ranges::min(model) and xstd::ranges::bit_max(r) == std::ranges::max(model) and min == want.min and max == want.max;
}

} // namespace

// Every non-empty input of every column of ours, owners and whole views, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesMinMaxAndMinmaxOverEveryColumn)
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

// In a constant expression and over bools of ours alone, with std::ranges' result type for the pair.
BOOST_AUTO_TEST_CASE(AnswersAsRangesMinMaxAndMinmaxDo)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 0UZ)) and agrees(test::algorithm::sorted(xstd::bit_array<70>(), 70UZ)));
        static_assert(askable<xstd::bit_array<8>> and not askable<std::vector<bool>> and not askable<xstd::bit_fixed_set<8>>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_minmax(xstd::bit_array<8>())), std::ranges::minmax_result<bool>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

BOOST_AUTO_TEST_SUITE_END()
