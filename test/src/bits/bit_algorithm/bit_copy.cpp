//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>         // agrees_through_iterators, bools_of, for_each_sequence, for_each_window, offsets, patterned, sequences, striped_vector
#include <test/for_each_type.hpp>               // for_each_type
#include <xstd/bits/bit_algorithm/bit_copy.hpp> // bit_copy
#include <xstd/bits/bit_array.hpp>              // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>  // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>      // bit_span
#include <xstd/bits/bit_vector.hpp>             // basic_bit_vector, bit_vector
#include <boost/test/unit_test.hpp>             // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                            // copy, copy_result, equal
#include <array>                                // array
#include <concepts>                             // same_as
#include <cstddef>                              // ptrdiff_t, size_t
#include <cstdint>                              // uint64_t, uint8_t
#include <iterator>                             // back_insert_iterator
#include <ranges>                               // dangling, end, iterator_t, size
#include <utility>                              // declval, pair
#include <vector>                               // vector

BOOST_AUTO_TEST_SUITE(BitCopy)

namespace {

template<class I>
concept copy_between = requires (I i) { xstd::ranges::bit_copy(i, i, xstd::bit_vector().begin()); xstd::bit_copy(i, i, xstd::bit_vector().begin()); };

template<class R, class O>
concept copyable = requires (R const& r, O out) { xstd::ranges::bit_copy(r, out); };

// The algorithm and std::ranges::copy from r into a striped destination over Block at an offset: bools and ends.
template<class Block, class R>
[[nodiscard]] auto agrees(R const& r, std::size_t offset)
        -> bool
{
        auto const source = test::algorithm::bools_of(r);
        auto dst          = test::algorithm::striped_vector<Block>(source.size() + offset + 5UZ);
        auto model        = test::algorithm::bools_of(dst);
        auto const d      = static_cast<std::ptrdiff_t>(offset);
        auto const want   = std::ranges::copy(source, model.begin() + d);
        auto const got    = xstd::ranges::bit_copy(r, dst.begin() + d);
        return got.in == std::ranges::end(r) and got.out - dst.begin() == want.out - model.begin() and test::algorithm::bools_of(dst) == model;
}

// Into either block width at every offset.
template<class R>
[[nodiscard]] auto disagreements(R const& r)
        -> int
{
        auto wrong = 0;
        for (auto const offset : test::algorithm::offsets) {
                wrong += static_cast<int>(not agrees<std::uint8_t>(r, offset)) + static_cast<int>(not agrees<std::uint64_t>(r, offset));
        }
        return wrong;
}

// Within one sequence, a window copied to every position at or below its own, as std::ranges::copy allows.
template<class Block>
[[nodiscard]] auto overlapping_disagreements()
        -> int
{
        auto const v = test::algorithm::patterned(xstd::basic_bit_vector<std::vector<Block>>(150UZ));
        auto wrong   = 0;
        for (auto const& [first, count] : {std::pair{9UZ, 70UZ}, std::pair{64UZ, 70UZ}, std::pair{70UZ, 3UZ}}) {
                for (auto const to : {0UZ, 1UZ, 8UZ, first - 1UZ, first}) {
                        auto w     = v;
                        auto model = test::algorithm::bools_of(v);
                        std::ranges::copy(model.begin() + static_cast<std::ptrdiff_t>(first), model.begin() + static_cast<std::ptrdiff_t>(first + count), model.begin() + static_cast<std::ptrdiff_t>(to));
                        static_cast<void>(xstd::ranges::bit_copy(xstd::bit_span(w).subspan(first, count), w.begin() + static_cast<std::ptrdiff_t>(to)));
                        wrong += static_cast<int>(test::algorithm::bools_of(w) != model);
                }
        }
        return wrong;
}

} // namespace

// Every input of every column of ours and the whole views over them, into two block widths at several offsets.
BOOST_AUTO_TEST_CASE(AgreesWithRangesCopyOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += disagreements(x) + disagreements(xstd::bit_span(x)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window copies its own positions alone, at every offset and length, to every destination offset.
BOOST_AUTO_TEST_CASE(AWindowCopiesItsOwnPositions)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += disagreements(w); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// A source and destination in one sequence, the destination below, overlapping or not.
BOOST_AUTO_TEST_CASE(CopiesDownOverItself)
{
        BOOST_CHECK_EQUAL(overlapping_disagreements<std::uint8_t>(), 0);
        BOOST_CHECK_EQUAL(overlapping_disagreements<std::uint64_t>(), 0);
}

// Windows that both end where their storages do, short of a block, leave the unused bits of the last one clear.
BOOST_AUTO_TEST_CASE(CopiesToTheEndOfBothStorages)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_vector<std::vector<std::uint8_t>>(85UZ));
        auto wrong   = 0;
        for (auto const from : {0UZ, 3UZ, 8UZ}) {
                auto b = xstd::basic_bit_vector<std::vector<std::uint8_t>>(85UZ);
                xstd::ranges::bit_copy(xstd::bit_span(a).subspan(from), b.begin() + static_cast<std::ptrdiff_t>(from));
                wrong += static_cast<int>(test::algorithm::bools_of(xstd::bit_span(b).subspan(from)) != test::algorithm::bools_of(xstd::bit_span(a).subspan(from)));
                b.resize(88UZ);
                wrong += static_cast<int>(b[85] or b[86] or b[87]);
        }
        BOOST_CHECK_EQUAL(wrong, 0);
        // One bit short of whole blocks, where a constant expression rejects a block written past the last.
        static_assert([] -> bool {
                auto const x = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 23>());
                auto y       = xstd::basic_bit_array<std::uint8_t, 23>();
                xstd::ranges::bit_copy(x, y.begin());
                return y == x;
        }());
        // Both windows end their storages at different offsets, and the last block read holds the whole tail.
        static_assert([] -> bool {
                auto const x = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 19>());
                auto y       = xstd::basic_bit_array<std::uint8_t, 18>();
                xstd::bit_copy(x.begin() + 1, x.end(), y.begin());
                return std::ranges::equal(y, xstd::bit_span(x).subspan(1UZ));
        }());
}

// A destination over lent blocks is written through them, its iterators rebuilding the storage they hold.
BOOST_AUTO_TEST_CASE(CopiesIntoLentBlocks)
{
        auto blocks  = std::array<std::uint8_t, 3>{};
        auto const a = test::algorithm::patterned(xstd::bit_array<13>());
        auto const v = xstd::bit_span(blocks);
        auto const r = xstd::ranges::bit_copy(a, v.begin() + 5);
        BOOST_CHECK(r.out == v.begin() + 18 and test::algorithm::bools_of(v.subspan(5UZ, 13UZ)) == test::algorithm::bools_of(a));
        BOOST_CHECK(test::algorithm::bools_of(v.first(5UZ)) == std::vector<bool>(5UZ) and test::algorithm::bools_of(v.subspan(18UZ)) == std::vector<bool>(6UZ));
}

// In a constant expression, between bools of ours alone, into a destination that writes.
BOOST_AUTO_TEST_CASE(CopiesBetweenOurSequencesAlone)
{
        static_assert([] -> bool {
                auto const a = test::algorithm::patterned(xstd::bit_array<70>());
                auto b       = xstd::bit_array<75>();
                auto const r = xstd::ranges::bit_copy(a, b.begin() + 5);
                return r.out == b.end() and test::algorithm::bools_of(xstd::bit_span(b).subspan(5UZ)) == test::algorithm::bools_of(a);
        }());
        using A = xstd::bit_array<8>;
        static_assert(copyable<A, std::ranges::iterator_t<xstd::bit_vector>> and copyable<A, std::ranges::iterator_t<A>>);
        static_assert(not copyable<A, std::ranges::iterator_t<A const>> and not copyable<A, std::vector<bool>::iterator> and not copyable<A, std::back_insert_iterator<std::vector<bool>>>);
        static_assert(not copyable<std::vector<bool>, std::ranges::iterator_t<A>> and not copyable<xstd::bit_fixed_set<8>, std::ranges::iterator_t<A>>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_copy(A(), std::declval<std::ranges::iterator_t<A>>())), std::ranges::copy_result<std::ranges::dangling, std::ranges::iterator_t<A>>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// From between two iterators, as std::ranges::copy and as std::copy, into a destination at an offset across a block.
BOOST_AUTO_TEST_CASE(CopiesFromBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto const n            = static_cast<std::ptrdiff_t>(std::ranges::size(w));
                auto want               = xstd::bit_vector(140UZ);
                auto got                = want;
                auto classic            = want;
                auto const range_result = xstd::ranges::bit_copy(w, want.begin() + 67);
                auto const iter_result  = xstd::ranges::bit_copy(first, last, got.begin() + 67);
                auto const classic_end  = xstd::bit_copy(first, last, classic.begin() + 67);
                return got == want and classic == want and iter_result.in == last and iter_result.out - got.begin() == range_result.out - want.begin() and classic_end - classic.begin() == 67 + n;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(copy_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not copy_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
