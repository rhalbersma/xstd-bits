//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                     // bools_of, for_each_sequence, patterned, sequences, writes_as_model, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                           // for_each_type
#include <xstd/bits/bit_algorithm/bit_partition_point.hpp>  // bit_partition_point
#include <xstd/bits/bit_algorithm/bit_stable_partition.hpp> // bit_stable_partition
#include <xstd/bits/bit_array.hpp>                          // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>              // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                  // bit_span
#include <boost/test/unit_test.hpp>                         // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                        // ranges::stable_partition
#include <concepts>                                         // same_as
#include <functional>                                       // identity
#include <cstdint>                                          // uint8_t
#include <ranges>                                           // dangling, end, iterator_t
#include <utility>                                          // declval, forward
#include <vector>                                           // vector

BOOST_AUTO_TEST_SUITE(BitStablePartition)

namespace {

template<class I>
concept stable_partition_between = requires (I i) { xstd::ranges::bit_stable_partition(i, i); xstd::bit_stable_partition(i, i); };

template<class R>
concept permutable = requires (R&& r) { xstd::ranges::bit_stable_partition(std::forward<R>(r)); };

// The algorithm on x, as an owner or through a whole view, against std::ranges::stable_partition on its bools by their own value.
template<class X>
[[nodiscard]] constexpr auto agrees(X x, bool through_view)
        -> bool
{
        auto model = test::algorithm::bools_of(x);
        static_cast<void>(std::ranges::stable_partition(model, std::identity()));
        auto const ends  = [](auto&& r) -> bool { return xstd::ranges::bit_stable_partition(r).end() == std::ranges::end(r); };
        auto const ended = through_view ? ends(xstd::bit_span(x)) : ends(x);
        return ended and test::algorithm::bools_of(x) == model;
}

} // namespace

// Every input of every column of ours, as an owner and through a whole view, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees(x, false)) + static_cast<int>(not agrees(x, true)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window permutes its own positions and leaves every other one as it was, at every offset and length.
BOOST_AUTO_TEST_CASE(AWindowPermutesItsOwnPositionsAlone)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        BOOST_CHECK_EQUAL(test::algorithm::writes_as_model(a, [](auto w) -> void { static_cast<void>(xstd::ranges::bit_stable_partition(w)); }, [](auto model) -> void { static_cast<void>(std::ranges::stable_partition(model, std::identity())); }), 0);
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(PermutesOurWritableSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), false) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), true));
        static_assert(permutable<xstd::bit_array<8>&> and permutable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not permutable<xstd::bit_array<8> const&> and not permutable<std::vector<bool>&> and not permutable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_stable_partition(xstd::bit_array<8>())), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between iterators, as std::ranges::stable_partition and as std::stable_partition, writing what the window over the same positions writes.
BOOST_AUTO_TEST_CASE(PermutesBetweenIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { return xstd::ranges::bit_stable_partition(first, last).end() == last; };
        auto const classic = [](auto first, auto last) -> bool { return xstd::bit_stable_partition(first, last) == xstd::ranges::bit_partition_point(first, last); };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_stable_partition(w)); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(stable_partition_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not stable_partition_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not stable_partition_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
