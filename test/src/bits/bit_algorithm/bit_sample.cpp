//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>              // bools_of, for_each_sequence, offsets, patterned, sequences, striped_vector
#include <test/for_each_type.hpp>                    // for_each_type
#include <test/spec/random.hpp>                      // seed
#include <xstd/bits/bit_algorithm/bit_sample.hpp>    // bit_sample
#include <xstd/bits/bit_algorithm/detail/random.hpp> // draw_pair_below, widest_pair
#include <xstd/bits/bit_array.hpp>                   // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>       // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>           // bit_span
#include <xstd/bits/bit_vector.hpp>                  // bit_vector
#include <boost/test/unit_test.hpp>                  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                 // count, min
#include <array>                                     // array
#include <concepts>                                  // same_as
#include <cstddef>                                   // ptrdiff_t, size_t
#include <cstdint>                                   // uint64_t, uint8_t
#include <cstdlib>                                   // abs
#include <random>                                    // minstd_rand, mt19937_64
#include <ranges>                                    // iota, iterator_t, size
#include <utility>                                   // declval, exchange, pair
#include <vector>                                    // vector

BOOST_AUTO_TEST_SUITE(BitSample)

namespace {

template<class I>
concept sample_between = requires (I i, std::mt19937_64 g) { xstd::ranges::bit_sample(i, i, xstd::bit_vector().begin(), 1, g); xstd::bit_sample(i, i, xstd::bit_vector().begin(), 1, g); };

template<class R, class O>
concept sampleable = requires (R const& r, O out, std::mt19937_64 g) { xstd::ranges::bit_sample(r, out, 1, g); };

// Whether sampling n of r into a striped destination over Block writes min(n, size) bools in order and no others.
template<class Block, class R>
[[nodiscard]] auto samples(R const& r, std::size_t offset, std::ptrdiff_t n, std::mt19937_64& g)
        -> bool
{
        auto const source = test::algorithm::bools_of(r);
        auto const k      = std::ranges::min(static_cast<std::size_t>(n), source.size());
        auto dst          = test::algorithm::striped_vector<Block>(offset + k + 5UZ);
        auto const before = test::algorithm::bools_of(dst);
        auto const d      = static_cast<std::ptrdiff_t>(offset);
        auto const out    = xstd::ranges::bit_sample(r, dst.begin() + d, n, g);
        auto const after  = test::algorithm::bools_of(dst);
        auto const drawn  = std::vector<bool>(after.begin() + d, after.begin() + d + static_cast<std::ptrdiff_t>(k));
        auto const ones   = std::ranges::count(drawn, true);
        auto const fits   = ones <= std::ranges::count(source, true) and std::ranges::ssize(drawn) - ones <= std::ranges::count(source, false);
        auto const whole  = k < source.size() or drawn == source;
        auto const kept   = std::vector<bool>(after.begin(), after.begin() + d) == std::vector<bool>(before.begin(), before.begin() + d) and std::vector<bool>(after.begin() + d + static_cast<std::ptrdiff_t>(k), after.end()) == std::vector<bool>(before.begin() + d + static_cast<std::ptrdiff_t>(k), before.end());
        return out - dst.begin() == d + static_cast<std::ptrdiff_t>(k) and fits and whole and kept;
}

// None, one, half, all and more than all of r, into either block width at every offset.
template<class R>
[[nodiscard]] auto failures(R const& r, std::mt19937_64& g)
        -> int
{
        auto const n = static_cast<std::ptrdiff_t>(std::ranges::size(r));
        auto wrong   = 0;
        for (auto const offset : test::algorithm::offsets) {
                for (auto const count : {std::ptrdiff_t{0}, std::ptrdiff_t{1}, n / 2, n, n + 3}) {
                        wrong += static_cast<int>(not samples<std::uint8_t>(r, offset, count, g)) + static_cast<int>(not samples<std::uint64_t>(r, offset, count, g));
                }
        }
        return wrong;
}

// A generator whose first word is zero and whose others are its engine's.
struct after_a_zero
{
        using result_type = std::mt19937_64::result_type;

        std::mt19937_64 engine;
        bool started = false;

        [[nodiscard]] static constexpr auto min() noexcept
                -> result_type
        {
                return std::mt19937_64::min();
        }

        [[nodiscard]] static constexpr auto max() noexcept
                -> result_type
        {
                return std::mt19937_64::max();
        }

        [[nodiscard]] auto operator()()
                -> result_type
        {
                return std::exchange(started, true) ? engine() : result_type{0};
        }
};

} // namespace

// Every input of every column of ours and the whole views over them: the count, the order and the bounds written.
BOOST_AUTO_TEST_CASE(SamplesInOrderOverEveryColumn)
{
        auto g = std::mt19937_64(test::spec::random::seed());
        test::for_each_type<test::algorithm::sequences>([&]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += failures(x, g) + failures(xstd::bit_span(x), g); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// Two of 0011 draw 00, 01 and 11 one, four and one times in six, as every pair of positions is equally likely.
BOOST_AUTO_TEST_CASE(EveryPairOfPositionsIsEquallyLikely)
{
        auto const likely = [](auto a, auto g) -> bool {
                a[2]                 = true;
                a[3]                 = true;
                auto seen            = std::array<int, 4>();
                constexpr auto draws = 6000;
                for ([[maybe_unused]] auto const i : std::views::iota(0, draws)) {
                        auto out = xstd::bit_array<2>();
                        static_cast<void>(xstd::ranges::bit_sample(a, out.begin(), 2, g));
                        ++seen[(out[0] ? 2UZ : 0UZ) + (out[1] ? 1UZ : 0UZ)];
                }
                return seen[2] == 0 and 800 < seen[0] and seen[0] < 1200 and 800 < seen[3] and seen[3] < 1200 and 3700 < seen[1] and seen[1] < 4300;
        };
        BOOST_CHECK(likely(xstd::bit_array<4>(), std::mt19937_64(test::spec::random::seed())));
        BOOST_CHECK(likely(xstd::bit_vector(4UZ), std::mt19937_64(test::spec::random::seed())));
        BOOST_CHECK(likely(xstd::bit_vector(4UZ), std::minstd_rand(static_cast<std::minstd_rand::result_type>(test::spec::random::seed()))));
}

// Whether few or most are taken, each of twelve positions, over two blocks or in a vector, is taken equally often.
BOOST_AUTO_TEST_CASE(EveryPositionIsEquallyLikely)
{
        auto g            = std::mt19937_64(test::spec::random::seed());
        auto const uneven = [&](auto const& zeros, int few) -> int {
                constexpr auto draws = 8000;
                auto wrong           = 0;
                for (auto const at : std::views::iota(0UZ, 12UZ)) {
                        auto a   = zeros;
                        a[at]    = true;
                        auto hit = 0;
                        for ([[maybe_unused]] auto const i : std::views::iota(0, draws)) {
                                auto out = xstd::bit_array<12>();
                                static_cast<void>(xstd::ranges::bit_sample(a, out.begin(), few, g));
                                hit += static_cast<int>(std::ranges::count(out, true));
                        }
                        // Six standard deviations of a binomial at few / 12.
                        wrong += static_cast<int>(std::abs(hit - (draws * few / 12)) > 233);
                }
                return wrong;
        };
        for (auto const few : {3, 9}) {
                BOOST_CHECK_EQUAL(uneven(xstd::basic_bit_array<std::uint8_t, 12>(), few), 0);
                BOOST_CHECK_EQUAL(uneven(xstd::bit_vector(12UZ), few), 0);
        }
}

// A zero word would draw some pairs once too often: it is passed over, and the next word decides as if it came first.
BOOST_AUTO_TEST_CASE(AWordTooManyIsDrawnAgain)
{
        auto const a  = test::algorithm::patterned(xstd::bit_vector(12UZ));
        auto plain    = std::mt19937_64(test::spec::random::seed());
        auto led      = after_a_zero{.engine = std::mt19937_64(test::spec::random::seed())};
        auto expected = xstd::bit_array<6>();
        auto actual   = xstd::bit_array<6>();
        static_cast<void>(xstd::ranges::bit_sample(a, expected.begin(), 6, plain));
        static_cast<void>(xstd::ranges::bit_sample(a, actual.begin(), 6, led));
        BOOST_CHECK(actual == expected);
        BOOST_CHECK_EQUAL(led.engine(), plain());
}

// No word is one too many where the bounds' product is a power of two: a zero word is taken as it comes.
BOOST_AUTO_TEST_CASE(AZeroWordCountsWhereItIsNotOneTooMany)
{
        auto const a = test::algorithm::patterned(xstd::bit_vector(2UZ));
        auto plain   = std::mt19937_64(test::spec::random::seed());
        auto led     = after_a_zero{.engine = std::mt19937_64(test::spec::random::seed())};
        auto out     = xstd::bit_array<2>();
        static_cast<void>(xstd::ranges::bit_sample(a, out.begin(), 2, led));
        BOOST_CHECK(out[0] == a[0] and out[1] == a[1]);
        BOOST_CHECK_EQUAL(led.engine(), plain());
}

// Bounds too wide for one word to hold both draws take a word each.
BOOST_AUTO_TEST_CASE(WideBoundsDrawAWordEach)
{
        constexpr auto widest = xstd::bits::detail::widest_pair;
        auto g                = std::mt19937_64(test::spec::random::seed());
        for (auto const& [a, b] : {std::pair(widest, widest), std::pair(widest, widest + 1U), std::pair(widest + 2U, widest + 1U)}) {
                auto const [one, other] = xstd::bits::detail::draw_pair_below(g, a, b);
                BOOST_CHECK(one < a and other < b);
        }
}

// From any bools of ours into a mutable iterator of ours, with a generator taken by reference or as a temporary.
BOOST_AUTO_TEST_CASE(SamplesBetweenOurSequencesAlone)
{
        using A  = xstd::bit_array<8>;
        using It = std::ranges::iterator_t<A>;
        static_assert(sampleable<A, std::ranges::iterator_t<xstd::bit_vector>> and not sampleable<A, std::ranges::iterator_t<A const>> and not sampleable<A, std::vector<bool>::iterator>);
        static_assert(not sampleable<std::vector<bool>, It> and not sampleable<xstd::bit_fixed_set<8>, It>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_sample(A(), std::declval<It>(), 1, std::declval<std::mt19937_64>())), It>);
        auto const a = test::algorithm::patterned(xstd::bit_array<70>());
        auto b       = xstd::bit_array<70>();
        BOOST_CHECK(xstd::ranges::bit_sample(a, b.begin(), 70, std::mt19937_64(test::spec::random::seed())) == b.end() and b == a);
}

// From two iterators, as std::ranges::sample and std::sample, as many as the window over the same positions samples.
BOOST_AUTO_TEST_CASE(SamplesFromBetweenTwoIterators)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        for (auto const lo : std::views::iota(0UZ, std::ranges::size(a) + 1UZ)) {
                for (auto const hi : std::views::iota(lo, std::ranges::size(a) + 1UZ)) {
                        auto const first = a.begin() + static_cast<std::ptrdiff_t>(lo);
                        auto const last  = a.begin() + static_cast<std::ptrdiff_t>(hi);
                        auto all         = xstd::bit_vector(30UZ);
                        auto some        = all;
                        auto const n     = static_cast<std::ptrdiff_t>(hi - lo);
                        auto const whole = xstd::ranges::bit_sample(first, last, all.begin(), n, std::mt19937_64(test::spec::random::seed()));
                        auto const half  = xstd::bit_sample(first, last, some.begin() + 1, n / 2, std::mt19937_64(test::spec::random::seed()));
                        wrong += static_cast<int>(whole - all.begin() != n or test::algorithm::bools_of(xstd::bit_span(all).first(hi - lo)) != test::algorithm::bools_of(xstd::bit_span(a).subspan(lo, hi - lo)) or half - some.begin() != 1 + (n / 2));
                }
        }
        BOOST_CHECK_EQUAL(wrong, 0);
        static_assert(sample_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not sample_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
