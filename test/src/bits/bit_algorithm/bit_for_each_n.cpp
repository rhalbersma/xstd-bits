//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>               // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <xstd/bits/bit_algorithm/bit_for_each_n.hpp> // bit_for_each_n
#include <xstd/bits/bit_array.hpp>                    // basic_bit_array, bit_array
#include <boost/test/unit_test.hpp>                   // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                  // for_each_n
#include <cstdint>                                    // uint8_t
#include <ranges>                                     // iterator_t
#include <vector>                                     // vector

BOOST_AUTO_TEST_SUITE(BitForEachN)

namespace {

template<class I>
concept callable = requires (I i) { xstd::ranges::bit_for_each_n(i, 0, [](bool) -> void {}); xstd::bit_for_each_n(i, 0, [](bool) -> void {}); };

// The bools from first, n of them, read into an integer in the order the walk visits them.
constexpr auto reader = [](unsigned long long& out) { return [&out](bool b) -> void { out = (out * 3ULL) + (b ? 2ULL : 1ULL); }; };

} // namespace

// From every iterator of a sequence over narrow blocks, every count to its end: the same visits as the standard's.
BOOST_AUTO_TEST_CASE(VisitsAsRangesForEachNDoes)
{
        auto const agrees = [](auto first, auto last, auto const&) -> bool {
                auto const n = last - first;
                auto got     = 0ULL;
                auto want    = 0ULL;
                auto const r = xstd::ranges::bit_for_each_n(first, n, reader(got));
                std::ranges::for_each_n(first, n, reader(want));
                auto classic = 0ULL;
                return r.in == last and got == want and xstd::bit_for_each_n(first, n, reader(classic)) == last and classic == want;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
}

// The function object comes back as it stands after the walk, and only iterators of ours are taken.
BOOST_AUTO_TEST_CASE(HandsBackTheFunctionObject)
{
        auto const a = test::algorithm::patterned(xstd::bit_array<130>());
        auto count   = 0;
        auto const r = xstd::ranges::bit_for_each_n(a.begin(), 100, [count](bool b) mutable -> int { return count += static_cast<int>(b); });
        static_cast<void>(r);
        auto ones = 0;
        xstd::ranges::bit_for_each_n(a.begin(), 100, [&](bool b) -> void { ones += static_cast<int>(b); });
        auto want = 0;
        std::ranges::for_each_n(a.begin(), 100, [&](bool b) -> void { want += static_cast<int>(b); });
        BOOST_CHECK_EQUAL(ones, want);
        static_assert(callable<std::ranges::iterator_t<xstd::bit_array<8> const>> and not callable<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
