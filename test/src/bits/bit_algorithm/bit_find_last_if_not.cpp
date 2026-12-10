//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                     // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/algorithm/sets.hpp>                          // for_each_set, sets
#include <test/for_each_type.hpp>                           // for_each_type
#include <xstd/bits/bit_algorithm/bit_find_last_if_not.hpp> // bit_find_last_if_not
#include <xstd/bits/bit_array.hpp>                          // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>              // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                  // bit_span
#include <boost/test/unit_test.hpp>                         // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                        // find_last_if_not
#include <cstddef>                                          // size_t
#include <cstdint>                                          // uint8_t
#include <functional>                                       // logical_not
#include <ranges>                                           // begin, iterator_t
#include <vector>                                           // vector

BOOST_AUTO_TEST_SUITE(BitFindLastIfNot)

namespace {

template<class I>
concept between = requires (I i) { xstd::ranges::bit_find_last_if_not(i, i, std::logical_not()); };

template<class R, class Pred>
concept callable = requires (R const& r, Pred pred) { xstd::ranges::bit_find_last_if_not(r, pred); };

// Each of the four predicates a bool has, by value.
template<class F>
constexpr auto for_each_bool_pred(F f)
        -> bool
{
        return f([](bool b) -> bool { return b; }) and f([](bool b) -> bool { return not b; }) and f([](bool) -> bool { return true; }) and f([](bool) -> bool { return false; });
}

// Keys picked by residue, by threshold and none or all, so a hit falls early, late, mid-block and nowhere.
template<class F>
constexpr auto for_each_key_pred(F f)
        -> bool
{
        return f([](std::size_t k) -> bool { return k % 3UZ == 2UZ; }) and f([](std::size_t k) -> bool { return k >= 64UZ; }) and f([](std::size_t k) -> bool { return k < 2UZ; }) and f([](std::size_t) -> bool { return false; }) and f([](std::size_t) -> bool { return true; });
}

// The algorithm and std::ranges::find_last_if_not over r with pred: the same answer.
template<class R, class Pred>
[[nodiscard]] constexpr auto agrees_with(R const& r, Pred pred)
        -> bool
{
        return xstd::ranges::bit_find_last_if_not(r, pred).begin() == std::ranges::find_last_if_not(r, pred).begin();
}

template<class R>
[[nodiscard]] constexpr auto agrees_on_bools(R const& r)
        -> bool
{
        return for_each_bool_pred([&](auto pred) -> bool { return agrees_with(r, pred); });
}

template<class R>
[[nodiscard]] constexpr auto agrees_on_keys(R const& r)
        -> bool
{
        return for_each_key_pred([&](auto pred) -> bool { return agrees_with(r, pred); });
}

} // namespace

// Every input of every sequence column of ours, owners and the whole views over them.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees_on_bools(x)) + static_cast<int>(not agrees_on_bools(xstd::bit_span(x))); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window answers over its own positions alone, at every offset and length across two narrow blocks.
BOOST_AUTO_TEST_CASE(AWindowAnswersOverItsOwnPositions)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees_on_bools(w)); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// Every input of every set column of ours, ascending and descending, each in its own order.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySetColumn)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_set<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees_on_keys(x)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// pred takes each element by value, in a constant expression too, and the standard containers are refused.
BOOST_AUTO_TEST_CASE(AnswersAsTheStandardDoes)
{
        using S = xstd::bit_fixed_set<8>;
        using A = xstd::bit_array<8>;
        static_assert(agrees_on_bools(test::algorithm::patterned(xstd::bit_array<70>())) and agrees_on_bools(xstd::bit_array<1>()) and agrees_on_bools(xstd::bit_array<0>()));
        static_assert(agrees_on_keys(xstd::bit_fixed_set<70>{2UZ, 5UZ, 64UZ, 69UZ}));
        static_assert(callable<S, decltype([](std::size_t) -> bool { return true; })> and callable<A, decltype([](bool) -> bool { return true; })>);
        static_assert(not callable<A, decltype([](bool&) -> bool { return true; })> and not callable<std::vector<bool>, decltype([](bool) -> bool { return true; })>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Over a sequence, an equality-preserving pred is asked about each bool once, and about the one element of a singleton.
BOOST_AUTO_TEST_CASE(OverASequenceItAsksAboutEachBoolOnce)
{
        auto const a = test::algorithm::patterned(xstd::bit_array<130>());
        auto calls   = 0UZ;
        static_cast<void>(xstd::ranges::bit_find_last_if_not(a, [&](bool b) -> bool { ++calls; return b; }));
        BOOST_CHECK_EQUAL(calls, 2UZ);
        calls = 0UZ;
        static_cast<void>(xstd::ranges::bit_find_last_if_not(xstd::bit_array<1>(), [&](bool b) -> bool { ++calls; return b; }));
        BOOST_CHECK_EQUAL(calls, 1UZ);
}

// Between two iterators, as the iterator forms of the standard's, at the same positions.
BOOST_AUTO_TEST_CASE(AnswersBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const at = xstd::ranges::bit_find_last_if_not(w, std::logical_not()).begin() - std::ranges::begin(w);
                auto const s  = xstd::ranges::bit_find_last_if_not(first, last, std::logical_not());
                return s.begin() - first == at and s.end() == last;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
