//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                      // agrees_through_iterators, bools_of, for_each_sequence, for_each_window, patterned, sequences, sorted, striped_vector
#include <test/for_each_type.hpp>                            // for_each_type
#include <xstd/bits/bit_algorithm/bit_partial_sort_copy.hpp> // bit_partial_sort_copy
#include <xstd/bits/bit_array.hpp>                           // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>               // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                   // bit_span
#include <xstd/bits/bit_vector.hpp>                          // bit_vector
#include <boost/test/unit_test.hpp>                          // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                         // partial_sort_copy, partial_sort_copy_result
#include <concepts>                                          // same_as
#include <cstddef>                                           // size_t
#include <cstdint>                                           // uint64_t, uint8_t
#include <ranges>                                            // begin, dangling, end, iterator_t, size
#include <utility>                                           // declval, forward
#include <vector>                                            // vector

BOOST_AUTO_TEST_SUITE(BitPartialSortCopy)

namespace {

template<class I>
concept partial_sort_copy_between = requires (I i) { xstd::ranges::bit_partial_sort_copy(i, i, xstd::bit_vector().begin(), xstd::bit_vector().end()); xstd::bit_partial_sort_copy(i, i, xstd::bit_vector().begin(), xstd::bit_vector().end()); };

template<class R, class D>
concept copyable = requires (R const& r, D&& d) { xstd::ranges::bit_partial_sort_copy(r, std::forward<D>(d)); };

// The algorithm and std::ranges::partial_sort_copy from r into a striped window over Block of m positions at 3.
template<class Block, class R>
[[nodiscard]] auto agrees(R const& r, std::size_t m)
        -> bool
{
        auto const source = test::algorithm::bools_of(r);
        auto dst          = test::algorithm::striped_vector<Block>(m + 8UZ);
        auto model        = test::algorithm::bools_of(dst);
        auto const result = xstd::bit_span(dst).subspan(3UZ, m);
        auto const want   = std::ranges::partial_sort_copy(source, std::ranges::subrange(model.begin() + 3, model.begin() + 3 + static_cast<std::ptrdiff_t>(m)));
        auto const got    = xstd::ranges::bit_partial_sort_copy(r, result);
        return got.in == std::ranges::end(r) and got.out - std::ranges::begin(result) == want.out - (model.begin() + 3) and test::algorithm::bools_of(dst) == model;
}

// Into results shorter than r, as long and longer, in either block width.
template<class R>
[[nodiscard]] auto disagreements(R const& r)
        -> int
{
        auto const n = std::ranges::size(r);
        auto wrong   = 0;
        for (auto const m : {0UZ, n / 2UZ, n, n + 5UZ, 70UZ}) {
                wrong += static_cast<int>(not agrees<std::uint8_t>(r, m)) + static_cast<int>(not agrees<std::uint64_t>(r, m));
        }
        return wrong;
}

} // namespace

// Every input of every column of ours and the whole views over them, into results of several lengths.
BOOST_AUTO_TEST_CASE(AgreesWithRangesPartialSortCopyOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += disagreements(x) + disagreements(xstd::bit_span(x)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window copies the least of its own positions alone, at every offset and length.
BOOST_AUTO_TEST_CASE(AWindowCopiesItsOwnPositions)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += disagreements(w); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, between bools of ours alone, into a result that writes.
BOOST_AUTO_TEST_CASE(CopiesBetweenOurSequencesAlone)
{
        static_assert([] -> bool {
                auto const a = test::algorithm::sorted(xstd::bit_array<70>(), 30UZ);
                auto b       = test::algorithm::sorted(xstd::bit_array<40>(), 0UZ);
                auto const r = xstd::ranges::bit_partial_sort_copy(a, b);
                return r.out == b.end() and b == test::algorithm::sorted(xstd::bit_array<40>(), 30UZ);
        }());
        using A = xstd::bit_array<8>;
        static_assert(copyable<A, xstd::bit_vector&> and copyable<A, A&> and copyable<A, decltype(xstd::bit_span(std::declval<A&>()).subspan(1UZ, 3UZ))>);
        static_assert(not copyable<A, A const&> and not copyable<A, std::vector<bool>&> and not copyable<A, xstd::bit_fixed_set<8>&>);
        static_assert(not copyable<std::vector<bool>, A&> and not copyable<xstd::bit_fixed_set<8>, A&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_partial_sort_copy(A(), std::declval<A&>())), std::ranges::partial_sort_copy_result<std::ranges::dangling, std::ranges::iterator_t<A>>>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// From between two iterators into two more, as std::ranges::partial_sort_copy and as std::partial_sort_copy.
BOOST_AUTO_TEST_CASE(CopiesFromBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                auto want               = xstd::bit_vector(140UZ);
                auto got                = want;
                auto classic            = want;
                auto const result       = xstd::bit_span(want).subspan(67UZ, 10UZ);
                auto const range_result = xstd::ranges::bit_partial_sort_copy(w, result);
                auto const iter_result  = xstd::ranges::bit_partial_sort_copy(first, last, got.begin() + 67, got.begin() + 77);
                auto const classic_end  = xstd::bit_partial_sort_copy(first, last, classic.begin() + 67, classic.begin() + 77);
                auto const written      = range_result.out - result.begin();
                return got == want and classic == want and iter_result.in == last and iter_result.out - (got.begin() + 67) == written and classic_end - (classic.begin() + 67) == written;
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(partial_sort_copy_between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not partial_sort_copy_between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
