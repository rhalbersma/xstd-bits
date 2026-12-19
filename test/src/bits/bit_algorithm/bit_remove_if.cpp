//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>              // bools_of, for_each_sequence, patterned, sequences, writes_through_iterators_as_window
#include <test/for_each_type.hpp>                    // for_each_type
#include <xstd/bits/bit_algorithm/bit_remove_if.hpp> // bit_remove_if
#include <xstd/bits/bit_array.hpp>                   // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>       // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>           // bit_span
#include <boost/test/unit_test.hpp>                  // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                 // equal, remove_if
#include <concepts>                                  // same_as
#include <cstddef>                                   // ptrdiff_t
#include <cstdint>                                   // uint8_t
#include <functional>                                // identity, logical_not
#include <ranges>                                    // begin, dangling, drop, end, iota, iterator_t, size, take
#include <tuple>                                     // apply, tuple
#include <utility>                                   // declval, forward
#include <vector>                                    // vector

BOOST_AUTO_TEST_SUITE(BitRemoveIf)

namespace {

template<class I>
concept remove_if_between = requires (I i) { xstd::ranges::bit_remove_if(i, i, std::identity()); xstd::bit_remove_if(i, i, std::identity()); };

template<class R>
concept permutable = requires (R&& r) { xstd::ranges::bit_remove_if(std::forward<R>(r), std::identity()); };

// Every predicate on one bool, each spelled as a caller would.
constexpr auto argument_sets = std::tuple(std::tuple([](bool) -> bool { return false; }), std::tuple([](bool) -> bool { return true; }), std::tuple(std::identity()), std::tuple(std::logical_not<>()), std::tuple([](bool b) -> int { return b ? 0 : 7; }));

// Whether two sequences of bools agree on their first n.
[[nodiscard]] constexpr auto same_prefix(std::vector<bool> const& x, std::vector<bool> const& y, std::ptrdiff_t n)
        -> bool
{
        return std::ranges::equal(x | std::views::take(n), y | std::views::take(n));
}

// The algorithm on x, as owner or whole view, and std::ranges::remove_if on its bools: the kept bools and the split.
template<class X, class... Args>
[[nodiscard]] constexpr auto agrees(X x, bool through_view, Args... args)
        -> bool
{
        auto model        = test::algorithm::bools_of(x);
        auto const want   = std::ranges::remove_if(model, args...);
        auto const kept   = want.begin() - model.begin();
        auto const splits = [&](auto&& r) -> bool {
                auto const [first, last] = xstd::ranges::bit_remove_if(r, args...);
                return first - std::ranges::begin(r) == kept and last == std::ranges::end(r);
        };
        auto const split = through_view ? splits(xstd::bit_span(x)) : splits(x);
        return split and same_prefix(test::algorithm::bools_of(x), model, kept);
}

// The algorithm on a copy of x for every argument set, as owner and whole view.
template<class X>
[[nodiscard]] auto disagreements(X const& x)
        -> int
{
        auto wrong = 0;
        std::apply([&](auto const&... sets) -> void {
                ((wrong += static_cast<int>(not std::apply([&](auto... args) -> bool { return agrees(x, false, args...) and agrees(x, true, args...); }, sets))), ...);
        },
                   argument_sets);
        return wrong;
}

} // namespace

// Every input of every column of ours, as an owner and through a whole view, across blocks, widths and storages.
BOOST_AUTO_TEST_CASE(AgreesWithRangesRemoveIfOverEveryColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += disagreements(x); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window keeps what std::ranges::remove_if keeps of its positions and leaves every other position as it was.
BOOST_AUTO_TEST_CASE(AWindowWritesItsOwnPositionsAlone)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        for (auto const lo : std::views::iota(0UZ, std::ranges::size(a) + 1UZ)) {
                for (auto const hi : std::views::iota(lo, std::ranges::size(a) + 1UZ)) {
                        std::apply([&](auto const&... sets) -> void {
                                ((wrong += std::apply([&](auto... args) -> int {
                                          auto b          = a;
                                          auto model      = test::algorithm::bools_of(a);
                                          auto const l    = static_cast<std::ptrdiff_t>(lo);
                                          auto const h    = static_cast<std::ptrdiff_t>(hi);
                                          auto const want = std::ranges::remove_if(model.begin() + l, model.begin() + h, args...);
                                          auto const w    = xstd::bit_span(b).subspan(lo, hi - lo);
                                          auto const got  = xstd::ranges::bit_remove_if(w, args...);
                                          auto const kept = want.begin() - model.begin();
                                          auto const bits = test::algorithm::bools_of(b);
                                          auto const tail = std::ranges::equal(bits | std::views::drop(h), model | std::views::drop(h));
                                          return static_cast<int>(got.begin() - w.begin() != kept - l or got.end() != w.end() or not same_prefix(bits, model, kept) or not tail);
                                  },
                                                      sets)),
                                 ...);
                        },
                                   argument_sets);
                }
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// In a constant expression, and over writable bools of ours alone: never a const owner, a set or std::vector<bool>.
BOOST_AUTO_TEST_CASE(RemovesIfOurWritableSequencesAlone)
{
        static_assert(agrees(test::algorithm::patterned(xstd::bit_array<70>()), false, std::identity()) and agrees(test::algorithm::patterned(xstd::bit_array<70>()), true, std::identity()));
        static_assert(permutable<xstd::bit_array<8>&> and permutable<decltype(xstd::bit_span(std::declval<xstd::bit_array<8>&>()).subspan(1UZ, 3UZ))>);
        static_assert(not permutable<xstd::bit_array<8> const&> and not permutable<std::vector<bool>&> and not permutable<xstd::bit_fixed_set<8>&>);
        static_assert(std::same_as<decltype(xstd::ranges::bit_remove_if(xstd::bit_array<8>(), std::identity())), std::ranges::dangling>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as std::ranges::remove_if and std::remove_if, keeping as many as the model keeps.
BOOST_AUTO_TEST_CASE(RemovesIfBetweenTwoIterators)
{
        static constexpr auto kept = [](auto first, auto last) -> std::ptrdiff_t { auto model = std::vector<bool>(first, last); return std::ranges::remove_if(model, std::identity()).begin() - model.begin(); };
        auto const ranges          = [](auto first, auto last) -> bool {
                auto const n        = kept(first, last);
                auto const [lo, hi] = xstd::ranges::bit_remove_if(first, last, std::identity());
                return lo - first == n and hi == last;
        };
        auto const classic = [](auto first, auto last) -> bool { auto const n = kept(first, last); return xstd::bit_remove_if(first, last, std::identity()) - first == n; };
        auto const window  = [](auto w) -> void { static_cast<void>(xstd::ranges::bit_remove_if(w, std::identity())); };
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), ranges, window), 0);
        BOOST_CHECK_EQUAL(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), classic, window), 0);
        static_assert(test::algorithm::writes_through_iterators_as_window(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), ranges, window) == 0);
        static_assert(remove_if_between<std::ranges::iterator_t<xstd::bit_array<8>>> and not remove_if_between<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not remove_if_between<std::vector<bool>::iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
