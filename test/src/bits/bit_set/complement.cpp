//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/bits/bit_set.hpp>                    // basic_bit_fixed_set, basic_bit_set, bit_fixed_set, bit_set, complement
#include <xstd/bits/bit_set/bit_inplace_set.hpp>    // basic_bit_inplace_set, bit_inplace_set
#include <xstd/bits/bit_set/detail/set_adaptor.hpp> // complement
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                // equal, set_difference
#include <cstddef>                                  // size_t
#include <cstdint>                                  // uint8_t
#include <iterator>                                 // back_inserter
#include <ranges>                                   // iota
#include <vector>                                   // vector

BOOST_AUTO_TEST_SUITE(BitSetComplement)

namespace {

template<class X>
concept has_tilde = requires (X const& x) { ~x; };

// The keys below n less those of x, as [set.difference] gives them, against the complement below n.
template<class X>
[[nodiscard]] auto agrees(X const& x, std::size_t n)
        -> bool
{
        auto expected = std::vector<std::size_t>();
        std::ranges::set_difference(std::views::iota(0UZ, n), x, std::back_inserter(expected));
        auto const actual = xstd::complement(x, n);
        return std::ranges::equal(actual, expected) and actual.size() == expected.size() and actual == X(expected.begin(), expected.end());
}

// No key, every key, every third and the highest alone, below each bound a capacity of N has.
template<class X>
[[nodiscard]] auto disagreements(std::size_t top)
        -> int
{
        auto result = 0;
        for (auto const width : std::views::iota(0UZ, top + 1UZ)) {
                auto third = X();
                auto all   = X();
                auto high  = X();
                for (auto const k : std::views::iota(0UZ, width)) {
                        all.insert(k);
                        if (k % 3UZ == 0UZ) {
                                third.insert(k);
                        }
                        if (k + 1UZ == width) {
                                high.insert(k);
                        }
                }
                for (auto const n : std::views::iota(0UZ, top + 1UZ)) {
                        for (auto const& x : {X(), third, all, high}) {
                                result += static_cast<int>(not agrees(x, n));
                        }
                }
        }
        return result;
}

} // namespace

// Below, at and above each block boundary, whatever the set holds past the bound.
BOOST_AUTO_TEST_CASE(ItHoldsTheKeysBelowTheBoundThatTheSetLacks)
{
        BOOST_CHECK_EQUAL((disagreements<xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>>(26UZ)), 0);
        BOOST_CHECK_EQUAL((disagreements<xstd::basic_bit_inplace_set<std::size_t, std::uint8_t, 21>>(21UZ)), 0);
        BOOST_CHECK_EQUAL((disagreements<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 5>>(5UZ)), 0);
        BOOST_CHECK_EQUAL((disagreements<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 13>>(13UZ)), 0);
        BOOST_CHECK_EQUAL((disagreements<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 21>>(21UZ)), 0);
        BOOST_CHECK(agrees(xstd::bit_set{1UZ, 200UZ}, 130UZ));
        BOOST_CHECK(agrees(xstd::bit_set{1UZ}, 1'000UZ));
}

// Twice is the identity below the bound.
BOOST_AUTO_TEST_CASE(TwiceItIsTheIdentityBelowTheBound)
{
        auto const s = xstd::bit_set{1UZ, 64UZ, 99UZ};
        BOOST_CHECK(xstd::complement(xstd::complement(s, 100UZ), 100UZ) == s);
        BOOST_CHECK(complement(s, 100UZ).size() == 97UZ);
}

// The type names the universe of a fixed and of an inplace set, and none for a set that grows without bound.
BOOST_AUTO_TEST_CASE(TheTildeTakesTheUniverseTheTypeNames)
{
        static_assert(has_tilde<xstd::bit_fixed_set<64>> and has_tilde<xstd::bit_inplace_set<64>>);
        static_assert(not has_tilde<xstd::bit_set>);

        auto const f = xstd::bit_fixed_set<100>{1UZ, 64UZ, 99UZ};
        auto const i = xstd::bit_inplace_set<100>{1UZ, 64UZ, 99UZ};
        BOOST_CHECK(~f == xstd::complement(f, 100UZ));
        BOOST_CHECK(std::ranges::equal(~i, ~f));
        BOOST_CHECK(~~i == i);
        BOOST_CHECK((~xstd::bit_inplace_set<0>()).empty());
}

BOOST_AUTO_TEST_SUITE_END()
