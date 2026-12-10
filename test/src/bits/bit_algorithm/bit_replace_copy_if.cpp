//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                    // agrees_through_iterators, bools_of, for_each_sequence, for_each_window, offsets, patterned, sequences, striped_vector
#include <test/for_each_type.hpp>                          // for_each_type
#include <xstd/bits/bit_algorithm/bit_replace_copy_if.hpp> // bit_replace_copy_if
#include <xstd/bits/bit_array.hpp>                         // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>             // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                 // bit_span
#include <xstd/bits/bit_vector.hpp>                        // bit_vector
#include <boost/test/unit_test.hpp>                        // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                       // replace_copy_if, replace_copy_if_result
#include <concepts>                                        // same_as
#include <cstddef>                                         // ptrdiff_t, size_t
#include <cstdint>                                         // uint64_t, uint8_t
#include <functional>                                      // identity, logical_not
#include <ranges>                                          // dangling, end, iterator_t
#include <tuple>                                           // apply, tuple
#include <utility>                                         // declval
#include <vector>                                          // vector

BOOST_AUTO_TEST_SUITE(BitReplaceCopyIf)

namespace {

template<class I>
concept replace_copy_if_between = requires (I i) { xstd::ranges::bit_replace_copy_if(i, i, xstd::bit_vector().begin(), std::identity(), false); xstd::bit_replace_copy_if(i, i, xstd::bit_vector().begin(), std::identity(), false); };

template<class R, class O>
concept copyable = requires (R const& r, O out) { xstd::ranges::bit_replace_copy_if(r, out, std::identity(), false); };

// Predicates spelled as a caller would, each with a new value.
constexpr auto argument_sets = std::tuple(std::tuple([](bool) -> bool { return false; }, true), std::tuple([](bool) -> bool { return true; }, false), std::tuple(std::identity(), false), std::tuple(std::identity(), true), std::tuple(std::logical_not<>(), true), std::tuple([](bool b) -> int { return b ? 0 : 7; }, false));

// The algorithm and std::ranges::replace_copy_if from r into a striped destination over Block at an offset.
template<class Block, class R, class... Args>
[[nodiscard]] auto agrees(R const& r, std::size_t offset, Args... args)
        -> bool
{
        auto const source = test::algorithm::bools_of(r);
        auto dst          = test::algorithm::striped_vector<Block>(source.size() + offset + 5UZ);
        auto model        = test::algorithm::bools_of(dst);
        auto const d      = static_cast<std::ptrdiff_t>(offset);
        auto const want   = std::ranges::replace_copy_if(source, model.begin() + d, args...);
        auto const got    = xstd::ranges::bit_replace_copy_if(r, dst.begin() + d, args...);
        return got.in == std::ranges::end(r) and got.out - dst.begin() == want.out - model.begin() and test::algorithm::bools_of(dst) == model;
}

// Every argument set, into either block width at every offset.
template<class R>
[[nodiscard]] auto disagreements(R const& r)
        -> int
{
        auto wrong = 0;
        for (auto const offset : test::algorithm::offsets) {
                std::apply([&](auto const&... sets) -> void {
                        ((wrong += static_cast<int>(not std::apply([&](auto... args) -> bool { return agrees<std::uint8_t>(r, offset, args...) and agrees<std::uint64_t>(r, offset, args...); }, sets))), ...);
                },
                           argument_sets);
        }
        return wrong;
}

} // namespace

// Every input of every column of ours and the whole views over them, into two block widths at several offsets.
BOOST_AUTO_TEST_CASE(AgreesWithRangesReplaceCopyIfOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += disagreements(x) + disagreements(xstd::bit_span(x)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window reads its own positions alone, at every offset and length, into every destination offset.
BOOST_AUTO_TEST_CASE(AWindowReadsItsOwnPositions)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += disagreements(w); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, between bools of ours alone, into a destination that writes.
BOOST_AUTO_TEST_CASE(ReplaceCopiesIfBetweenOurSequencesAlone)
{
        static_assert([] -> bool {
                auto const a      = test::algorithm::patterned(xstd::bit_array<70>());
                auto b            = xstd::bit_array<80>();
                auto const source = test::algorithm::bools_of(a);
                auto model        = test::algorithm::bools_of(b);
                auto const want   = std::ranges::replace_copy_if(source, model.begin() + 5, std::identity(), false);
                auto const r      = xstd::ranges::bit_replace_copy_if(a, b.begin() + 5, std::identity(), false);
                return r.out - b.begin() == want.out - model.begin() and test::algorithm::bools_of(b) == model;
        }());
        using A  = xstd::bit_array<8>;
        using It = std::ranges::iterator_t<A>;
        static_assert(copyable<A, std::ranges::iterator_t<xstd::bit_vector>> and not copyable<A, std::ranges::iterator_t<A const>> and not copyable<A, std::vector<bool>::iterator>);
        static_assert(not copyable<std::vector<bool>, It> and not copyable<xstd::bit_fixed_set<8>, It>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_replace_copy_if(A(), std::declval<It>(), std::identity(), false)), std::ranges::replace_copy_if_result<std::ranges::dangling, It>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// From two iterators, as std::ranges::replace_copy_if and std::replace_copy_if, into an offset destination.
BOOST_AUTO_TEST_CASE(ReplaceCopiesIfFromBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto want               = xstd::bit_vector(140UZ);
                auto got                = want;
                auto classic            = want;
                auto const range_result = xstd::ranges::bit_replace_copy_if(w, want.begin() + 67, std::identity(), false);
                auto const iter_result  = xstd::ranges::bit_replace_copy_if(first, last, got.begin() + 67, std::identity(), false);
                auto const classic_end  = xstd::bit_replace_copy_if(first, last, classic.begin() + 67, std::identity(), false);
                return got == want and classic == want and iter_result.in == last and iter_result.out - got.begin() == range_result.out - want.begin() and classic_end - classic.begin() == range_result.out - want.begin();
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(replace_copy_if_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not replace_copy_if_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
