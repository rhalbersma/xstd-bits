//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>           // bools_of, in_pattern, offsets, patterned, striped_vector
#include <xstd/bits/bit_algorithm/bit_copy_n.hpp> // bit_copy_n
#include <xstd/bits/bit_array.hpp>                // bit_array
#include <xstd/bits/bit_vector.hpp>               // basic_bit_vector, bit_vector
#include <boost/test/unit_test.hpp>               // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                              // copy_n, copy_n_result
#include <array>                                  // array
#include <concepts>                               // same_as
#include <cstddef>                                // ptrdiff_t, size_t
#include <cstdint>                                // uint64_t, uint8_t
#include <iterator>                               // iter_difference_t
#include <ranges>                                 // iterator_t
#include <utility>                                // declval
#include <vector>                                 // vector

BOOST_AUTO_TEST_SUITE(BitCopyN)

namespace {

template<class I>
concept copy_n_from = requires (I i) { xstd::ranges::bit_copy_n(i, std::iter_difference_t<I>(), xstd::bit_vector().begin()); xstd::bit_copy_n(i, std::iter_difference_t<I>(), xstd::bit_vector().begin()); };

template<class O>
concept copy_n_into = requires (O out) { xstd::ranges::bit_copy_n(xstd::bit_vector().cbegin(), 0, out); };

// The counts copied: none, one, short of a block, across one, and two blocks and more.
constexpr auto counts = std::array{0, 1, 7, 9, 63, 65, 130};

// The algorithm and std::ranges::copy_n of n bools from an offset in a patterned source, into another over Block.
template<class Block>
[[nodiscard]] auto agrees(std::size_t from, std::size_t to, std::ptrdiff_t n)
        -> bool
{
        auto const src  = test::algorithm::patterned(xstd::bit_vector(from + static_cast<std::size_t>(n) + 3UZ));
        auto const bits = test::algorithm::bools_of(src);
        auto dst        = test::algorithm::striped_vector<Block>(to + static_cast<std::size_t>(n) + 5UZ);
        auto model      = test::algorithm::bools_of(dst);
        auto classic    = dst;
        auto const s    = static_cast<std::ptrdiff_t>(from);
        auto const d    = static_cast<std::ptrdiff_t>(to);
        auto const want = std::ranges::copy_n(bits.begin() + s, n, model.begin() + d);
        auto const got  = xstd::ranges::bit_copy_n(src.begin() + s, n, dst.begin() + d);
        auto const end  = xstd::bit_copy_n(src.begin() + s, n, classic.begin() + d);
        return got.in - src.begin() == want.in - bits.begin() and got.out - dst.begin() == want.out - model.begin() and end == classic.begin() + (want.out - model.begin()) and test::algorithm::bools_of(dst) == model and classic == dst;
}

} // namespace

// Every count from either side of a block boundary, into every offset of either block width.
BOOST_AUTO_TEST_CASE(AgreesWithRangesCopyNAtEveryOffset)
{
        auto wrong = 0;
        for (auto const from : {0UZ, 5UZ, 64UZ}) {
                for (auto const to : test::algorithm::offsets) {
                        for (auto const n : counts) {
                                wrong += static_cast<int>(not agrees<std::uint8_t>(from, to, n)) + static_cast<int>(not agrees<std::uint64_t>(from, to, n));
                        }
                }
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// A negative count copies nothing and answers where it started, as std::copy_n does.
BOOST_AUTO_TEST_CASE(ANegativeCountCopiesNothing)
{
        auto const src = test::algorithm::patterned(xstd::bit_vector(20UZ));
        auto dst       = test::algorithm::striped_vector<std::uint8_t>(20UZ);
        auto const w   = dst;
        auto const got = xstd::ranges::bit_copy_n(src.begin() + 2, -3, dst.begin() + 4);
        BOOST_CHECK(got.in == src.begin() + 2 and got.out == dst.begin() + 4);
        BOOST_CHECK(xstd::bit_copy_n(src.begin() + 2, -3, dst.begin() + 4) == dst.begin() + 4);
        BOOST_CHECK(dst == w);
}

// In a constant expression, from any iterator of ours into a mutable one of ours alone.
BOOST_AUTO_TEST_CASE(CopiesBetweenOurIteratorsAlone)
{
        static_assert([] -> bool {
                auto const a = test::algorithm::patterned(xstd::bit_array<70>());
                auto b       = xstd::bit_array<70>();
                auto const r = xstd::ranges::bit_copy_n(a.begin() + 2, 60, b.begin() + 5);
                return r.in == a.begin() + 62 and r.out == b.begin() + 65 and test::algorithm::bools_of(b)[5] == test::algorithm::in_pattern(2UZ);
        }());
        using It = std::ranges::iterator_t<xstd::bit_array<8>>;
        static_assert(copy_n_from<std::ranges::iterator_t<xstd::bit_array<8> const>> and not copy_n_from<std::vector<bool>::const_iterator>);
        static_assert(copy_n_into<It> and not copy_n_into<std::ranges::iterator_t<xstd::bit_array<8> const>> and not copy_n_into<std::vector<bool>::iterator>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_copy_n(std::declval<It>(), 1, std::declval<It>())), std::ranges::copy_n_result<It, It>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

BOOST_AUTO_TEST_SUITE_END()
