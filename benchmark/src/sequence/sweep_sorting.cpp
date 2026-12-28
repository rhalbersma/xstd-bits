//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// The bit_ algorithms of [alg.sorting], each against its standard form and dynamic_bitset's member where it has one.

#include <xstd/bits/bit_algorithm/bit_binary_search.hpp>     // bit_binary_search, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_equal_range.hpp>       // bit_equal_range, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_inplace_merge.hpp>     // bit_inplace_merge, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_is_heap.hpp>           // bit_is_heap, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_is_heap_until.hpp>     // bit_is_heap_until, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_is_partitioned.hpp>    // bit_is_partitioned
#include <xstd/bits/bit_algorithm/bit_is_sorted.hpp>         // bit_is_sorted, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_is_sorted_until.hpp>   // bit_is_sorted_until, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_lower_bound.hpp>       // bit_lower_bound, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_make_heap.hpp>         // bit_make_heap, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_max.hpp>               // bit_max
#include <xstd/bits/bit_algorithm/bit_max_element.hpp>       // bit_max_element, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_merge.hpp>             // bit_merge
#include <xstd/bits/bit_algorithm/bit_min.hpp>               // bit_min
#include <xstd/bits/bit_algorithm/bit_min_element.hpp>       // bit_min_element, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_minmax.hpp>            // bit_minmax
#include <xstd/bits/bit_algorithm/bit_minmax_element.hpp>    // bit_minmax_element, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_next_permutation.hpp>  // bit_next_permutation, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_nth_element.hpp>       // bit_nth_element, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_partial_sort.hpp>      // bit_partial_sort, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_partial_sort_copy.hpp> // bit_partial_sort_copy, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_partition.hpp>         // bit_partition
#include <xstd/bits/bit_algorithm/bit_partition_copy.hpp>    // bit_partition_copy
#include <xstd/bits/bit_algorithm/bit_partition_point.hpp>   // bit_partition_point
#include <xstd/bits/bit_algorithm/bit_pop_heap.hpp>          // bit_pop_heap, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_prev_permutation.hpp>  // bit_prev_permutation, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_push_heap.hpp>         // bit_push_heap, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_sort.hpp>              // bit_sort, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_sort_heap.hpp>         // bit_sort_heap, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_stable_partition.hpp>  // bit_stable_partition
#include <xstd/bits/bit_algorithm/bit_stable_sort.hpp>       // bit_stable_sort, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_upper_bound.hpp>       // bit_upper_bound, spelled by XSTD_SWEEP_FORMS
#include "sweep.hpp"                                         // compare, dynamic, input, XSTD_SWEEP_FORMS
#include <benchmark/benchmark.h>                             // Initialize, RunSpecifiedBenchmarks, Shutdown
#include <algorithm>                                         // the standard forms
#include <functional>                                        // identity
#include <utility>                                           // as_const, forward

namespace {

XSTD_SWEEP_FORMS(sort);
XSTD_SWEEP_FORMS(stable_sort);
XSTD_SWEEP_FORMS(partial_sort);
XSTD_SWEEP_FORMS(partial_sort_copy);
XSTD_SWEEP_FORMS(nth_element);
XSTD_SWEEP_FORMS(is_sorted);
XSTD_SWEEP_FORMS(is_sorted_until);
XSTD_SWEEP_FORMS(lower_bound);
XSTD_SWEEP_FORMS(upper_bound);
XSTD_SWEEP_FORMS(equal_range);
XSTD_SWEEP_FORMS(binary_search);

// A bit is its own predicate, so the bit_ form takes none.
struct is_partitioned_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::is_partitioned(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_is_partitioned(std::forward<decltype(x)>(x)...); };
};

// A bit is its own predicate, so the bit_ form takes none.
struct partition_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::partition(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_partition(std::forward<decltype(x)>(x)...); };
};

// A bit is its own predicate, so the bit_ form takes none.
struct stable_partition_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::stable_partition(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_stable_partition(std::forward<decltype(x)>(x)...); };
};

// A bit is its own predicate, so the bit_ form takes none.
struct partition_copy_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::partition_copy(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_partition_copy(std::forward<decltype(x)>(x)...); };
};

// A bit is its own predicate, so the bit_ form takes none.
struct partition_point_forms
{
        static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::partition_point(std::forward<decltype(x)>(x)..., std::identity{}); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_partition_point(std::forward<decltype(x)>(x)...); };
};

struct merge_forms
{
        static constexpr auto standard       = [](auto&&... x) -> decltype(auto) { return std::ranges::merge(std::forward<decltype(x)>(x)...); };
        static constexpr auto bitwise        = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_merge(std::forward<decltype(x)>(x)...); };
        static constexpr auto outgrows_input = true;
};

XSTD_SWEEP_FORMS(inplace_merge);
XSTD_SWEEP_FORMS(push_heap);
XSTD_SWEEP_FORMS(pop_heap);
XSTD_SWEEP_FORMS(make_heap);
XSTD_SWEEP_FORMS(sort_heap);
XSTD_SWEEP_FORMS(is_heap);
XSTD_SWEEP_FORMS(is_heap_until);

// libstdc++ keeps the running result as the iterator's reference, which a proxy to a const bit cannot be reassigned through.
struct min_forms
{
        static constexpr auto standard      = [](auto const& r) { return std::ranges::min(r); };
        static constexpr auto bitwise       = [](auto const& r) { return xstd::ranges::bit_min(r); };
        static constexpr auto takes_proxies = false;
};

// libstdc++ keeps the running result as the iterator's reference, which a proxy to a const bit cannot be reassigned through.
struct max_forms
{
        static constexpr auto standard      = [](auto const& r) { return std::ranges::max(r); };
        static constexpr auto bitwise       = [](auto const& r) { return xstd::ranges::bit_max(r); };
        static constexpr auto takes_proxies = false;
};

// libstdc++ keeps the running result as the iterator's reference, which a proxy to a const bit cannot be reassigned through.
struct minmax_forms
{
        static constexpr auto standard      = [](auto const& r) { return std::ranges::minmax(r); };
        static constexpr auto bitwise       = [](auto const& r) { return xstd::ranges::bit_minmax(r); };
        static constexpr auto takes_proxies = false;
};

XSTD_SWEEP_FORMS(min_element);
XSTD_SWEEP_FORMS(max_element);
XSTD_SWEEP_FORMS(minmax_element);
XSTD_SWEEP_FORMS(next_permutation);
XSTD_SWEEP_FORMS(prev_permutation);

auto register_all()
        -> void
{
        using namespace sweep;
        compare<sort_forms>("sort", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<stable_sort_forms>("stable_sort", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<partial_sort_forms>("partial_sort", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.middle(), s.last()); });
        compare<partial_sort_copy_forms>("partial_sort_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), s.target() + (s.n / 2)); });
        compare<nth_element_forms>("nth_element", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.middle(), s.last()); });
        compare<is_sorted_forms>("is_sorted", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<is_sorted_until_forms>("is_sorted_until", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<lower_bound_forms>("lower_bound", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        compare<upper_bound_forms>("upper_bound", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), false); });
        compare<equal_range_forms>("equal_range", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        compare<binary_search_forms>("binary_search", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        compare<is_partitioned_forms>("is_partitioned", lower_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<partition_forms>("partition", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<stable_partition_forms>("stable_partition", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<partition_copy_forms>("partition_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), s.target2()); });
        compare<partition_point_forms>("partition_point", lower_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<merge_forms>("merge", upper_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2(), s.target()); });
        compare<inplace_merge_forms>("inplace_merge", sorted_halves{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.middle(), s.last()); });
        compare<push_heap_forms>("push_heap", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<pop_heap_forms>("pop_heap", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<make_heap_forms>("make_heap", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<sort_heap_forms>("sort_heap", lower_half{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<is_heap_forms>("is_heap", lower_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<is_heap_until_forms>("is_heap_until", lower_half{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<min_forms>("min", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(std::as_const(s.a)); }, whole_shapes);
        dynamic("min", ones{}, input::kept, [](auto& s) { return s.a.all(); });
        compare<max_forms>("max", zeros{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(std::as_const(s.a)); }, whole_shapes);
        dynamic("max", zeros{}, input::kept, [](auto& s) { return s.a.any(); });
        compare<minmax_forms>("minmax", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(std::as_const(s.a)); }, whole_shapes);
        compare<min_element_forms>("min_element", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<max_element_forms>("max_element", zeros{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<minmax_element_forms>("minmax_element", ones{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<next_permutation_forms>("next_permutation", before_carry{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<prev_permutation_forms>("prev_permutation", before_borrow{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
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
