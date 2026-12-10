//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/partner.hpp>                // partner_t
#include <test/algorithm/sets.hpp>                   // for_each_input_pair, for_each_window_pair, sets
#include <test/for_each_type.hpp>                    // for_each_type
#include <test/set/operations.hpp>                   // disagreements
#include <xstd/bits/bit_algorithm/bit_set_union.hpp> // bit_set_union
#include <xstd/bits/bit_array.hpp>                   // bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>       // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_flag_set.hpp>        // bit_flag_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp>     // bit_key_mapping
#include <xstd/bits/bit_set/bit_set.hpp>             // bit_set
#include <xstd/bits/bit_set/bit_set_view.hpp>        // bit_set_view
#include <boost/test/unit_test.hpp>                  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <range/v3/view/set_algorithm.hpp>           // set_union
#include <algorithm>                                 // set_union
#include <concepts>                                  // same_as
#include <cstddef>                                   // size_t
#include <cstdint>                                   // uint64_t, uint8_t
#include <filesystem>                                // perms
#include <functional>                                // bit_or, greater, less
#include <iterator>                                  // back_inserter
#include <ranges>                                    // to
#include <set>                                       // set
#include <utility>                                   // declval
#include <vector>                                    // vector

BOOST_AUTO_TEST_SUITE(BitSetUnion)

namespace {

template<class S1, class S2>
concept askable = requires (S1 const& s1, S2 const& s2) { xstd::ranges::bit_set_union(s1, s2); };

template<class I1, class I2>
concept writable = requires (I1 i1, I2 i2, std::size_t* out) { xstd::ranges::bit_set_union(i1, i1, i2, i2, out); };

constexpr auto algorithm = [](auto const& s1, auto const& s2) { return xstd::ranges::bit_set_union(s1, s2); };
constexpr auto view      = [](auto const& s1, auto const& s2, auto comp) { return ::ranges::views::set_union(s1, s2, comp); };
constexpr auto op        = std::bit_or<>();

} // namespace

// Every pair of subsets of six keys, in one block, across a block boundary, in descending order and at run-time width.
BOOST_AUTO_TEST_CASE(AgreesWithRangeV3AndWithItsOperator)
{
        BOOST_CHECK_EQUAL(test::set::operations::disagreements<xstd::bit_fixed_set<6>>(6UZ, algorithm, view, op), 0);
        BOOST_CHECK_EQUAL((test::set::operations::disagreements<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 10>>(6UZ, algorithm, view, op)), 0);
        BOOST_CHECK_EQUAL((test::set::operations::disagreements<xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 6, xstd::bit_key_mapping<std::size_t>, std::greater<>>>(6UZ, algorithm, view, op)), 0);
        BOOST_CHECK_EQUAL(test::set::operations::disagreements<xstd::bit_set>(6UZ, algorithm, view, op), 0);
}

// Run-time widths that differ: the result is the set of keys, whatever the widths that held them.
BOOST_AUTO_TEST_CASE(TwoRunTimeWidthsCombineTheirKeys)
{
        auto const narrow = xstd::bit_set({1UZ, 3UZ});
        auto const wide   = xstd::bit_set({3UZ, 200UZ});
        auto const keys   = [](xstd::bit_set const& s) -> std::set<std::size_t> { return {s.begin(), s.end()}; };
        BOOST_CHECK(keys(xstd::ranges::bit_set_union(narrow, wide)) == (view(keys(narrow), keys(wide), std::less<>()) | std::ranges::to<std::set<std::size_t>>()));
        BOOST_CHECK(keys(xstd::ranges::bit_set_union(wide, narrow)) == (view(keys(wide), keys(narrow), std::less<>()) | std::ranges::to<std::set<std::size_t>>()));
}

// The result has the first argument's type, a flag converts as the second; views, sequences and mixed sets are refused.
BOOST_AUTO_TEST_CASE(WhatItTakesAndGives)
{
        static_assert(xstd::ranges::bit_set_union(xstd::bit_fixed_set<8>{1, 2}, xstd::bit_fixed_set<8>{2, 3}) == xstd::bit_fixed_set<8>{1, 2, 3});
        static_assert(std::same_as<decltype(xstd::ranges::bit_set_union(xstd::bit_set(), xstd::bit_set())), xstd::bit_set>);
        using perms = xstd::bit_flag_set<std::filesystem::perms, 16>;
        BOOST_CHECK(xstd::ranges::bit_set_union(perms(std::filesystem::perms::owner_read), std::filesystem::perms::owner_write) == perms(std::filesystem::perms::owner_read | std::filesystem::perms::owner_write));
        using view_type = decltype(xstd::bit_set_view(std::declval<std::uint64_t&>()));
        static_assert(not askable<view_type, view_type>);
        static_assert(askable<xstd::bit_fixed_set<8>, xstd::bit_fixed_set<8>> and not askable<xstd::bit_fixed_set<8>, xstd::bit_fixed_set<9>>);
        static_assert(not askable<xstd::bit_array<8>, xstd::bit_array<8>> and not askable<std::set<int>, std::set<int>>);
}

// Iterators into sets of one order write across block types; an ascending and a descending set share no order to write in.
BOOST_AUTO_TEST_CASE(IteratorsIntoSetsOfOneOrder)
{
        using descending = xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 8, xstd::bit_key_mapping<std::size_t>, std::greater<>>;
        static_assert(writable<xstd::bit_fixed_set<8>::const_iterator, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 8>::const_iterator>);
        static_assert(not writable<xstd::bit_fixed_set<8>::const_iterator, descending::const_iterator>);
}

// Windows of every set column of ours against windows of its kind over the other Block, written out in the order they share.
BOOST_AUTO_TEST_CASE(AgreesWithRangesSetUnionOverWindowsOfSets)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y    = test::algorithm::partner_t<X>;
                auto wrong = 0;
                test::algorithm::for_each_input_pair<X, Y>([&](X const& x, Y const& y) -> void {
                        test::algorithm::for_each_window_pair(x, y, [&](auto f1, auto l1, auto f2, auto l2, auto const& k1, auto const& k2) -> void {
                                auto expected = std::vector<typename X::key_type>();
                                std::ranges::set_union(k1, k2, std::back_inserter(expected), x.key_comp());
                                auto written      = std::vector<typename X::key_type>();
                                auto const result = xstd::ranges::bit_set_union(f1, l1, f2, l2, std::back_inserter(written));
                                auto classic      = std::vector<typename X::key_type>();
                                xstd::bit_set_union(f1, l1, f2, l2, std::back_inserter(classic));
                                wrong += static_cast<int>(written != expected or classic != expected or result.in1 != l1 or result.in2 != l2);
                        });
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// Two whole sets over different blocks or storages, written out in the order they share.
BOOST_AUTO_TEST_CASE(WritesTheKeysOfTwoSetsAcrossBlockTypes)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y    = test::algorithm::partner_t<X>;
                auto wrong = 0;
                test::algorithm::for_each_input_pair<X, Y>([&](X const& x, Y const& y) -> void {
                        auto expected = std::vector<typename X::key_type>();
                        std::ranges::set_union(x, y, std::back_inserter(expected), x.key_comp());
                        auto written      = std::vector<typename X::key_type>();
                        auto const result = xstd::ranges::bit_set_union(x, y, std::back_inserter(written));
                        wrong += static_cast<int>(written != expected or result.in1 != x.end() or result.in2 != y.end());
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

BOOST_AUTO_TEST_SUITE_END()
