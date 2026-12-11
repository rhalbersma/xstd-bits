//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>             // bools_of, for_each_sequence, patterned, sequences, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                   // for_each_type
#include <xstd/bits/bit_algorithm/bit_pop_heap.hpp> // bit_pop_heap
#include <xstd/bits/bit_array.hpp>                  // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>      // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>          // bit_span
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                // count, is_heap, is_sorted, make_heap
#include <concepts>                                 // same_as
#include <cstdint>                                  // uint8_t
#include <ranges>                                   // dangling, end, iterator_t, size
#include <utility>                                  // declval, forward
#include <vector>                                   // vector

BOOST_AUTO_TEST_SUITE(BitPopHeap)

namespace {

template<class I>
concept pop_heap_between = requires (I i) { xstd::ranges::bit_pop_heap(i, i); xstd::bit_pop_heap(i, i); };

template<class R>
concept permutable = requires (R&& r) { xstd::ranges::bit_pop_heap(std::forward<R>(r)); };

// A copy of x made a heap by std::ranges::make_heap.
template<class X>
[[nodiscard]] constexpr auto heaped(X x)
        -> X
{
        auto model = test::algorithm::bools_of(x);
        std::ranges::make_heap(model);
        for (auto const i : std::views::iota(0UZ, model.size())) {
                x[i] = model[i];
        }
        return x;
}

// What [alg.pop.heap] requires of the algorithm on a heaped copy of x: the root last, a heap before it, the same bools.
template<class X>
[[nodiscard]] constexpr auto pops(X const& x, bool through_view)
        -> bool
{
        auto y           = heaped(x);
        auto const old   = test::algorithm::bools_of(y);
        auto const ends  = [](auto&& r) -> bool { return xstd::ranges::bit_pop_heap(r) == std::ranges::end(r); };
        auto const ended = through_view ? ends(xstd::bit_span(y)) : ends(y);
        auto const now   = test::algorithm::bools_of(y);
        if (old.size() < 2UZ) {
                return ended and now == old;
        }
        return ended and now.back() == old.front() and std::ranges::is_heap(now.begin(), now.end() - 1) and std::ranges::count(now, true) == std::ranges::count(old, true);
}

} // namespace

// Every input of every column of ours, heaped first, as an owner and through a whole view.
BOOST_AUTO_TEST_CASE(PopsAsAlgPopHeapRequiresOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not pops(x, false)) + static_cast<int>(not pops(x, true)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// Popped down to nothing, a heap gives up its bools in descending order, as std::ranges::sort_heap leaves them.
BOOST_AUTO_TEST_CASE(PoppedToNothingAHeapIsSorted)
{
        auto a = heaped(test::algorithm::patterned(xstd::bit_array<70>()));
        for (auto const n : std::views::iota(0UZ, 70UZ)) {
                static_cast<void>(xstd::ranges::bit_pop_heap(xstd::bit_span(a).first(70UZ - n)));
        }
        BOOST_CHECK(std::ranges::is_sorted(test::algorithm::bools_of(a)));
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(PopsFromOurWritableSequencesAlone)
{
        static_assert(pops(test::algorithm::patterned(xstd::bit_array<70>()), false) and pops(test::algorithm::patterned(xstd::bit_array<70>()), true));
        static_assert(permutable<xstd::bit_array<8>&> and permutable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not permutable<xstd::bit_array<8> const&> and not permutable<std::vector<bool>&> and not permutable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_pop_heap(xstd::bit_array<8>())), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::pop_heap and as std::pop_heap, writing what the window writes.
BOOST_AUTO_TEST_CASE(PopsBetweenTwoIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { return xstd::ranges::bit_pop_heap(first, last) == last; };
        auto const classic = [](auto first, auto last) -> bool { xstd::bit_pop_heap(first, last); return true; };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_pop_heap(w)); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(pop_heap_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not pop_heap_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not pop_heap_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
