//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>               // bools_of, for_each_sequence, patterned, sequences, writes_as_model, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                     // for_each_type
#include <xstd/bits/bit_algorithm/bit_replace_if.hpp> // bit_replace_if
#include <xstd/bits/bit_array.hpp>                    // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>        // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>            // bit_span
#include <boost/test/unit_test.hpp>                   // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                  // replace_if
#include <concepts>                                   // same_as
#include <cstdint>                                    // uint8_t
#include <functional>                                 // identity, logical_not
#include <ranges>                                     // dangling, end, iterator_t
#include <tuple>                                      // apply, tuple
#include <utility>                                    // declval, forward
#include <vector>                                     // vector

BOOST_AUTO_TEST_SUITE(BitReplaceIf)

namespace {

template<class I>
concept replace_if_between = requires (I i) { xstd::ranges::bit_replace_if(i, i, std::identity(), false); xstd::bit_replace_if(i, i, std::identity(), false); };

template<class R>
concept writable = requires (R&& r) { xstd::ranges::bit_replace_if(std::forward<R>(r), std::identity(), false); };

// Predicates spelled as a caller would, each with a new value.
constexpr auto argument_sets = std::tuple(std::tuple([](bool) -> bool { return false; }, true), std::tuple([](bool) -> bool { return true; }, false), std::tuple(std::identity(), false), std::tuple(std::identity(), true), std::tuple(std::logical_not<>(), true), std::tuple([](bool b) -> int { return b ? 0 : 7; }, false));

// The algorithm on x and std::ranges::replace_if on its bools, as owner or whole view: the bools and the end.
template<class X, class... Args>
[[nodiscard]] constexpr auto agrees(X x, bool through_view, Args... args)
        -> bool
{
        auto model = test::algorithm::bools_of(x);
        std::ranges::replace_if(model, args...);
        auto const ends  = [&](auto&& r) -> bool { return xstd::ranges::bit_replace_if(r, args...) == std::ranges::end(r); };
        auto const ended = through_view ? ends(xstd::bit_span(x)) : ends(x);
        return ended and test::algorithm::bools_of(x) == model;
}

} // namespace

// Every input of every column of ours under every argument set, as an owner and through a whole view.
BOOST_AUTO_TEST_CASE(AgreesWithRangesReplaceIfOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void {
                        std::apply([&](auto const&... sets) -> void {
                                ((wrong += static_cast<int>(not std::apply([&](auto... args) -> bool { return agrees(x, false, args...) and agrees(x, true, args...); }, sets))), ...);
                        },
                                   argument_sets);
                });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window writes its own positions and leaves every other one as it was, at every offset and length.
BOOST_AUTO_TEST_CASE(AWindowWritesItsOwnPositionsAlone)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        std::apply([&](auto const&... sets) -> void {
                (std::apply([&](auto... args) -> void { BOOST_CHECK_EQUAL(test::algorithm::writes_as_model(a, [=](auto w) -> void { static_cast<void>(xstd::ranges::bit_replace_if(w, args...)); }, [=](auto m) -> void { std::ranges::replace_if(m, args...); }), 0); }, sets), ...);
        },
                   argument_sets);
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(ReplacesIfOurWritableSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), false, std::identity(), false) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), true, std::identity(), false));
        static_assert(writable<xstd::bit_array<8>&> and writable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not writable<xstd::bit_array<8> const&> and not writable<std::vector<bool>&> and not writable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_replace_if(xstd::bit_array<8>(), std::identity(), false)), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::replace_if and std::replace_if, writing as the window over them writes.
BOOST_AUTO_TEST_CASE(ReplacesIfBetweenTwoIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { return xstd::ranges::bit_replace_if(first, last, std::identity(), false) == last; };
        auto const classic = [](auto first, auto last) -> bool { xstd::bit_replace_if(first, last, std::identity(), false); return true; };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_replace_if(w, std::identity(), false)); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), ranges, window) == 0);
        static_assert(replace_if_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not replace_if_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not replace_if_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
