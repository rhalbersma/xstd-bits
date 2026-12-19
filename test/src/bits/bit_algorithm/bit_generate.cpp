//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>             // bools_of, for_each_sequence, in_pattern, patterned, sequences, writes_as_model, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                   // for_each_type
#include <xstd/bits/bit_algorithm/bit_generate.hpp> // bit_generate
#include <xstd/bits/bit_array.hpp>                  // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>      // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>          // bit_span
#include <boost/test/unit_test.hpp>                 // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                // generate
#include <concepts>                                 // same_as
#include <cstdint>                                  // uint8_t
#include <ranges>                                   // dangling, end, iterator_t
#include <tuple>                                    // apply, tuple
#include <utility>                                  // declval, forward
#include <vector>                                   // vector

BOOST_AUTO_TEST_SUITE(BitGenerate)

namespace {

template<class I>
concept generate_between = requires (I i) { xstd::ranges::bit_generate(i, i, [] -> bool { return true; }); xstd::bit_generate(i, i, [] -> bool { return true; }); };

template<class R>
concept writable = requires (R&& r) { xstd::ranges::bit_generate(std::forward<R>(r), [] -> bool { return true; }); };

// Generators spelled as a caller would: constant, patterned, and one answering an int.
constexpr auto argument_sets = std::tuple(std::tuple([] -> bool { return false; }), std::tuple([] -> bool { return true; }), std::tuple([i = 0UZ] mutable -> bool { return test::algorithm::in_pattern(i++); }), std::tuple([n = 0] mutable -> int { return n++ % 3; }));

// The algorithm on x and std::ranges::generate on its bools, as owner or whole view: the bools and the end.
template<class X, class... Args>
[[nodiscard]] constexpr auto agrees(X x, bool through_view, Args... args)
        -> bool
{
        auto model = test::algorithm::bools_of(x);
        std::ranges::generate(model, args...);
        auto const ends  = [&](auto&& r) -> bool { return xstd::ranges::bit_generate(r, args...) == std::ranges::end(r); };
        auto const ended = through_view ? ends(xstd::bit_span(x)) : ends(x);
        return ended and test::algorithm::bools_of(x) == model;
}

} // namespace

// Every input of every column of ours under every argument set, as an owner and through a whole view.
BOOST_AUTO_TEST_CASE(AgreesWithRangesGenerateOverEveryColumn)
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
                (std::apply([&](auto... args) -> void { BOOST_CHECK_EQUAL(test::algorithm::writes_as_model(a, [=](auto w) -> void { static_cast<void>(xstd::ranges::bit_generate(w, args...)); }, [=](auto m) -> void { std::ranges::generate(m, args...); }), 0); }, sets), ...);
        },
                   argument_sets);
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(GeneratesOurWritableSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), false, [] -> bool { return true; }) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), true, [] -> bool { return true; }));
        static_assert(writable<xstd::bit_array<8>&> and writable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not writable<xstd::bit_array<8> const&> and not writable<std::vector<bool>&> and not writable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_generate(xstd::bit_array<8>(), [] -> bool { return true; })), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::generate and std::generate, writing as the window over them writes.
BOOST_AUTO_TEST_CASE(GeneratesBetweenTwoIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { return xstd::ranges::bit_generate(first, last, [] -> bool { return true; }) == last; };
        auto const classic = [](auto first, auto last) -> bool { xstd::bit_generate(first, last, [] -> bool { return true; }); return true; };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_generate(w, [] -> bool { return true; })); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), ranges, window) == 0);
        static_assert(generate_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not generate_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not generate_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
