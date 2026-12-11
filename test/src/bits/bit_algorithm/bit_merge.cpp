//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>          // agrees_through_iterators, bools_of, for_each_sequence, offsets, sequences, sorted, striped_vector
#include <test/for_each_type.hpp>                // for_each_type
#include <xstd/bits/bit_algorithm/bit_merge.hpp> // bit_merge
#include <xstd/bits/bit_array.hpp>               // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>   // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>       // bit_span
#include <xstd/bits/bit_vector.hpp>              // bit_vector
#include <boost/test/unit_test.hpp>              // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                             // is_sorted, merge, merge_result
#include <concepts>                              // same_as
#include <cstddef>                               // ptrdiff_t, size_t
#include <cstdint>                               // uint64_t, uint8_t
#include <iterator>                              // back_insert_iterator
#include <ranges>                                // dangling, end, iterator_t, size
#include <utility>                               // declval, pair
#include <vector>                                // vector

BOOST_AUTO_TEST_SUITE(BitMerge)

namespace {

template<class I>
concept merge_between = requires (I i) { xstd::ranges::bit_merge(i, i, i, i, xstd::bit_vector().begin()); xstd::bit_merge(i, i, i, i, xstd::bit_vector().begin()); };

template<class R, class O>
concept mergeable = requires (R const& r, O out) { xstd::ranges::bit_merge(r, r, out); };

// The algorithm and std::ranges::merge of sorted r1 and r2 into a striped destination over Block at an offset.
template<class Block, class R1, class R2>
[[nodiscard]] auto agrees(R1 const& r1, R2 const& r2, std::size_t offset)
        -> bool
{
        auto const source1 = test::algorithm::bools_of(r1);
        auto const source2 = test::algorithm::bools_of(r2);
        auto dst           = test::algorithm::striped_vector<Block>(source1.size() + source2.size() + offset + 5UZ);
        auto model         = test::algorithm::bools_of(dst);
        auto const d       = static_cast<std::ptrdiff_t>(offset);
        auto const want    = std::ranges::merge(source1, source2, model.begin() + d);
        auto const got     = xstd::ranges::bit_merge(r1, r2, dst.begin() + d);
        return got.in1 == std::ranges::end(r1) and got.in2 == std::ranges::end(r2) and got.out - dst.begin() == want.out - model.begin() and test::algorithm::bools_of(dst) == model;
}

// Against sorted partners of several widths and splits, into either block width at every offset.
template<class R>
[[nodiscard]] auto disagreements(R const& r)
        -> int
{
        if (not std::ranges::is_sorted(test::algorithm::bools_of(r))) {
                return 0;
        }
        auto wrong = 0;
        for (auto const& [n, k] : {std::pair{0UZ, 0UZ}, std::pair{9UZ, 4UZ}, std::pair{70UZ, 0UZ}, std::pair{70UZ, 70UZ}, std::pair{70UZ, 33UZ}}) {
                auto const partner = test::algorithm::sorted(xstd::bit_vector(n), k);
                for (auto const offset : test::algorithm::offsets) {
                        wrong += static_cast<int>(not agrees<std::uint8_t>(r, partner, offset)) + static_cast<int>(not agrees<std::uint64_t>(partner, r, offset));
                }
        }
        return wrong;
}

} // namespace

// Every sorted input of every column of ours and the whole views over them, either side of a sorted partner.
BOOST_AUTO_TEST_CASE(AgreesWithRangesMergeOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += disagreements(x) + disagreements(xstd::bit_span(x)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A sorted window merges its own positions alone, at every offset and length, to every destination offset.
BOOST_AUTO_TEST_CASE(AWindowMergesItsOwnPositions)
{
        auto const a = test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 10UZ);
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += disagreements(w); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, between bools of ours alone, into a destination that writes.
BOOST_AUTO_TEST_CASE(MergesOurSequencesAlone)
{
        static_assert([] -> bool {
                auto const a = test::algorithm::sorted(xstd::bit_array<70>(), 30UZ);
                auto const b = test::algorithm::sorted(xstd::bit_array<9>(), 2UZ);
                auto c       = xstd::bit_array<79>();
                auto const r = xstd::ranges::bit_merge(a, b, c.begin());
                return r.out == c.end() and c == test::algorithm::sorted(xstd::bit_array<79>(), 32UZ);
        }());
        using A = xstd::bit_array<8>;
        static_assert(mergeable<A, std::ranges::iterator_t<xstd::bit_vector>> and mergeable<A, std::ranges::iterator_t<A>>);
        static_assert(not mergeable<A, std::ranges::iterator_t<A const>> and not mergeable<A, std::vector<bool>::iterator> and not mergeable<A, std::back_insert_iterator<std::vector<bool>>>);
        static_assert(not mergeable<std::vector<bool>, std::ranges::iterator_t<A>> and not mergeable<xstd::bit_fixed_set<8>, std::ranges::iterator_t<A>>);
        using O = std::ranges::iterator_t<A>;
        static_assert(std::same_as<decltype(xstd::ranges::bit_merge(A(), A(), std::declval<O>())), std::ranges::merge_result<std::ranges::dangling, std::ranges::dangling, O>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// From between two pairs of iterators, as std::ranges::merge and as std::merge, into a destination across a block.
BOOST_AUTO_TEST_CASE(MergesFromBetweenTwoIterators)
{
        auto const other  = test::algorithm::sorted(xstd::bit_array<13>(), 6UZ);
        auto const agrees = [&](auto first, auto last, auto const& w) -> bool {
                auto want               = xstd::bit_vector(140UZ);
                auto got                = want;
                auto classic            = want;
                auto const range_result = xstd::ranges::bit_merge(w, other, want.begin() + 67);
                auto const iter_result  = xstd::ranges::bit_merge(first, last, other.begin(), other.end(), got.begin() + 67);
                auto const classic_end  = xstd::bit_merge(first, last, other.begin(), other.end(), classic.begin() + 67);
                return got == want and classic == want and iter_result.in1 == last and iter_result.in2 == other.end() and iter_result.out - got.begin() == range_result.out - want.begin() and classic_end - classic.begin() == range_result.out - want.begin();
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::sorted(xstd::basic_bit_array<std::uint8_t, 21>(), 10UZ), agrees), 0);
        static_assert(merge_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not merge_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
