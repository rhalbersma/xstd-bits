//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                     // bools_of, for_each_sequence, patterned, sequences, writes_as_model, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                           // for_each_type
#include <xstd/bits/bit_algorithm/bit_next_permutation.hpp> // bit_next_permutation
#include <xstd/bits/bit_array.hpp>                          // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>              // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                  // bit_span
#include <boost/test/unit_test.hpp>                         // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                        // next_permutation, next_permutation_result
#include <concepts>                                         // same_as
#include <cstdint>                                          // uint8_t
#include <ranges>                                           // dangling, end, iterator_t
#include <utility>                                          // declval, forward
#include <vector>                                           // vector

BOOST_AUTO_TEST_SUITE(BitNextPermutation)

namespace {

template<class I>
concept permute_between = requires (I i) { xstd::ranges::bit_next_permutation(i, i); xstd::bit_next_permutation(i, i); };

template<class R>
concept permutable = requires (R&& r) { xstd::ranges::bit_next_permutation(std::forward<R>(r)); };

// The algorithm on x, as an owner or through a whole view, and std::ranges::next_permutation on its bools.
template<class X>
[[nodiscard]] constexpr auto agrees(X x, bool through_view)
        -> bool
{
        auto model       = test::algorithm::bools_of(x);
        auto const want  = std::ranges::next_permutation(model).found;
        auto const steps = [&](auto&& r) -> bool {
                auto const [in, found] = xstd::ranges::bit_next_permutation(r);
                return in == std::ranges::end(r) and found == want;
        };
        auto const stepped = through_view ? steps(xstd::bit_span(x)) : steps(x);
        return stepped and test::algorithm::bools_of(x) == model;
}

// All 126 arrangements of four trues in nine visited in std's order, from falses then trues round to it again.
[[nodiscard]] constexpr auto cycles_as_std()
        -> bool
{
        auto x = xstd::bit_array<9>();
        x[5UZ] = x[6UZ] = x[7UZ] = x[8UZ] = true;

        auto model = test::algorithm::bools_of(x);
        for ([[maybe_unused]] auto const i : std::views::iota(0, 127)) {
                if (xstd::ranges::bit_next_permutation(x).found != std::ranges::next_permutation(model).found or test::algorithm::bools_of(x) != model) {
                        return false;
                }
        }
        return true;
}

} // namespace

// Every input of every column of ours, as an owner and through a whole view, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesNextPermutationOverEveryColumn)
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
        BOOST_CHECK_EQUAL(test::algorithm::writes_as_model(a, [](auto w) -> void { static_cast<void>(xstd::ranges::bit_next_permutation(w)); }, [](auto model) -> void { static_cast<void>(std::ranges::next_permutation(model)); }), 0);
}

// Step after step, a block's every arrangement in std's order, in a constant expression too.
BOOST_AUTO_TEST_CASE(CyclesThroughEveryArrangementAsStdDoes)
{
        BOOST_CHECK(cycles_as_std());
        static_assert(cycles_as_std());
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(PermutesOurWritableSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), false) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), true));
        static_assert(permutable<xstd::bit_array<8>&> and permutable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not permutable<xstd::bit_array<8> const&> and not permutable<std::vector<bool>&> and not permutable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_next_permutation(xstd::bit_array<8>())), std::ranges::next_permutation_result<std::ranges::dangling>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::next_permutation and as std::next_permutation, writing what the window writes.
BOOST_AUTO_TEST_CASE(PermutesBetweenTwoIterators)
{
        auto const ranges  = [](auto first, auto last) -> bool { return xstd::ranges::bit_next_permutation(first, last).in == last; };
        auto const classic = [](auto first, auto last) -> bool { static_cast<void>(xstd::bit_next_permutation(first, last)); return true; };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_next_permutation(w)); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), ranges, window) == 0);
        static_assert(permute_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not permute_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not permute_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
