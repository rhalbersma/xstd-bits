//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// The bit_ algorithms of [alg.nonmodifying], each against its standard form and dynamic_bitset's member where it has one.

#include <xstd/bits/bit_algorithm/bit_adjacent_find.hpp>             // bit_adjacent_find, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_all_of.hpp>                    // bit_all_of
#include <xstd/bits/bit_algorithm/bit_any_of.hpp>                    // bit_any_of
#include <xstd/bits/bit_algorithm/bit_contains.hpp>                  // bit_contains, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_count.hpp>                     // bit_count, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_count_if.hpp>                  // bit_count_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_ends_with.hpp>                 // bit_ends_with
#include <xstd/bits/bit_algorithm/bit_equal.hpp>                     // bit_equal, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find.hpp>                      // bit_find, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_end.hpp>                  // bit_find_end, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_first_of.hpp>             // bit_find_first_of, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_if.hpp>                   // bit_find_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_if_not.hpp>               // bit_find_if_not, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_last.hpp>                 // bit_find_last, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_last_if.hpp>              // bit_find_last_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_find_last_if_not.hpp>          // bit_find_last_if_not, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fold_left.hpp>                 // bit_fold_left, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fold_left_first.hpp>           // bit_fold_left_first, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fold_left_first_with_iter.hpp> // bit_fold_left_first_with_iter, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fold_left_with_iter.hpp>       // bit_fold_left_with_iter, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fold_right.hpp>                // bit_fold_right, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fold_right_last.hpp>           // bit_fold_right_last, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_for_each.hpp>                  // bit_for_each, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_for_each_n.hpp>                // bit_for_each_n, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_is_permutation.hpp>            // bit_is_permutation, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_lexicographical_compare.hpp>   // bit_lexicographical_compare, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_mismatch.hpp>                  // bit_mismatch, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_none_of.hpp>                   // bit_none_of
#include <xstd/bits/bit_algorithm/bit_search.hpp>                    // bit_search, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_search_n.hpp>                  // bit_search_n, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_starts_with.hpp>               // bit_starts_with
#include "sweep.hpp"                                                 // compare, dynamic, input, XSTD_SWEEP_FORMS
#include <benchmark/benchmark.h>                                     // Initialize, RunSpecifiedBenchmarks, Shutdown
#include <algorithm>                                                 // the standard forms
#include <functional>                                                // bit_xor, identity, plus
#include <utility>                                                   // forward

namespace {

// A bit is its own predicate, so the bit_ form takes none.
struct all_of_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::all_of(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_all_of(std::forward<decltype(x)>(x)...); };
};

// A bit is its own predicate, so the bit_ form takes none.
struct any_of_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::any_of(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_any_of(std::forward<decltype(x)>(x)...); };
};

// A bit is its own predicate, so the bit_ form takes none.
struct none_of_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::none_of(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_none_of(std::forward<decltype(x)>(x)...); };
};

XSTD_SWEEP_FORMS(contains);
XSTD_SWEEP_FORMS(for_each);
XSTD_SWEEP_FORMS(for_each_n);
XSTD_SWEEP_FORMS(find);
XSTD_SWEEP_FORMS(find_if);
XSTD_SWEEP_FORMS(find_if_not);
XSTD_SWEEP_FORMS(find_last);
XSTD_SWEEP_FORMS(find_last_if);
XSTD_SWEEP_FORMS(find_last_if_not);
XSTD_SWEEP_FORMS(find_end);
XSTD_SWEEP_FORMS(find_first_of);
XSTD_SWEEP_FORMS(adjacent_find);
XSTD_SWEEP_FORMS(count);
XSTD_SWEEP_FORMS(count_if);
XSTD_SWEEP_FORMS(mismatch);
XSTD_SWEEP_FORMS(equal);
XSTD_SWEEP_FORMS(is_permutation);
XSTD_SWEEP_FORMS(search);
XSTD_SWEEP_FORMS(search_n);

// Written as the comparison it is, for the standard libraries without std::ranges::starts_with.
struct starts_with_forms
{
        static constexpr auto standard = [](auto first1, auto last1, auto first2, auto last2) { return std::ranges::equal(first1, first1 + (last2 - first2), first2, last2); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_starts_with(std::forward<decltype(x)>(x)...); };
};

// Written as the comparison it is, for the standard libraries without std::ranges::ends_with.
struct ends_with_forms
{
        static constexpr auto standard = [](auto first1, auto last1, auto first2, auto last2) { return std::ranges::equal(last1 - (last2 - first2), last1, first2, last2); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_ends_with(std::forward<decltype(x)>(x)...); };
};

XSTD_SWEEP_FORMS(fold_left);
XSTD_SWEEP_FORMS(fold_left_with_iter);
XSTD_SWEEP_FORMS(lexicographical_compare);

// libc++ has fold_left and fold_left_with_iter alone.
#ifdef __cpp_lib_ranges_fold
XSTD_SWEEP_FORMS(fold_left_first);
XSTD_SWEEP_FORMS(fold_left_first_with_iter);
XSTD_SWEEP_FORMS(fold_right);
XSTD_SWEEP_FORMS(fold_right_last);
#endif

auto register_all()
        -> void
{
        using namespace sweep;
        compare<all_of_forms>("all_of", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        dynamic("all_of", ones{}, input::kept, [](auto& s) { return s.a.all(); });
        compare<any_of_forms>("any_of", zeros{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        dynamic("any_of", zeros{}, input::kept, [](auto& s) { return s.a.any(); });
        compare<none_of_forms>("none_of", zeros{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        dynamic("none_of", zeros{}, input::kept, [](auto& s) { return s.a.none(); });
        compare<contains_forms>("contains", zeros{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        dynamic("contains", zeros{}, input::kept, [](auto& s) { return s.a.any(); });
        compare<for_each_forms>("for_each", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return [&] { auto sum = 0UZ; alg(s.first(), s.last(), [&](bool x) -> void { sum += x ? 1UZ : 0UZ; }); return sum; }(); });
        compare<for_each_n_forms>("for_each_n", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return [&] { auto sum = 0UZ; alg(s.first(), s.n, [&](bool x) -> void { sum += x ? 1UZ : 0UZ; }); return sum; }(); });
        compare<find_forms>("find", last_one{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        dynamic("find", last_one{}, input::kept, [](auto& s) { return s.a.find_first(); });
        compare<find_if_forms>("find_if", last_one{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::identity{}); });
        dynamic("find_if", last_one{}, input::kept, [](auto& s) { return s.a.find_first(); });
        compare<find_if_not_forms>("find_if_not", all_but_last{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::identity{}); });
        compare<find_last_forms>("find_last", first_one{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        compare<find_last_if_forms>("find_last_if", first_one{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::identity{}); });
        compare<find_last_if_not_forms>("find_last_if_not", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::identity{}); });
        compare<find_end_forms>("find_end", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.needle(), s.last2()); });
        compare<find_first_of_forms>("find_first_of", last_one{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.last2() - 1, s.last2()); });
        compare<adjacent_find_forms>("adjacent_find", alternating{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<count_forms>("count", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        dynamic("count", scrambled{}, input::kept, [](auto& s) { return s.a.count(); });
        compare<count_if_forms>("count_if", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::identity{}); });
        dynamic("count_if", scrambled{}, input::kept, [](auto& s) { return s.a.count(); });
        compare<mismatch_forms>("mismatch", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2()); });
        compare<equal_forms>("equal", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2()); });
        dynamic("equal", scrambled{}, input::kept, [](auto& s) { return s.a == s.b; });
        compare<is_permutation_forms>("is_permutation", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2()); });
        compare<search_forms>("search", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.needle(), s.last2()); });
        compare<search_n_forms>("search_n", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), 20, true); });
        compare<starts_with_forms>("starts_with", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2() - 1); });
        compare<ends_with_forms>("ends_with", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2() + 1, s.last2()); });
        compare<fold_left_forms>("fold_left", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), 0, std::plus<>{}); });
#ifdef __cpp_lib_ranges_fold
        compare<fold_left_first_forms>("fold_left_first", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::bit_xor<>{}); });
        compare<fold_right_forms>("fold_right", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), 0, std::plus<>{}); });
        compare<fold_right_last_forms>("fold_right_last", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::bit_xor<>{}); });
#endif
        compare<fold_left_with_iter_forms>("fold_left_with_iter", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), 0, std::plus<>{}); });
#ifdef __cpp_lib_ranges_fold
        compare<fold_left_first_with_iter_forms>("fold_left_first_with_iter", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::bit_xor<>{}); });
#endif
        compare<lexicographical_compare_forms>("lexicographical_compare", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2()); });
        dynamic("lexicographical_compare", scrambled{}, input::kept, [](auto& s) { return s.a < s.b; });
}

} // namespace

auto main(int argc, char** argv)
        -> int
{
        benchmark::Initialize(&argc, argv);
        register_all();
        benchmark::RunSpecifiedBenchmarks();
        benchmark::Shutdown();
}
