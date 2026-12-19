//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>                    // agrees_through_iterators, for_each_sequence, for_each_window, patterned, sequences
#include <test/algorithm/sets.hpp>                         // for_each_set, sets
#include <test/for_each_type.hpp>                          // for_each_type
#include <xstd/bits/bit_algorithm/bit_fold_left_first.hpp> // bit_fold_left_first
#include <xstd/bits/bit_array.hpp>                         // basic_bit_array, bit_array
#include <xstd/bits/bit_set/bit_fixed_set.hpp>             // bit_fixed_set
#include <xstd/bits/bit_span/bit_span.hpp>                 // bit_span
#include <boost/test/unit_test.hpp>                        // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_ERROR
#include <algorithm>                                       // fold_left
#include <cstddef>                                         // size_t
#include <cstdint>                                         // uint8_t
#include <iterator>                                        // next
#include <optional>                                        // optional
#include <ranges>                                          // begin, end, iterator_t, range_value_t
#include <string>                                          // string
#include <string_view>                                     // string_view
#include <type_traits>                                     // decay_t, invoke_result_t
#include <typeinfo>                                        // typeid
#include <vector>                                          // vector

BOOST_AUTO_TEST_SUITE(BitFoldLeftFirst)

namespace {

// The standard's specification over r, from std::ranges::fold_left alone: libc++ 22 has no other fold.
template<class R, class F>
[[nodiscard]] constexpr auto model_left_first(R const& r, F f)
{
        using U          = std::decay_t<std::invoke_result_t<F&, std::ranges::range_value_t<R>, std::ranges::range_value_t<R>>>;
        auto const first = std::ranges::begin(r);
        if (first == std::ranges::end(r)) {
                return std::optional<U>();
        }
        auto const init = U(*first);
        return std::optional<U>(std::ranges::fold_left(std::ranges::next(first), std::ranges::end(r), init, f));
}

template<class I>
concept between = requires (I i) { xstd::ranges::bit_fold_left_first(i, i, [](bool x, bool y) -> bool { return x != y; }); };

template<class R, class F>
concept callable = requires (R const& r, F f) { xstd::ranges::bit_fold_left_first(r, f); };

constexpr auto on_bools = [](bool x, bool y) -> bool { return x != y; };
constexpr auto on_keys  = [](std::size_t x, std::size_t y) -> std::size_t { return (x * 131UZ) + y + 1UZ; };

// The fold of r, each element by value, as std::ranges::fold_left_first folds it.
template<class R, class F>
[[nodiscard]] constexpr auto agrees_with(R const& r, F f)
        -> bool
{
        return xstd::ranges::bit_fold_left_first(r, f) == model_left_first(r, f);
}

template<class R>
[[nodiscard]] constexpr auto agrees_on_bools(R const& r)
        -> bool
{
        return agrees_with(r, on_bools);
}

template<class R>
[[nodiscard]] constexpr auto agrees_on_keys(R const& r)
        -> bool
{
        return agrees_with(r, on_keys);
}

// The same fold as a hand-written loop, a third answer that names whichever of the other two is wrong.
template<class R, class F>
[[nodiscard]] auto looped_left_first(R const& r, F f)
{
        using U  = std::decay_t<std::invoke_result_t<F&, std::ranges::range_value_t<R>, std::ranges::range_value_t<R>>>;
        auto acc = std::optional<U>();
        for (auto const x : r) {
                acc = acc ? std::optional<U>(f(*acc, static_cast<std::ranges::range_value_t<R>>(x))) : std::optional<U>(U(x));
        }
        return acc;
}

[[nodiscard]] auto spelled(std::optional<bool> const& b)
        -> std::string_view
{
        return not b ? "nullopt" : *b ? "true"
                                      : "false";
}

// Whether r folds as the standard does, and what each answer was where it does not.
template<class R>
[[nodiscard]] auto agrees_or_reports(R const& r)
        -> bool
{
        if (agrees_on_bools(r)) {
                return true;
        }
        auto bits = std::string();
        for (auto const x : r) {
                bits += static_cast<bool>(x) ? '1' : '0';
        }
        BOOST_ERROR(typeid(R).name() << " [" << bits << "]: ours " << spelled(xstd::ranges::bit_fold_left_first(r, on_bools)) << ", std " << spelled(model_left_first(r, on_bools)) << ", loop " << spelled(looped_left_first(r, on_bools)));
        return false;
}

} // namespace

// Every input of every sequence column of ours, owners and the whole views over them.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySequenceColumn)
{
        test::for_each_type<test::algorithm::sequences>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_sequence<X>([&](X const& x) -> void { wrong += static_cast<int>(wrong < 3 ? not agrees_or_reports(x) : not agrees_on_bools(x)) + static_cast<int>(wrong < 3 ? not agrees_or_reports(xstd::bit_span(x)) : not agrees_on_bools(xstd::bit_span(x))); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// A window answers over its own positions alone, at every offset and length across two narrow blocks.
BOOST_AUTO_TEST_CASE(AWindowAnswersOverItsOwnPositions)
{
        auto const a = test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>());
        auto wrong   = 0;
        test::algorithm::for_each_window(xstd::bit_span(a), [&](auto const& w) -> void { wrong += static_cast<int>(not agrees_on_bools(w)); });
        BOOST_CHECK_EQUAL(wrong, 0);
}

// Every input of every set column of ours, ascending and descending, each in its own order.
BOOST_AUTO_TEST_CASE(AgreesWithTheStandardOverEverySetColumn)
{
        test::for_each_type<test::algorithm::sets>([]<class X> -> void {
                auto wrong = 0;
                test::algorithm::for_each_set<X>([&](X const& x) -> void { wrong += static_cast<int>(not agrees_on_keys(x)); });
                BOOST_CHECK_EQUAL(wrong, 0);
        });
}

// In a constant expression too, an empty range included, and over the readings of ours alone.
BOOST_AUTO_TEST_CASE(AnswersAsTheStandardDoes)
{
        static_assert(agrees_on_bools(test::algorithm::patterned(xstd::bit_array<70>())) and agrees_on_bools(xstd::bit_array<0>()));
        static_assert(agrees_on_keys(xstd::bit_fixed_set<70>{2UZ, 5UZ, 64UZ, 69UZ}) and agrees_on_keys(xstd::bit_fixed_set<70>()));
        static_assert(callable<xstd::bit_array<8>, decltype(on_bools)> and not callable<std::vector<bool>, decltype(on_bools)>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

// Between two iterators, as the standard's iterator form, over the same window.
BOOST_AUTO_TEST_CASE(FoldsBetweenTwoIterators)
{
        auto const agrees = [](auto first, auto last, auto const& w) -> bool {
                return xstd::ranges::bit_fold_left_first(first, last, on_bools) == xstd::ranges::bit_fold_left_first(w, on_bools);
        };
        BOOST_CHECK_EQUAL(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 21>()), agrees), 0);
        static_assert(test::algorithm::agrees_through_iterators(test::algorithm::patterned(xstd::basic_bit_array<std::uint8_t, 9>()), agrees) == 0);
        static_assert(between<std::ranges::iterator_t<xstd::bit_array<8> const>> and not between<std::vector<bool>::const_iterator>);
}

BOOST_AUTO_TEST_SUITE_END()
