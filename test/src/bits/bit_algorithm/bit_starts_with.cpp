//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/for_each_type.hpp>                      // for_each_type
#include <xstd/bits/bit_algorithm/bit_starts_with.hpp> // bit_starts_with
#include <xstd/bits/bit_array.hpp>                     // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>         // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>             // bit_span
#include <boost/test/unit_test.hpp>                    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                   // equal
#include <cstdint>                                     // uint16_t, uint8_t
#include <ranges>                                      // begin, end, iterator_t, ssize
#include <vector>                                      // vector

BOOST_AUTO_TEST_SUITE(BitStartsWith)

namespace {

template<class I>
concept between = requires (I i) { xstd::ranges::bit_starts_with(i, i, i, i); };

template<class R1, class R2>
concept callable = requires (R1 const& r1, R2 const& r2) { xstd::ranges::bit_starts_with(r1, r2); };

// The standard's model: libstdc++ before version 16 has no std::ranges::starts_with or ends_with.
template<class R1, class R2>
[[nodiscard]] constexpr auto model(R1 const& r1, R2 const& r2)
        -> bool
{
        auto const n1 = std::ranges::ssize(r1);
        auto const n2 = std::ranges::ssize(r2);
        return n2 <= n1 and std::ranges::equal(std::ranges::begin(r1) + 0, std::ranges::begin(r1) + 0 + n2, std::ranges::begin(r2), std::ranges::end(r2));
}

// The algorithm and std::ranges::starts_with over r1 and r2: the same answer.
template<class R1, class R2>
[[nodiscard]] constexpr auto agrees(R1 const& r1, R2 const& r2)
        -> bool
{
        return xstd::ranges::bit_starts_with(r1, r2) == model(r1, r2);
}

// The algorithm over every pair of windows of a and of b, against std::ranges::starts_with.
template<class A, class B>
[[nodiscard]] auto disagreements_over_windows(A const& a, B const& b)
        -> int
{
        auto wrong = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w1) -> void {
                test::algorithm::for_each_window(xstd::bit_span(b), [&](auto const& w2) -> void { wrong += static_cast<int>(not agrees(w1, w2)); });
        });
        return wrong;
}

} // namespace

// Every input of every sequence column of ours against itself, its halves and the four short patterns.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySequenceColumn)
{
        auto const one  = xstd::bit_array<1>{true};
        auto const zero = xstd::bit_array<1>();
        auto const none = xstd::bit_array<0>();
        test::for_each_type<test::algorithm::sequences>([&]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void {
                        auto const s    = xstd::bit_span(x);
                        auto const half = s.size() / 2UZ;
                        wrong += static_cast<int>(not agrees(x, x)) + static_cast<int>(not agrees(x, s.subspan(0UZ, half))) + static_cast<int>(not agrees(x, s.subspan(half, s.size() - half)));
                        wrong += static_cast<int>(not agrees(x, one)) + static_cast<int>(not agrees(x, zero)) + static_cast<int>(not agrees(x, none)) + static_cast<int>(not agrees(one, x));
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// Every window of one narrow-block sequence against every window of another, offsets and lengths both ways.
BOOST_AUTO_TEST_CASE(EveryPairOfWindowsAgrees)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
        auto const b = test::algorithm::patterned(xstd::basic_bit_array<std::uint16_t, 11>());
        BOOST_CHECK_EQUAL(disagreements_over_windows(a, b), 0);
        BOOST_CHECK_EQUAL(disagreements_over_windows(a, a), 0);
}

// In a constant expression too, across block types, and over bools of ours alone.
BOOST_AUTO_TEST_CASE(AnswersAsTheStandardDoes)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>())));
        static_assert(agrees(xstd::bit_array<0>(), xstd::bit_array<0>()) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), xstd::bit_array<0>()));
        static_assert(callable<xstd::bit_array<8>, xstd::basic_bit_array<std::uint8_t, 3>> and not callable<std::vector<bool>, xstd::bit_array<8>> and not callable<xstd::bit_fixed_set<8>, xstd::bit_fixed_set<8>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two pairs of iterators, as the standard's iterator forms, against the same windows.
BOOST_AUTO_TEST_CASE(AnswersBetweenTwoPairsOfIterators)
{
        auto const a              = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 13>());
        auto const b              = test::algorithm::patterned(xstd::bit_array<5>());
        auto const agrees_between = [&](auto first, auto last, auto const& w) -> bool {
                return xstd::ranges::bit_starts_with(first, last, b.begin(), b.end()) == xstd::ranges::bit_starts_with(w, b);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(a, agrees_between), 0);
        static_assert(between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
