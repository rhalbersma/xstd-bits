//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                   // agrees_through_iterators, bools_of, for_each_sequence, for_each_window, offsets, patterned, sequences, striped_vector
#include <test/for_each_type.hpp>                         // for_each_type
#include <xstd/bits/bit_algorithm/bit_partition_copy.hpp> // bit_partition_copy
#include <xstd/bits/bit_array.hpp>                        // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>            // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                // bit_span
#include <xstd/bits/bit_vector.hpp>                       // bit_vector
#include <boost/test/unit_test.hpp>                       // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                      // partition_copy, partition_copy_result
#include <concepts>                                       // same_as
#include <cstddef>                                        // ptrdiff_t, size_t
#include <cstdint>                                        // uint64_t, uint8_t
#include <functional>                                     // identity
#include <iterator>                                       // back_insert_iterator
#include <ranges>                                         // dangling, end, iterator_t, size
#include <utility>                                        // declval, pair
#include <vector>                                         // vector

BOOST_AUTO_TEST_SUITE(BitPartitionCopy)

namespace {

template<class I>
concept partition_copy_between = requires (I i) { xstd::ranges::bit_partition_copy(i, i, xstd::bit_vector().begin(), xstd::bit_vector().begin()); xstd::bit_partition_copy(i, i, xstd::bit_vector().begin(), xstd::bit_vector().begin()); };

template<class R, class O>
concept copyable = requires (R const& r, O out) { xstd::ranges::bit_partition_copy(r, out, out); };

// The algorithm and std::ranges::partition_copy from r into two striped destinations over Block at an offset.
template<class Block, class R>
[[nodiscard]] auto agrees(R const& r, std::size_t offset)
        -> bool
{
        auto const source = test::algorithm::bools_of(r);
        auto ones         = test::algorithm::striped_vector<Block>(source.size() + offset + 5UZ);
        auto zeros        = ones;
        auto model_ones   = test::algorithm::bools_of(ones);
        auto model_zeros  = model_ones;
        auto const d      = static_cast<std::ptrdiff_t>(offset);
        auto const want   = std::ranges::partition_copy(source, model_ones.begin() + d, model_zeros.begin() + d, std::identity());
        auto const got    = xstd::ranges::bit_partition_copy(r, ones.begin() + d, zeros.begin() + d);
        return got.in == std::ranges::end(r) and got.out1 - ones.begin() == want.out1 - model_ones.begin() and got.out2 - zeros.begin() == want.out2 - model_zeros.begin() and test::algorithm::bools_of(ones) == model_ones and test::algorithm::bools_of(zeros) == model_zeros;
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

} // namespace

// Every input of every column of ours and the whole views over them, into two block widths at several offsets.
BOOST_AUTO_TEST_CASE(AgreesWithRangesPartitionCopyOverEveryColumn)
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

// In a constant expression, between bools of ours alone, into destinations that write.
BOOST_AUTO_TEST_CASE(CopiesBetweenOurSequencesAlone)
{
        static_assert([] -> bool {
                auto const a = test::algorithm::patterned(xstd::bit_array<70>());
                auto ones    = xstd::bit_array<70>();
                auto zeros   = xstd::bit_array<70>();
                auto const r = xstd::ranges::bit_partition_copy(a, ones.begin(), zeros.begin());
                auto const k = r.out1 - ones.begin();
                return k == std::ranges::count(test::algorithm::bools_of(a), true) and r.out2 - zeros.begin() == 70 - k and std::ranges::all_of(ones.begin(), r.out1, [](bool b) -> bool { return b; });
        }());
        using A = xstd::bit_array<8>;
        static_assert(copyable<A, std::ranges::iterator_t<xstd::bit_vector>> and copyable<A, std::ranges::iterator_t<A>>);
        static_assert(not copyable<A, std::ranges::iterator_t<A const>> and not copyable<A, std::vector<bool>::iterator> and not copyable<A, std::back_insert_iterator<std::vector<bool>>>);
        static_assert(not copyable<std::vector<bool>, std::ranges::iterator_t<A>> and not copyable<xstd::bit_fixed_set<8>, std::ranges::iterator_t<A>>);
        using O = std::ranges::iterator_t<A>;
        static_assert(std::same_as<decltype(xstd::ranges::bit_partition_copy(A(), std::declval<O>(), std::declval<O>())), std::ranges::partition_copy_result<std::ranges::dangling, O, O>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// From between two iterators, as std::ranges::partition_copy and as std::partition_copy, into a destination across a block.
BOOST_AUTO_TEST_CASE(CopiesFromBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto want_ones          = xstd::bit_vector(140UZ);
                auto want_zeros         = want_ones;
                auto got_ones           = want_ones;
                auto got_zeros          = want_ones;
                auto classic_ones       = want_ones;
                auto classic_zeros      = want_ones;
                auto const range_result = xstd::ranges::bit_partition_copy(w, want_ones.begin() + 67, want_zeros.begin() + 3);
                auto const iter_result  = xstd::ranges::bit_partition_copy(first, last, got_ones.begin() + 67, got_zeros.begin() + 3);
                auto const classic_end  = xstd::bit_partition_copy(first, last, classic_ones.begin() + 67, classic_zeros.begin() + 3);
                return got_ones == want_ones and got_zeros == want_zeros and classic_ones == want_ones and classic_zeros == want_zeros and iter_result.in == last and iter_result.out1 - got_ones.begin() == range_result.out1 - want_ones.begin() and iter_result.out2 - got_zeros.begin() == range_result.out2 - want_zeros.begin() and classic_end.first - classic_ones.begin() == range_result.out1 - want_ones.begin() and classic_end.second - classic_zeros.begin() == range_result.out2 - want_zeros.begin();
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(partition_copy_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not partition_copy_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
