//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// The bitwise assignments in place, each type with and without the number of ones after it, which a bit_set keeps.

#include <xstd/bits/bit_set.hpp>      // bit_fixed_set, bit_set
#include <xstd/bits/bit_valarray.hpp> // bit_valarray
#include <boost/dynamic_bitset.hpp>   // dynamic_bitset
#include <benchmark/benchmark.h>      // ClobberMemory, DoNotOptimize, Initialize, RegisterBenchmark, RunSpecifiedBenchmarks, Shutdown, State
#include <bitset>                     // bitset
#include <cstddef>                    // size_t
#include <ranges>                     // iota
#include <string>                     // string, to_string

namespace {

template<class T>
concept keyed = requires { typename T::key_type; };

// Every step-th position of n, and the last, so that each type covers the same blocks.
template<class T>
[[nodiscard]] auto multiples(std::size_t step, std::size_t n)
        -> T
{
        auto t = T{};
        if constexpr (not keyed<T> and requires { t.resize(n); }) {
                t.resize(n);
        }
        for (auto const k : std::views::iota(0UZ, n)) {
                if (k % step == 0UZ or k + 1UZ == n) {
                        if constexpr (keyed<T>) {
                                t.insert(k);
                        } else {
                                t[k] = true;
                        }
                }
        }
        return t;
}

template<class T>
[[nodiscard]] auto ones(T const& t) noexcept
        -> std::size_t
        requires keyed<T> or requires { t.count(); }
{
        if constexpr (keyed<T>) {
                return t.size();
        } else {
                return t.count();
        }
}

template<class T, class Op>
auto add(std::string const& name, std::string const& column, std::size_t n, std::size_t m, Op op)
        -> void
{
        auto const widths = std::to_string(n) + (n == m ? "" : "," + std::to_string(m));
        benchmark::RegisterBenchmark(name + "/" + column + "/" + widths, [=](benchmark::State& state) -> void {
                auto a       = multiples<T>(2UZ, n);
                auto const b = multiples<T>(3UZ, m);
                for (auto _ : state) {
                        op(a, b);
                        benchmark::DoNotOptimize(a);
                        benchmark::ClobberMemory();
                }
        });
        if constexpr (requires (T const& t) { ones(t); }) {
                benchmark::RegisterBenchmark(name + "+count/" + column + "/" + widths, [=](benchmark::State& state) -> void {
                        auto a       = multiples<T>(2UZ, n);
                        auto const b = multiples<T>(3UZ, m);
                        for (auto _ : state) {
                                op(a, b);
                                auto count = ones(a);
                                benchmark::DoNotOptimize(count);
                                benchmark::ClobberMemory();
                        }
                });
        }
}

} // namespace

auto main(int argc, char** argv)
        -> int
{
        auto const each = [](auto add_all) -> void {
                add_all("or", [](auto& a, auto const& b) -> void { a |= b; });
                add_all("and", [](auto& a, auto const& b) -> void { a &= b; });
                add_all("xor", [](auto& a, auto const& b) -> void { a ^= b; });
        };
        each([](std::string const& name, auto op) -> void {
                for (auto const n : {64UZ, 1'000UZ, 100'000UZ}) {
                        add<xstd::bit_set>(name, "bit_set", n, n, op);
                        add<xstd::bit_valarray>(name, "bit_valarray", n, n, op);
                        add<boost::dynamic_bitset<>>(name, "dynamic_bitset", n, n, op);
                }
                add<xstd::bit_fixed_set<64>>(name, "bit_fixed_set", 64UZ, 64UZ, op);
                add<std::bitset<64>>(name, "bitset", 64UZ, 64UZ, op);
                add<xstd::bit_fixed_set<128>>(name, "bit_fixed_set", 128UZ, 128UZ, op);
                add<std::bitset<128>>(name, "bitset", 128UZ, 128UZ, op);
                add<xstd::bit_fixed_set<1'000>>(name, "bit_fixed_set", 1'000UZ, 1'000UZ, op);
                add<std::bitset<1'000>>(name, "bitset", 1'000UZ, 1'000UZ, op);
        });
        // A narrow right operand under a wide left one, which bit_set alone takes.
        add<xstd::bit_set>("or", "bit_set", 100'000UZ, 1'000UZ, [](auto& a, auto const& b) -> void { a |= b; });

        benchmark::Initialize(&argc, argv);
        benchmark::RunSpecifiedBenchmarks();
        benchmark::Shutdown();
}
