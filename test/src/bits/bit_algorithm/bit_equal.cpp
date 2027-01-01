//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/partner.hpp>            // partner_t
#include <test/algorithm/sequences.hpp>          // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/algorithm/sets.hpp>               // for_each_input_pair, for_each_set, for_each_window_pair, sets
#include <test/block_types.hpp>                  // digits_v, long_window_block_types
#include <test/for_each_type.hpp>                // for_each_type
#include <xstd/bits/bit_algorithm/bit_copy.hpp>  // bit_copy
#include <xstd/bits/bit_algorithm/bit_equal.hpp> // bit_equal
#include <xstd/bits/bit_array.hpp>               // basic_bit_array, bit_array
#include <xstd/bits/bit_inplace_vector.hpp>      // basic_bit_inplace_vector
#include <xstd/bits/bit_set/bit_fixed_set.hpp>   // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp> // bit_key_mapping
#include <xstd/bits/bit_set/bit_set.hpp>         // bit_set
#include <xstd/bits/bit_set/bit_set_view.hpp>    // bit_set_view
#include <xstd/bits/bit_span/bit_span.hpp>       // bit_span
#include <xstd/bits/bit_vector.hpp>              // basic_bit_vector, bit_vector
#include <boost/test/unit_test.hpp>              // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                             // equal
#include <cstddef>                               // size_t
#include <cstdint>                               // uint64_t, uint8_t
#include <functional>                            // greater
#include <ranges>                                // iota, iterator_t, range_value_t
#include <vector>                                // vector

BOOST_AUTO_TEST_SUITE(BitEqual)

namespace {

template<class I>
concept equal_between = requires (I i) { xstd::ranges::bit_equal(i, i, i, i); xstd::bit_equal(i, i, i); xstd::bit_equal(i, i, i, i); };

template<class R1, class R2>
concept comparable = requires (R1 const& r1, R2 const& r2) { xstd::ranges::bit_equal(r1, r2); };

// The algorithm on r1 and r2 and std::ranges::equal on their elements in iteration order, either way round.
template<class R1, class R2>
[[nodiscard]] constexpr auto agrees(R1 const& r1, R2 const& r2)
        -> bool
{
        auto const model = [](auto const& a, auto const& b) -> bool { return std::ranges::equal(a, b); };
        auto const x     = std::vector<std::ranges::range_value_t<R1>>(r1.begin(), r1.end());
        auto const y     = std::vector<std::ranges::range_value_t<R2>>(r2.begin(), r2.end());
        return xstd::ranges::bit_equal(r1, r2) == model(x, y) and xstd::ranges::bit_equal(r2, r1) == model(y, x);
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

// Whether the range form over w and every iterator form over [first, last) find other equal.
template<class I, class W, class V>
[[nodiscard]] constexpr auto equal_in_every_form(I first, I last, W const& w, V const& other)
        -> bool
{
        return xstd::ranges::bit_equal(w, other) and xstd::ranges::bit_equal(first, last, other.begin(), other.end()) and xstd::bit_equal(first, last, other.begin()) and xstd::bit_equal(first, last, other.begin(), other.end());
}

// Whether any of them does.
template<class I, class W, class V>
[[nodiscard]] constexpr auto equal_in_any_form(I first, I last, W const& w, V const& other)
        -> bool
{
        return xstd::ranges::bit_equal(w, other) or xstd::ranges::bit_equal(first, last, other.begin(), other.end()) or xstd::bit_equal(first, last, other.begin()) or xstd::bit_equal(first, last, other.begin(), other.end());
}

} // namespace

// Every pair of inputs of every sequence column of ours, against itself and against its kind over the other Block.
BOOST_AUTO_TEST_CASE(AgreesWithRangesEqualOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                using Y      = test::algorithm::partner_t<X>;
                auto const x = inputs<X>([](auto f) -> void { test::algorithm::for_each_sequence<X>(f); });
                auto const y = inputs<Y>([](auto f) -> void { test::algorithm::for_each_sequence<Y>(f); });
                BOOST_CHECK_EQUAL(pairwise_disagreements(x, x) + pairwise_disagreements(x, y), 0);
        });
}

// Every pair of inputs of every set column of ours, either direction, and against its kind over the other Block.
BOOST_AUTO_TEST_CASE(AgreesWithRangesEqualOverEverySetColumn)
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

// Between two pairs of iterators, as std::ranges::equal and as std::equal, against another sequence one bool apart.
BOOST_AUTO_TEST_CASE(EqualBetweenTwoPairsOfIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto other      = xstd::bit_vector(first, last);
                auto const same = equal_in_every_form(first, last, w, other);
                if (other.empty()) {
                        return same;
                }
                other[other.size() / 2UZ] = not other[other.size() / 2UZ];
                return same and not equal_in_any_form(first, last, w, other);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert([agrees] -> bool {
                auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
                return agrees(a.begin() + 3, a.end() - 1, xstd::bit_span(a).subspan(3UZ, 9UZ));
        }());
        static_assert(equal_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not equal_between<std::vector<bool>::const_iterator>);
}

// Windows of every set column of ours against windows of its kind over the other Block, as their keys compare.
BOOST_AUTO_TEST_CASE(AgreesWithRangesEqualOverWindowsOfSets)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                using Y    = test::algorithm::partner_t<X>;
                auto wrong = 0;
                test::algorithm::for_each_input_pair<X, Y>([&](X const& x, Y const& y) -> void {
                        test::algorithm::for_each_window_pair(x, y, [&](auto f1, auto l1, auto f2, auto l2, auto const& k1, auto const& k2) -> void {
                                auto const expected = std::ranges::equal(k1, k2);
                                wrong += static_cast<int>(xstd::ranges::bit_equal(f1, l1, f2, l2) != expected or xstd::bit_equal(f1, l1, f2, l2) != expected);
                        });
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// Windows of nothing up to many blocks, aligned with each other or not, one bit flipped in the head, middle or tail.
BOOST_AUTO_TEST_CASE(WindowsOfEveryLengthCompareAtEveryAlignment)
{
        test::for_each_type<test::long_window_block_types>([]<class Block> -> void {
                constexpr auto eighth = test::digits_v<Block> / 8UZ;
                auto const a          = test::algorithm::patterned(xstd::basic_bit_vector<std::vector<Block>>(300UZ * eighth));
                auto wrong            = 0;
                for (auto const i : std::views::iota(0UZ, 9UZ)) {
                        for (auto const j : std::views::iota(0UZ, 9UZ)) {
                                for (auto const len : {1UZ, 5UZ, 8UZ, 9UZ, 24UZ, 100UZ, 292UZ}) {
                                        auto const x = xstd::bit_span(a).subspan(i * eighth, len * eighth);
                                        auto b       = a;
                                        auto const y = xstd::bit_span(b).subspan(j * eighth, len * eighth);
                                        xstd::ranges::bit_copy(x, y.begin());
                                        wrong += static_cast<int>(not xstd::ranges::bit_equal(x, y));
                                        wrong += static_cast<int>(not xstd::ranges::bit_equal(x.subspan(0UZ, 0UZ), y.subspan(0UZ, 0UZ)));
                                        for (auto const at : {0UZ, x.size() / 2UZ, x.size() - 1UZ}) {
                                                y[at] = not y[at];
                                                wrong += static_cast<int>(xstd::ranges::bit_equal(x, y));
                                                y[at] = not y[at];
                                        }
                                }
                        }
                }
                BOOST_CHECK_EQUAL(wrong, 0);
        });
        // From inside a block to the end of whole blocks, where a constant expression rejects one compared past the last.
        static_assert([] -> bool {
                auto const x = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 24>());
                auto const y = x;
                return xstd::ranges::bit_equal(xstd::bit_span(x).subspan(1UZ), xstd::bit_span(y).subspan(1UZ));
        }());
}

BOOST_AUTO_TEST_SUITE_END()
