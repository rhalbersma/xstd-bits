//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>              // bools_of, for_each_sequence, patterned, sequences, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                    // for_each_type
#include <xstd/bits/bit_algorithm/bit_push_heap.hpp> // bit_push_heap
#include <xstd/bits/bit_array.hpp>                   // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>       // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>           // bit_span
#include <boost/test/unit_test.hpp>                  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                 // make_heap, push_heap
#include <concepts>                                  // same_as
#include <cstddef>                                   // ptrdiff_t, size_t
#include <cstdint>                                   // uint8_t
#include <ranges>                                    // dangling, end, iterator_t, size
#include <utility>                                   // declval, forward
#include <vector>                                    // vector

BOOST_AUTO_TEST_SUITE(BitPushHeap)

namespace {

template<class I>
concept push_heap_between = requires (I i) { xstd::ranges::bit_push_heap(i, i); xstd::bit_push_heap(i, i); };

template<class R>
concept permutable = requires (R&& r) { xstd::ranges::bit_push_heap(std::forward<R>(r)); };

// A copy of x whose bools before the last are made a heap by std::ranges::make_heap, ready for one push.
template<class X>
[[nodiscard]] constexpr auto heaped_but_last(X x)
        -> X
{
        auto model = test::algorithm::bools_of(x);
        if (not model.empty()) {
                std::ranges::make_heap(model.begin(), model.end() - 1);
        }
        for (auto const i : std::views::iota(0UZ, model.size())) {
                x[i] = model[i];
        }
        return x;
}

// The algorithm on such a copy of x, as an owner or through a whole view, and std::ranges::push_heap: the same sift-up.
template<class X>
[[nodiscard]] constexpr auto agrees(X const& x, bool through_view)
        -> bool
{
        auto y     = heaped_but_last(x);
        auto model = test::algorithm::bools_of(y);
        if (not model.empty()) {
                std::ranges::push_heap(model); // std requires a non-empty range, where the algorithm leaves an empty one as it is
        }
        auto const ends  = [](auto&& r) -> bool { return xstd::ranges::bit_push_heap(r) == std::ranges::end(r); };
        auto const ended = through_view ? ends(xstd::bit_span(y)) : ends(y);
        return ended and test::algorithm::bools_of(y) == model;
}

} // namespace

// Every input of every column of ours, heaped before its last bool, as an owner and through a whole view.
BOOST_AUTO_TEST_CASE(AgreesWithRangesPushHeapOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees(x, false)) + static_cast<int>(not agrees(x, true)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window pushes its own last bool into its own heap, leaving every other position as it was.
BOOST_AUTO_TEST_CASE(AWindowPushesIntoItsOwnHeap)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        for (auto const lo : std::views::iota(0UZ, 22UZ)) {
                for (auto const hi : std::views::iota(lo, 22UZ)) {
                        auto b     = a;
                        auto model = test::algorithm::bools_of(a);
                        if (hi - lo > 1UZ) {
                                std::ranges::make_heap(model.begin() + static_cast<std::ptrdiff_t>(lo), model.begin() + static_cast<std::ptrdiff_t>(hi) - 1);
                                for (auto const i : std::views::iota(lo, hi)) {
                                        b[i] = model[i];
                                }
                        }
                        if (hi > lo) {
                                std::ranges::push_heap(model.begin() + static_cast<std::ptrdiff_t>(lo), model.begin() + static_cast<std::ptrdiff_t>(hi));
                        }
                        static_cast<void>(xstd::ranges::bit_push_heap(xstd::bit_span(b).subspan(lo, hi - lo)));
                        wrong += static_cast<int>(test::algorithm::bools_of(b) != model);
                }
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(PushesIntoOurWritableSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), false) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), true));
        static_assert(permutable<xstd::bit_array<8>&> and permutable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not permutable<xstd::bit_array<8> const&> and not permutable<std::vector<bool>&> and not permutable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_push_heap(xstd::bit_array<8>())), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::push_heap and as std::push_heap, writing what the window writes.
BOOST_AUTO_TEST_CASE(PushesBetweenTwoIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { return xstd::ranges::bit_push_heap(first, last) == last; };
        auto const classic = [](auto first, auto last) -> bool { xstd::bit_push_heap(first, last); return true; };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_push_heap(w)); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(push_heap_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not push_heap_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not push_heap_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
