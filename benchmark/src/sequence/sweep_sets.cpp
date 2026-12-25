//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// The set operations of [alg.set.operations] over bit_set, against sorted vectors of keys and dynamic_bitset's operators.

#include <xstd/bits/bit_algorithm/bit_disjoint.hpp>                          // bit_disjoint
#include <xstd/bits/bit_algorithm/bit_includes.hpp>                          // bit_includes
#include <xstd/bits/bit_algorithm/bit_intersects.hpp>                        // bit_intersects
#include <xstd/bits/bit_algorithm/bit_lexicographical_compare_three_way.hpp> // bit_lexicographical_compare_three_way
#include <xstd/bits/bit_algorithm/bit_set_difference.hpp>                    // bit_set_difference, spelled by XSTD_SWEEP_SET_OPERATION
#include <xstd/bits/bit_algorithm/bit_set_intersection.hpp>                  // bit_set_intersection, spelled by XSTD_SWEEP_SET_OPERATION
#include <xstd/bits/bit_algorithm/bit_set_symmetric_difference.hpp>          // bit_set_symmetric_difference, spelled by XSTD_SWEEP_SET_OPERATION
#include <xstd/bits/bit_algorithm/bit_set_union.hpp>                         // bit_set_union, spelled by XSTD_SWEEP_SET_OPERATION
#include <xstd/bits/bit_set.hpp>                                             // bit_set
#include "sweep.hpp"                                                         // add, input, scrambled, shapes, whole_shapes
#include <boost/dynamic_bitset.hpp>                                          // dynamic_bitset
#include <benchmark/benchmark.h>                                             // DoNotOptimize, Initialize, RegisterBenchmark, RunSpecifiedBenchmarks, Shutdown, State
#include <algorithm>                                                         // includes, lexicographical_compare_three_way, set_difference, set_intersection, set_symmetric_difference, set_union
#include <cstddef>                                                           // size_t
#include <iterator>                                                          // back_inserter
#include <ranges>                                                            // iota
#include <string>                                                            // string
#include <vector>                                                            // vector

namespace {

using keys   = std::vector<std::size_t>;
using bitset = boost::dynamic_bitset<>;

// The two operands of a set operation over a universe of n keys, the second a third as dense and, if nested, inside the first.
template<class S>
struct operands
{
        S a;
        S b;
};

enum class relation : unsigned char
{
        overlapping,
        nested,
        separate,
};

template<class S>
[[nodiscard]] auto operands_over(std::size_t n, relation r)
        -> operands<S>
{
        auto result = operands<S>{};
        if constexpr (requires { result.a.resize(n); result.a.set(0UZ); }) {
                result.a.resize(n);
                result.b.resize(n);
        }
        auto const insert = [](S& s, std::size_t k) -> void {
                if constexpr (requires { s.push_back(k); s.front() = k; }) {
                        s.push_back(k);
                } else if constexpr (requires { s.insert(k); }) {
                        s.insert(k);
                } else {
                        s.set(k);
                }
        };
        for (auto const k : std::views::iota(0UZ, n)) {
                auto const in_a = sweep::scrambled{}(k, n);
                if (in_a) {
                        insert(result.a, k);
                }
                if (k % 3UZ == 0UZ and (r == relation::overlapping or in_a == (r == relation::nested))) {
                        insert(result.b, k);
                }
        }
        return result;
}

template<class S, class Body>
auto add(std::string const& name, char const* column, relation r, Body body)
        -> void
{
        benchmark::RegisterBenchmark(name + "/" + column, [=](benchmark::State& state) -> void {
                auto const s = operands_over<S>(static_cast<std::size_t>(state.range(0)), r);
                for (auto _ : state) {
                        auto result = body(s.a, s.b);
                        benchmark::DoNotOptimize(result);
                        benchmark::ClobberMemory();
                }
        })->Apply(sweep::whole_shapes);
}

#define XSTD_SWEEP_SET_OPERATION(name, expression) \
        add<keys>(#name, "sorted_keys", relation::overlapping, [](auto const& a, auto const& b) { \
                auto out = keys{}; \
                out.reserve(a.size() + b.size()); \
                std::ranges::name(a, b, std::back_inserter(out)); \
                return out; \
        }); \
        add<bitset>(#name, "dynamic_bitset", relation::overlapping, [](auto const& a, auto const& b) -> bitset { return expression; }); \
        add<xstd::bit_set>(#name, "bit_set_bit", relation::overlapping, [](auto const& a, auto const& b) { return xstd::ranges::bit_##name(a, b); })

auto register_all()
        -> void
{
        XSTD_SWEEP_SET_OPERATION(set_union, a | b);
        XSTD_SWEEP_SET_OPERATION(set_intersection, a & b);
        XSTD_SWEEP_SET_OPERATION(set_difference, a - b);
        XSTD_SWEEP_SET_OPERATION(set_symmetric_difference, a ^ b);
        add<keys>("includes", "sorted_keys", relation::nested, [](auto const& a, auto const& b) { return std::ranges::includes(a, b); });
        add<bitset>("includes", "dynamic_bitset", relation::nested, [](auto const& a, auto const& b) { return b.is_subset_of(a); });
        add<xstd::bit_set>("includes", "bit_set_bit", relation::nested, [](auto const& a, auto const& b) { return xstd::ranges::bit_includes(a, b); });
        add<bitset>("disjoint", "dynamic_bitset", relation::separate, [](auto const& a, auto const& b) { return not a.intersects(b); });
        add<xstd::bit_set>("disjoint", "bit_set_bit", relation::separate, [](auto const& a, auto const& b) { return xstd::ranges::bit_disjoint(a, b); });
        add<bitset>("intersects", "dynamic_bitset", relation::separate, [](auto const& a, auto const& b) { return a.intersects(b); });
        add<xstd::bit_set>("intersects", "bit_set_bit", relation::separate, [](auto const& a, auto const& b) { return xstd::ranges::bit_intersects(a, b); });

        // Sequences rather than sets, and only the classic form exists.
        auto const compare = [](auto& s) { return std::lexicographical_compare_three_way(s.first(), s.last(), s.first2(), s.last2()) < 0; };
        auto const name    = std::string("lexicographical_compare_three_way");
        sweep::add<std::vector<unsigned char>>(name, "bytes", sweep::scrambled{}, sweep::input::kept, compare)->Apply(sweep::shapes);
        sweep::add<std::vector<bool>>(name, "vector_bool", sweep::scrambled{}, sweep::input::kept, compare)->Apply(sweep::shapes);
        sweep::add<xstd::bit_vector>(name, "bit_vector_std", sweep::scrambled{}, sweep::input::kept, compare)->Apply(sweep::shapes);
        sweep::add<xstd::bit_vector>(name, "bit_vector_bit", sweep::scrambled{}, sweep::input::kept, [](auto& s) { return xstd::bit_lexicographical_compare_three_way(s.first(), s.last(), s.first2(), s.last2()) < 0; })->Apply(sweep::shapes);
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
