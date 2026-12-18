//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>            // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences, sorted
#include <test/for_each_type.hpp>                  // for_each_type
#include <xstd/bits/bit_algorithm/bit_is_heap.hpp> // bit_is_heap
#include <xstd/bits/bit_array.hpp>                 // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>     // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>         // bit_span
#include <boost/test/unit_test.hpp>                // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                               // is_heap
#include <cstdint>                                 // uint8_t
#include <ranges>                                  // begin, end, iterator_t
#include <vector>                                  // vector

BOOST_AUTO_TEST_SUITE(BitIsHeap)

namespace {

template<class I>
concept is_heap_between = requires (I i) { xstd::ranges::bit_is_heap(i, i); xstd::bit_is_heap(i, i); };

template<class R>
concept askable = requires (R const& r) { xstd::ranges::bit_is_heap(r); };

// The algorithm and std::ranges::is_heap over the same bools.
template<class R>
[[nodiscard]] constexpr auto agrees(R const& r)
        -> bool
{
        return xstd::ranges::bit_is_heap(r) == std::ranges::is_heap(std::vector<bool>(std::ranges::begin(r), std::ranges::end(r)));
}

} // namespace

// Every input of every column of ours, owners and whole views, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesIsHeapOverEveryColumn)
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

// In a constant expression and over bools of ours alone: ones before zeros are a heap, zeros before ones are not.
BOOST_AUTO_TEST_CASE(AnswersAsRangesIsHeapDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>())) and not xstd::ranges::bit_is_heap(test::algorithm::sorted(xstd::bit_array<70>(), 65UZ)));
        static_assert([] -> bool {
                auto a = xstd::bit_array<70>();
                for (auto const i : {0UZ, 1UZ, 2UZ, 3UZ, 5UZ, 7UZ}) {
                        a[i] = true;
                }
                return xstd::ranges::bit_is_heap(a) and agrees(a);
        }());
        static_assert(askable<xstd::bit_array<8>> and not askable<std::vector<bool>> and not askable<xstd::bit_fixed_set<8>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::is_heap and as std::is_heap.
BOOST_AUTO_TEST_CASE(IsHeapBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const heap = xstd::ranges::bit_is_heap(w);
                return xstd::ranges::bit_is_heap(first, last) == heap and xstd::bit_is_heap(first, last) == heap;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(is_heap_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not is_heap_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
