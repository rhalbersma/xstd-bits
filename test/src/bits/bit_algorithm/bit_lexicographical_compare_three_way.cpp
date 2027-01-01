//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/partner.hpp>                                        // partner_t
#include <test/algorithm/sequences.hpp>                                      // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/algorithm/sets.hpp>                                           // for_each_input_pair, for_each_set, for_each_window_pair, sets
#include <test/for_each_type.hpp>                                            // for_each_type
#include <xstd/bits/bit_algorithm/bit_lexicographical_compare_three_way.hpp> // bit_lexicographical_compare_three_way
#include <xstd/bits/bit_array.hpp>                                           // basic_bit_array, bit_array
#include <xstd/bits/bit_inplace_vector.hpp>                                  // basic_bit_inplace_vector
#include <xstd/bits/bit_set/bit_fixed_set.hpp>                               // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp>                             // bit_key_mapping
#include <xstd/bits/bit_set/bit_set.hpp>                                     // bit_set
#include <xstd/bits/bit_set/bit_set_view.hpp>                                // bit_set_view
#include <xstd/bits/bit_span/bit_span.hpp>                                   // bit_span
#include <xstd/bits/bit_vector.hpp>                                          // basic_bit_vector, bit_vector
#include <boost/test/unit_test.hpp>                                          // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                                         // lexicographical_compare_three_way
#include <compare>                                                           // is_lt, strong_ordering
#include <cstddef>                                                           // size_t
#include <cstdint>                                                           // uint64_t, uint8_t
#include <functional>                                                        // greater
#include <ranges>                                                            // iterator_t, range_value_t
#include <utility>                                                           // as_const
#include <vector>                                                            // vector

BOOST_AUTO_TEST_SUITE(BitLexicographicalCompareThreeWay)

namespace {

template<class I>
concept lexicographical_compare_three_way_between = requires (I i) { xstd::ranges::bit_lexicographical_compare_three_way(i, i, i, i); xstd::bit_lexicographical_compare_three_way(i, i, i, i); };

template<class R1, class R2>
concept comparable = requires (R1 const& r1, R2 const& r2) { xstd::ranges::bit_lexicographical_compare_three_way(r1, r2); };

// The algorithm and std::lexicographical_compare_three_way over the elements in iteration order, either way round.
template<class R1, class R2>
[[nodiscard]] constexpr auto agrees(R1 const& r1, R2 const& r2)
        -> bool
{
        auto const model = [](auto const& a, auto const& b) -> std::strong_ordering { return std::lexicographical_compare_three_way(a.begin(), a.end(), b.begin(), b.end()); };
        auto const x     = std::vector<std::ranges::range_value_t<R1>>(r1.begin(), r1.end());
        auto const y     = std::vector<std::ranges::range_value_t<R2>>(r2.begin(), r2.end());
        return xstd::ranges::bit_lexicographical_compare_three_way(r1, r2) == model(x, y) and xstd::ranges::bit_lexicographical_compare_three_way(r2, r1) == model(y, x);
}

// Every input of X against every input of Y.
template<class X, class Y>
[[nodiscard]] auto pairwise_disagreements(std::vector<X> const& xs, std::vector<Y> const& ys)
        -> int
{
        auto wrong = 0;
        for (auto const& x : xs) {
                for (auto const& y : ys) {
                        wrong += static_cast<int>(not agrees(x, y));
                }
        }
        return wrong;
}

// Every input of X, collected from for_each.
template<class X, class ForEach>
[[nodiscard]] auto inputs(ForEach for_each)
        -> std::vector<X>
{
        auto nrv = std::vector<X>();
        for_each([&](X const& x) -> void { nrv.push_back(x); });
        return nrv;
}

// Whether every iterator form orders [first, last) against other, both ways round, as the range form orders w.
template<class I, class W, class V>
[[nodiscard]] constexpr auto compares_alike(I first, I last, W const& w, V const& other)
        -> bool
{
        auto const want = xstd::ranges::bit_lexicographical_compare_three_way(w, other);
        auto const back = xstd::ranges::bit_lexicographical_compare_three_way(other, w);
        return xstd::ranges::bit_lexicographical_compare_three_way(first, last, other.begin(), other.end()) == want and xstd::bit_lexicographical_compare_three_way(first, last, other.begin(), other.end()) == want and xstd::ranges::bit_lexicographical_compare_three_way(other.begin(), other.end(), first, last) == back;
}

} // namespace

// Every pair of inputs of every sequence column of ours, against itself and against its kind over the other Block.
BOOST_AUTO_TEST_CASE(AgreesWithRangesLexicographicalCompareThreeWayOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                using Y      = test::algorithm::partner_t<X>;
                auto const x = inputs<X>([](auto f) -> void { test::algorithm::for_each_sequence<X>(f); });
                auto const y = inputs<Y>([](auto f) -> void { test::algorithm::for_each_sequence<Y>(f); });
                BOOST_CHECK_EQUAL(pairwise_disagreements(x, x) + pairwise_disagreements(x, y), 0);
        });
}

// Every pair of inputs of every set column of ours, either direction, and against its kind over the other Block.
BOOST_AUTO_TEST_CASE(AgreesWithRangesLexicographicalCompareThreeWayOverEverySetColumn)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y      = test::algorithm::partner_t<X>;
                auto const x = inputs<X>([](auto f) -> void { test::algorithm::for_each_set<X>(f); });
                auto const y = inputs<Y>([](auto f) -> void { test::algorithm::for_each_set<Y>(f); });
                BOOST_CHECK_EQUAL(pairwise_disagreements(x, x) + pairwise_disagreements(x, y), 0);
        });
}

// Windows at every offset and length against each other and against whole views, compared a word at a time.
BOOST_AUTO_TEST_CASE(WindowsAndViewsCompareTheirOwnElements)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto const v = test::algorithm::patterned(xstd::basic_bit_vector<std::vector<std::uint64_t>>(21UZ));
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void {
                test::algorithm::for_each_window(xstd::bit_span(v), [&](auto const& u) -> void { wrong += static_cast<int>(not agrees(w, u)); });
        });
        BOOST_CHECK_EQUAL(wrong, 0);
        auto owner = xstd::bit_fixed_set<130>{0UZ, 64UZ, 129UZ};
        BOOST_CHECK(agrees(xstd::bit_set_view(owner), xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 130>{0UZ, 64UZ}));
        BOOST_CHECK(agrees(xstd::bit_span(a), xstd::basic_bit_array<std::uint64_t, 21>()) and agrees(xstd::bit_span(a), test::algorithm::patterned(xstd::basic_bit_array<std::uint64_t, 21>())));
}

// Windows at every offset and length of one Block type, equal, apart in one bool or one a prefix of the other.
BOOST_AUTO_TEST_CASE(WindowsOfOneBlockTypeCompareInTheirBlocks)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto b       = a;
        b[10]        = not b[10];
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void {
                test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& u) -> void { wrong += static_cast<int>(not agrees(w, u)); });
                test::algorithm::for_each_window(xstd::bit_span(std::as_const(b)), [&](auto const& u) -> void { wrong += static_cast<int>(not agrees(w, u)); });
        });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// A capacity of nought against a run-time width that holds bools: the sizes still decide.
BOOST_AUTO_TEST_CASE(ZeroCapacityAgainstARunTimeWidth)
{
        auto const none = xstd::basic_bit_inplace_vector<std::uint8_t, 0>();
        BOOST_CHECK(agrees(none, xstd::bit_vector()) and agrees(none, xstd::bit_vector(1UZ)));
}

// In a constant expression, and over two of one reading and one width kind alone, as bit_hash keeps them apart.
BOOST_AUTO_TEST_CASE(ComparesOneReadingAndOneWidthKindAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 70>())));
        static_assert(agrees(xstd::bit_fixed_set<70>{1UZ, 65UZ}, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 70>{1UZ, 66UZ}));
        static_assert(comparable<xstd::bit_array<8>, xstd::basic_bit_array<std::uint8_t, 8>> and comparable<xstd::bit_vector, xstd::basic_bit_vector<std::vector<std::uint8_t>>>);
        static_assert(comparable<xstd::bit_fixed_set<8>, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 8>>);
        static_assert(not comparable<xstd::bit_array<8>, xstd::bit_vector> and not comparable<xstd::bit_array<8>, xstd::bit_array<9>> and not comparable<xstd::bit_fixed_set<8>, xstd::bit_set>);
        static_assert(not comparable<xstd::bit_array<8>, xstd::bit_fixed_set<8>> and not comparable<std::vector<bool>, std::vector<bool>>);
        static_assert(not comparable<xstd::bit_fixed_set<8>, xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 8, xstd::bit_key_mapping<std::size_t>, std::greater<>>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Two iterator pairs, in both namespaces' lexicographical_compare_three_way, against another sequence one bool apart.
BOOST_AUTO_TEST_CASE(ComparesBetweenTwoPairsOfIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto other = xstd::bit_vector(first, last);
                auto right = compares_alike(first, last, w, other);
                if (not other.empty()) {
                        auto const mid = other.size() / 2UZ;
                        other[mid]     = not other[mid];
                        right          = right and compares_alike(first, last, w, other);
                        other[mid]     = not other[mid];
                }
                other.push_back(false);
                return right and compares_alike(first, last, w, other) and std::is_lt(xstd::ranges::bit_lexicographical_compare_three_way(w, other));
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert([agrees] -> bool {
                auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
                return agrees(a.begin() + 3, a.end() - 1, xstd::bit_span(a).subspan(3UZ, 9UZ));
        }());
        static_assert(lexicographical_compare_three_way_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not lexicographical_compare_three_way_between<std::vector<bool>::const_iterator>);
}

// Windows of every set column of ours against windows of its kind over the other Block, as their keys compare.
BOOST_AUTO_TEST_CASE(AgreesWithLexicographicalCompareThreeWayOverWindowsOfSets)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y    = test::algorithm::partner_t<X>;
                auto wrong = 0;
                test::algorithm::for_each_input_pair<X, Y>([&](X const& x, Y const& y) -> void {
                        test::algorithm::for_each_window_pair(x, y, [&](auto f1, auto l1, auto f2, auto l2, auto const& k1, auto const& k2) -> void {
                                auto const expected = std::lexicographical_compare_three_way(k1.begin(), k1.end(), k2.begin(), k2.end());
                                wrong += static_cast<int>(xstd::ranges::bit_lexicographical_compare_three_way(f1, l1, f2, l2) != expected or xstd::bit_lexicographical_compare_three_way(f1, l1, f2, l2) != expected);
                        });
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

BOOST_AUTO_TEST_SUITE_END()
