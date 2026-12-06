//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/set/enums.hpp>                    // day
#include <xstd/bits/bit/shl.hpp>                 // shl
#include <xstd/bits/bit/shr.hpp>                 // shr
#include <xstd/bits/bit_set/bit_enum_set.hpp>    // bit_enum_set
#include <xstd/bits/bit_set/bit_fixed_set.hpp>   // bit_fixed_set
#include <xstd/bits/bit_set/bit_inplace_set.hpp> // bit_inplace_set
#include <xstd/bits/bit_set/bit_set.hpp>         // bit_set
#include <xstd/bits/bit_set/bit_set_view.hpp>    // bit_set_view
#include <xstd/ints/cstdint/int128.hpp>          // int128, uint128
#include <boost/test/unit_test.hpp>              // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_TEST_CONTEXT
#include <algorithm>                             // ranges::equal
#include <cstddef>                               // size_t
#include <cstdint>                               // int64_t, int8_t, uint8_t
#include <limits>                                // numeric_limits
#include <ranges>                                // iota
#include <set>                                   // set
#include <utility>                               // cmp_less, declval

namespace {

// The keys of x moved s positions up, those landing outside [0, width) dropped: what shr answers for -s.
template<class X>
[[nodiscard]] auto moved(X const& x, long long s, std::size_t width)
        -> std::set<std::size_t>
{
        auto nrv = std::set<std::size_t>();
        for (auto const k : x) {
                auto const p = static_cast<long long>(k) + s;
                if (0 <= p and std::cmp_less(p, width)) {
                        nrv.insert(static_cast<std::size_t>(p));
                }
        }
        return nrv;
}

// Whether shr takes X by value.
template<class X>
concept shifts = requires (X x) { xstd::shr(x, 1); };

} // namespace

BOOST_AUTO_TEST_SUITE(Shr)

// Every count in the domain, past the width and negative included, at one block and at two.
BOOST_AUTO_TEST_CASE(AStaticWidthShiftsByEveryCountAndDropsWhatLeavesIt)
{
        auto const one = xstd::bit_fixed_set<64>({0UZ, 1UZ, 31UZ, 62UZ, 63UZ});
        auto const two = xstd::bit_fixed_set<100>({0UZ, 1UZ, 63UZ, 64UZ, 98UZ, 99UZ});
        for (auto const s : std::views::iota(-130LL, 131LL)) {
                BOOST_TEST_CONTEXT("count " << s)
                {
                        BOOST_CHECK(std::ranges::equal(xstd::shr(one, s), moved(one, -s, 64UZ)));
                        BOOST_CHECK(std::ranges::equal(xstd::shr(two, s), moved(two, -s, 100UZ)));
                        BOOST_CHECK(xstd::shr(two, s) == xstd::shl(two, -s));
                }
        }
}

// The count's type changes nothing but which counts it can hold: the extremes of each empty the set.
BOOST_AUTO_TEST_CASE(EveryIntegerTypeIsACount)
{
        auto const x = xstd::bit_fixed_set<64>({3UZ, 40UZ});
        BOOST_CHECK(std::ranges::equal(xstd::shr(x, std::int8_t{3}), std::set<std::size_t>{0UZ, 37UZ}));
        BOOST_CHECK(std::ranges::equal(xstd::shr(x, std::uint8_t{4}), std::set<std::size_t>{36UZ}));
        BOOST_CHECK(xstd::shr(x, std::numeric_limits<std::int64_t>::min()).empty());
        BOOST_CHECK(xstd::shr(x, std::numeric_limits<std::size_t>::max()).empty());
#ifdef XSTD_HAS_INT128
        BOOST_CHECK(xstd::shr(x, std::numeric_limits<xstd::uint128>::max()).empty());
        BOOST_CHECK(std::ranges::equal(xstd::shr(x, xstd::int128{-1}), std::set<std::size_t>{4UZ, 41UZ}));
        BOOST_CHECK(std::ranges::equal(xstd::shr(x, xstd::int128{1}), std::set<std::size_t>{2UZ, 39UZ}));
        BOOST_CHECK(std::ranges::equal(xstd::shr(x, xstd::uint128{1}), std::set<std::size_t>{2UZ, 39UZ}));
#endif
}

// A run-time width grows towards max_size() as its <<= does, and an inplace capacity drops what passes it.
BOOST_AUTO_TEST_CASE(EveryOwnerShiftsAsItsOwnOperatorDoes)
{
        auto const grown = xstd::shl(xstd::bit_set({1UZ, 5UZ}), 100);
        BOOST_CHECK(std::ranges::equal(grown, std::set<std::size_t>{101UZ, 105UZ}));
        BOOST_CHECK(std::ranges::equal(xstd::shr(grown, 101), std::set<std::size_t>{0UZ, 4UZ}));
        BOOST_CHECK(xstd::shr(grown, std::numeric_limits<std::size_t>::max()).empty());
        BOOST_CHECK(std::ranges::equal(xstd::shr(xstd::bit_set({1UZ, 5UZ}), -100), grown));

        auto const held = xstd::bit_inplace_set<8>({1UZ, 5UZ});
        BOOST_CHECK(std::ranges::equal(xstd::shr(held, -2), std::set<std::size_t>{3UZ, 7UZ}));

        using test::set::day;
        auto const days = xstd::bit_enum_set<day>{day::mon, day::thu};
        BOOST_CHECK(std::ranges::equal(xstd::shr(days, 1), xstd::bit_enum_set<day>{day::wed}));
        BOOST_CHECK(xstd::shr(days, 5).empty());
}

// The total forms throw nothing where the set's own operators throw nothing.
BOOST_AUTO_TEST_CASE(AStaticWidthShiftThrowsNothing)
{
        auto const x = xstd::bit_fixed_set<64>();
        static_assert(noexcept(xstd::shr(x, 1)) and noexcept(xstd::shr(x, -1)) and noexcept(xstd::shr(x, 64)));
}

// A view refers to keys it does not own, so it is no set to shift by value: the copy would write through.
BOOST_AUTO_TEST_CASE(AViewIsNoSetToShift)
{
        using fixed = xstd::bit_fixed_set<64>;
        using view  = decltype(xstd::bit_set_view(std::declval<fixed&>()));
        static_assert(not shifts<view>);
        static_assert(shifts<fixed>);
}

BOOST_AUTO_TEST_SUITE_END()
