//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                // bools_of, for_each_sequence, offsets, patterned, sequences, striped_vector, writes_through_iterators_as_window
#include <test/block_types.hpp>                        // digits_v, long_window_block_types
#include <test/for_each_type.hpp>                      // for_each_type
#include <xstd/bits/bit_algorithm/bit_swap_ranges.hpp> // bit_swap_ranges
#include <xstd/bits/bit_array.hpp>                     // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>         // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>             // bit_span
#include <xstd/bits/bit_vector.hpp>                    // basic_bit_vector, bit_vector
#include <boost/test/unit_test.hpp>                    // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                   // swap_ranges, swap_ranges_result
#include <concepts>                                    // same_as
#include <cstddef>                                     // ptrdiff_t, size_t
#include <cstdint>                                     // uint64_t, uint8_t
#include <ranges>                                      // begin, dangling, iterator_t, subrange
#include <utility>                                     // declval, forward
#include <vector>                                      // vector

BOOST_AUTO_TEST_SUITE(BitSwapRanges)

namespace {

template<class I>
concept swap_ranges_between = requires (I i) { xstd::ranges::bit_swap_ranges(i, i, i, i); xstd::bit_swap_ranges(i, i, i); };

template<class R1, class R2>
concept swappable = requires (R1&& r1, R2&& r2) { xstd::ranges::bit_swap_ranges(std::forward<R1>(r1), std::forward<R2>(r2)); };

// The algorithm and std::ranges::swap_ranges between x and a window of a striped sequence over Block.
template<class Block, class X>
[[nodiscard]] auto agrees(X x, std::size_t offset, std::size_t length)
        -> bool
{
        auto y          = test::algorithm::striped_vector<Block>(offset + length + 5UZ);
        auto xm         = test::algorithm::bools_of(x);
        auto ym         = test::algorithm::bools_of(y);
        auto const d    = static_cast<std::ptrdiff_t>(offset);
        auto const want = std::ranges::swap_ranges(xm, std::ranges::subrange(ym.begin() + d, ym.begin() + d + static_cast<std::ptrdiff_t>(length)));
        auto const w    = xstd::bit_span(y).subspan(offset, length);
        auto const got  = xstd::ranges::bit_swap_ranges(x, w);
        return got.in1 - x.begin() == want.in1 - xm.begin() and got.in2 - w.begin() == want.in2 - (ym.begin() + d) and test::algorithm::bools_of(x) == xm and test::algorithm::bools_of(y) == ym;
}

// Against a shorter, an equal and a longer window, of either block width at every offset.
template<class X>
[[nodiscard]] auto disagreements(X const& x)
        -> int
{
        auto const n = x.size();
        auto wrong   = 0;
        for (auto const offset : test::algorithm::offsets) {
                for (auto const length : {n / 2UZ, n, n + 9UZ}) {
                        wrong += static_cast<int>(not agrees<std::uint8_t>(x, offset, length)) + static_cast<int>(not agrees<std::uint64_t>(x, offset, length));
                }
        }
        return wrong;
}

} // namespace

// Every input of every column of ours, against windows over two block widths at aligned and unaligned offsets.
BOOST_AUTO_TEST_CASE(AgreesWithRangesSwapRangesOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += disagreements(x); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// In a constant expression, between writable bools of ours alone.
BOOST_AUTO_TEST_CASE(SwapsOurWritableSequencesAlone)
{
        static_assert([] -> bool {
                auto a       = test::algorithm::patterned(xstd::bit_array<70>());
                auto b       = xstd::bit_array<70>();
                auto const r = xstd::ranges::bit_swap_ranges(a, b);
                return r.in1 == a.end() and r.in2 == b.end() and test::algorithm::bools_of(b) == test::algorithm::bools_of(test::algorithm::patterned(xstd::bit_array<70>())) and test::algorithm::bools_of(a) == test::algorithm::bools_of(xstd::bit_array<70>());
        }());
        using A = xstd::bit_array<8>;
        static_assert(swappable<A&, xstd::bit_vector&> and swappable<A&, decltype(xstd::bit_span(std::declval<A&>()).subspan(1UZ, 3UZ))>);
        static_assert(not swappable<A const&, A&> and not swappable<A&, std::vector<bool>&> and not swappable<A&, xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_swap_ranges(A(), std::declval<A&>())), std::ranges::swap_ranges_result<std::ranges::dangling, std::ranges::iterator_t<A>>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::swap_ranges and std::swap_ranges, writing as the window of those bools does.
BOOST_AUTO_TEST_CASE(SwapsBetweenTwoPairsOfIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { auto other = xstd::bit_vector(70UZ, true); auto const n = last - first; auto const [in1, in2] = xstd::ranges::bit_swap_ranges(first, last, other.begin(), other.end()); return in1 == last and in2 - other.begin() == n; };
        auto const classic = [](auto first, auto last) -> bool { auto other = xstd::bit_vector(70UZ, true); auto const n = last - first; return xstd::bit_swap_ranges(first, last, other.begin()) - other.begin() == n; };
        auto const window  = [](auto w) -> void { auto other = xstd::bit_vector(70UZ, true); xstd::ranges::bit_swap_ranges(w, other); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), ranges, window) == 0);
        static_assert(swap_ranges_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not swap_ranges_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not swap_ranges_between<std::vector<bool>::iterator>);
}

// Windows of many blocks of one type, aligned with each other or not, past the blocks set aside at a time.
BOOST_AUTO_TEST_CASE(LongWindowsSwapAtEveryAlignment)
{
        test::for_each_type<test::long_window_block_types>([]<class Block> -> void {
                constexpr auto eighth = test::digits_v<Block> / 8UZ;
                auto const a          = test::algorithm::patterned(xstd::basic_bit_vector<std::vector<Block>>(1'300UZ * eighth));
                auto wrong            = 0;
                // The third of x's positions is one short of a block boundary, so its head is a single bit.
                for (auto const i : {0UZ, 3UZ * eighth, test::digits_v<Block> - 1UZ, test::digits_v<Block>}) {
                        for (auto const j : {0UZ, 3UZ, 5UZ, 8UZ}) {
                                for (auto const len : {9UZ, 12UZ, 24UZ, 600UZ, 1'290UZ}) {
                                        auto x        = a;
                                        auto y        = test::algorithm::striped_vector<Block>(a.size());
                                        auto xm       = test::algorithm::bools_of(x);
                                        auto ym       = test::algorithm::bools_of(y);
                                        auto const di = static_cast<std::ptrdiff_t>(i);
                                        auto const dj = static_cast<std::ptrdiff_t>(j * eighth);
                                        auto const n  = static_cast<std::ptrdiff_t>(len * eighth);
                                        std::ranges::swap_ranges(std::ranges::subrange(xm.begin() + di, xm.begin() + di + n), std::ranges::subrange(ym.begin() + dj, ym.begin() + dj + n));
                                        xstd::ranges::bit_swap_ranges(xstd::bit_span(x).subspan(i, len * eighth), xstd::bit_span(y).subspan(j * eighth, len * eighth));
                                        wrong += static_cast<int>(test::algorithm::bools_of(x) != xm or test::algorithm::bools_of(y) != ym);
                                }
                        }
                }
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

BOOST_AUTO_TEST_SUITE_END()
