//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>            // bools_of, for_each_sequence, patterned, sequences
#include <test/for_each_type.hpp>                  // for_each_type
#include <test/spec/random.hpp>                    // seed
#include <xstd/bits/bit_algorithm/bit_shuffle.hpp> // bit_shuffle
#include <xstd/bits/bit_array.hpp>                 // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>     // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>         // bit_span
#include <boost/test/unit_test.hpp>                // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                               // count, count_if, fill_n, transform
#include <array>                                   // array
#include <bit>                                     // popcount
#include <concepts>                                // same_as
#include <cstddef>                                 // ptrdiff_t
#include <cstdint>                                 // uint8_t
#include <cstdlib>                                 // abs
#include <random>                                  // mt19937_64
#include <ranges>                                  // dangling, end, iota, iterator_t, size
#include <utility>                                 // declval, forward
#include <vector>                                  // vector

BOOST_AUTO_TEST_SUITE(BitShuffle)

namespace {

template<class I>
concept shuffle_between = requires (I i, std::mt19937_64 g) { xstd::ranges::bit_shuffle(i, i, g); xstd::bit_shuffle(i, i, g); };

template<class R>
concept shuffleable = requires (R&& r, std::mt19937_64 g) { xstd::ranges::bit_shuffle(std::forward<R>(r), g); };

// Whether shuffling x, as owner or whole view, keeps as many of each bool and answers its end.
template<class X>
[[nodiscard]] auto keeps_counts(X x, bool through_view, std::mt19937_64& g)
        -> bool
{
        auto const before = test::algorithm::bools_of(x);
        auto const ends   = [&](auto&& r) -> bool { return xstd::ranges::bit_shuffle(r, g) == std::ranges::end(r); };
        auto const ended  = through_view ? ends(xstd::bit_span(x)) : ends(x);
        return ended and std::ranges::count(test::algorithm::bools_of(x), true) == std::ranges::count(before, true);
}

} // namespace

// Every input of every column of ours, as an owner and through a whole view: as many ones as before, and the end.
BOOST_AUTO_TEST_CASE(KeepsEveryCountOverEveryColumn)
{
        auto g = std::mt19937_64(test::spec::random::seed());
        test::for_each_type<test::algorithm::sequences>([&]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not keeps_counts(x, false, g)) + static_cast<int>(not keeps_counts(x, true, g)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window permutes its own positions alone, at every offset and length, from the first iterator to the last too.
BOOST_AUTO_TEST_CASE(AWindowPermutesItsOwnPositionsAlone)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto g       = std::mt19937_64(test::spec::random::seed());
        auto wrong   = 0;
        for (auto const lo : std::views::iota(0UZ, std::ranges::size(a) + 1UZ)) {
                for (auto const hi : std::views::iota(lo, std::ranges::size(a) + 1UZ)) {
                        auto b       = a;
                        auto c       = a;
                        auto const l = static_cast<std::ptrdiff_t>(lo);
                        auto const h = static_cast<std::ptrdiff_t>(hi);
                        auto const w = xstd::bit_span(a).subspan(lo, hi - lo);
                        auto const r = xstd::ranges::bit_shuffle(b.begin() + l, b.begin() + h, g);
                        xstd::bit_shuffle(c.begin() + l, c.begin() + h, g);
                        for (auto const& x : {b, c}) {
                                auto const s = xstd::bit_span(x);
                                wrong += static_cast<int>(test::algorithm::bools_of(s.first(lo)) != test::algorithm::bools_of(xstd::bit_span(a).first(lo)) or test::algorithm::bools_of(s.subspan(hi)) != test::algorithm::bools_of(xstd::bit_span(a).subspan(hi)) or std::ranges::count(s.subspan(lo, hi - lo), true) != std::ranges::count(w, true));
                        }
                        wrong += static_cast<int>(r != b.begin() + h);
                }
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// Two ones among four positions land in each of the six arrangements about equally often.
BOOST_AUTO_TEST_CASE(EveryArrangementIsEquallyLikely)
{
        auto g               = std::mt19937_64(test::spec::random::seed());
        auto seen            = std::array<int, 16>();
        constexpr auto draws = 6000;
        for ([[maybe_unused]] auto const i : std::views::iota(0, draws)) {
                auto a = xstd::bit_array<4>();
                a[0]   = true;
                a[1]   = true;
                static_cast<void>(xstd::ranges::bit_shuffle(a, g));
                ++seen[(a[0] ? 1UZ : 0UZ) + (a[1] ? 2UZ : 0UZ) + (a[2] ? 4UZ : 0UZ) + (a[3] ? 8UZ : 0UZ)];
        }
        auto wrong = 0;
        for (auto const k : std::views::iota(0UZ, seen.size())) {
                auto const arranged = std::popcount(k) == 2;
                wrong += static_cast<int>(arranged ? not(850 < seen[k] and seen[k] < 1150) : seen[k] != 0);
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// Whether trues or falses are the rarer, each of twelve positions over two blocks is true as often as any other.
BOOST_AUTO_TEST_CASE(EveryPositionOfTwoBlocksIsEquallyLikely)
{
        auto g               = std::mt19937_64(test::spec::random::seed());
        constexpr auto draws = 8000;
        for (auto const ones : {3, 9}) {
                auto a = xstd::basic_bit_array<std::uint8_t, 12>();
                std::ranges::fill_n(a.begin(), ones, true);
                auto hits = std::array<int, 12>();
                for ([[maybe_unused]] auto const i : std::views::iota(0, draws)) {
                        static_cast<void>(xstd::ranges::bit_shuffle(a, g));
                        std::ranges::transform(hits, a, hits.begin(), [](int hit, bool x) -> int { return hit + static_cast<int>(x); });
                }
                // Six standard deviations of a binomial at ones / 12.
                BOOST_CHECK_EQUAL(std::ranges::count_if(hits, [&](int hit) -> bool { return std::abs(hit - (draws * ones / 12)) > 233; }), 0);
        }
}

// Over writable bools of ours alone, with a generator taken by reference or as a temporary.
BOOST_AUTO_TEST_CASE(ShufflesOurWritableSequencesAlone)
{
        static_assert(shuffleable<xstd::bit_array<8>&> and shuffleable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not shuffleable<xstd::bit_array<8> const&> and not shuffleable<std::vector<bool>&> and not shuffleable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_shuffle(xstd::bit_array<8>(), std::declval<std::mt19937_64>())), std::ranges::dangling>);
        static_assert(shuffle_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not shuffle_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not shuffle_between<std::vector<bool>::iterator>);
        auto a = xstd::bit_array<70>();
        BOOST_CHECK(xstd::ranges::bit_shuffle(a, std::mt19937_64(test::spec::random::seed())) == a.end() and std::ranges::count(a, true) == 0);
}

BOOST_AUTO_TEST_SUITE_END()
