//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/partner.hpp>                              // partner_t
#include <test/algorithm/sequences.hpp>                            // agrees_through_iterators, for_each_sequence, patterned, sequences
#include <test/algorithm/sets.hpp>                                 // for_each_input_pair, for_each_set, for_each_window_pair, sets
#include <test/for_each_type.hpp>                                  // for_each_type
#include <xstd/bits/bit_algorithm/bit_lexicographical_compare.hpp> // bit_lexicographical_compare
#include <xstd/bits/bit_array.hpp>                                 // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>                     // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_set.hpp>                           // bit_set
#include <xstd/bits/bit_span/bit_span.hpp>                         // bit_span
#include <xstd/bits/bit_vector.hpp>                                // bit_vector
#include <boost/test/unit_test.hpp>                                // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                               // lexicographical_compare
#include <cstddef>                                                 // size_t
#include <cstdint>                                                 // uint8_t
#include <ranges>                                                  // iterator_t, range_value_t
#include <vector>                                                  // vector

BOOST_AUTO_TEST_SUITE(BitLexicographicalCompare)

namespace {

template<class I>
concept lexicographical_compare_between = requires (I i) { xstd::ranges::bit_lexicographical_compare(i, i, i, i); xstd::bit_lexicographical_compare(i, i, i, i); };

template<class R1, class R2>
concept comparable = requires (R1 const& r1, R2 const& r2) { xstd::ranges::bit_lexicographical_compare(r1, r2); };

// The algorithm and std::lexicographical_compare over the elements in iteration order, either way round.
template<class R1, class R2>
[[nodiscard]] constexpr auto agrees(R1 const& r1, R2 const& r2)
        -> bool
{
        auto const model = [](auto const& a, auto const& b) -> bool { return std::lexicographical_compare(a.begin(), a.end(), b.begin(), b.end()); };
        auto const x     = std::vector<std::ranges::range_value_t<R1>>(r1.begin(), r1.end());
        auto const y     = std::vector<std::ranges::range_value_t<R2>>(r2.begin(), r2.end());
        return xstd::ranges::bit_lexicographical_compare(r1, r2) == model(x, y) and xstd::ranges::bit_lexicographical_compare(r2, r1) == model(y, x);
}

// Every input of X against every input of Y, each collected from its for_each.
template<class X, class Y, class ForEachX, class ForEachY>
[[nodiscard]] auto pairwise_disagreements(ForEachX for_each_x, ForEachY for_each_y)
        -> int
{
        auto xs = std::vector<X>();
        auto ys = std::vector<Y>();
        for_each_x([&](X const& x) -> void { xs.push_back(x); });
        for_each_y([&](Y const& y) -> void { ys.push_back(y); });
        auto wrong = 0;
        for (auto const& x : xs) {
                for (auto const& y : ys) {
                        wrong += static_cast<int>(not agrees(x, y));
                }
        }
        return wrong;
}

} // namespace

// Every pair of inputs of every sequence column of ours against its kind over the other Block.
BOOST_AUTO_TEST_CASE(AgreesWithLexicographicalCompareOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                using Y = test::algorithm::partner_t<X>;
                BOOST_CHECK_EQUAL((pairwise_disagreements<X, Y>([](auto f) -> void { test::algorithm::for_each_sequence<X>(f); }, [](auto f) -> void { test::algorithm::for_each_sequence<Y>(f); })), 0);
        });
}

// Every pair of inputs of every set column of ours against its kind over the other Block.
BOOST_AUTO_TEST_CASE(AgreesWithLexicographicalCompareOverEverySetColumn)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y = test::algorithm::partner_t<X>;
                BOOST_CHECK_EQUAL((pairwise_disagreements<X, Y>([](auto f) -> void { test::algorithm::for_each_set<X>(f); }, [](auto f) -> void { test::algorithm::for_each_set<Y>(f); })), 0);
        });
}

// In a constant expression, and over two of one reading and one width kind alone.
BOOST_AUTO_TEST_CASE(ComparesOneReadingAndOneWidthKindAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 70>())));
        static_assert(agrees(xstd::bit_fixed_set<70>{1UZ, 65UZ}, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 70>{1UZ, 66UZ}));
        static_assert(comparable<xstd::bit_array<8>, xstd::basic_bit_array<std::uint8_t, 8>> and comparable<xstd::bit_fixed_set<8>, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 8>>);
        static_assert(not comparable<xstd::bit_array<8>, xstd::bit_vector> and not comparable<xstd::bit_fixed_set<8>, xstd::bit_set> and not comparable<std::vector<bool>, std::vector<bool>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Two iterator pairs, in both namespaces, against another sequence one bool apart.
BOOST_AUTO_TEST_CASE(ComparesBetweenTwoPairsOfIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto other       = xstd::bit_vector(first, last);
                auto const alike = [&] -> bool {
                        auto const want = xstd::ranges::bit_lexicographical_compare(w, other);
                        return xstd::ranges::bit_lexicographical_compare(first, last, other.begin(), other.end()) == want and xstd::bit_lexicographical_compare(first, last, other.begin(), other.end()) == want and xstd::ranges::bit_lexicographical_compare(other.begin(), other.end(), first, last) == xstd::ranges::bit_lexicographical_compare(other, w);
                };
                auto right = alike();
                if (not other.empty()) {
                        auto const mid = other.size() / 2UZ;
                        other[mid]     = not other[mid];
                        right          = right and alike();
                        other[mid]     = not other[mid];
                }
                other.push_back(false);
                return right and alike() and xstd::ranges::bit_lexicographical_compare(w, other);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(lexicographical_compare_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not lexicographical_compare_between<std::vector<bool>::const_iterator>);
}

// Windows of every set column of ours against windows of its kind over the other Block, as their keys compare.
BOOST_AUTO_TEST_CASE(AgreesWithLexicographicalCompareOverWindowsOfSets)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y    = test::algorithm::partner_t<X>;
                auto wrong = 0;
                test::algorithm::for_each_input_pair<X, Y>([&](X const& x, Y const& y) -> void {
                        test::algorithm::for_each_window_pair(x, y, [&](auto f1, auto l1, auto f2, auto l2, auto const& k1, auto const& k2) -> void {
                                auto const expected = std::lexicographical_compare(k1.begin(), k1.end(), k2.begin(), k2.end());
                                wrong += static_cast<int>(xstd::ranges::bit_lexicographical_compare(f1, l1, f2, l2) != expected or xstd::bit_lexicographical_compare(f1, l1, f2, l2) != expected);
                        });
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

BOOST_AUTO_TEST_SUITE_END()
