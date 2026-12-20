//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BENCHMARK_SEQUENCE_HINNANT_HPP
#define XSTD_BITS_BENCHMARK_SEQUENCE_HINNANT_HPP

// Howard Hinnant's seven algorithms from "On vector<bool>" (2012), each over 100,000 positions, a column a type.

#include <algorithm>             // copy, count, equal, fill, find, rotate, swap_ranges
#include <benchmark/benchmark.h> // ClobberMemory, DoNotOptimize, State
#include <cstddef>               // ptrdiff_t, size_t

namespace hinnant {

inline constexpr auto size     = 100'000UZ;
inline constexpr auto set_true = 95'000UZ;

// The standard algorithms over a container's own iterators.
template<class C>
struct std_algorithms
{
        using container = C;

        static constexpr auto one = static_cast<typename C::value_type>(true);

        [[nodiscard]] static auto find(C const& c)
        {
                return std::find(c.begin(), c.end(), one);
        }

        [[nodiscard]] static auto count(C const& c)
        {
                return std::count(c.begin(), c.end(), one);
        }

        static auto fill(C& c)
                -> void
        {
                std::fill(c.begin(), c.end(), one);
        }

        [[nodiscard]] static auto copy(C const& src, C& dst)
        {
                return std::copy(src.begin(), src.end(), dst.begin());
        }

        [[nodiscard]] static auto swap_ranges(C& c1, C& c2)
        {
                return std::swap_ranges(c1.begin(), c1.end(), c2.begin());
        }

        [[nodiscard]] static auto rotate(C& c)
        {
                return std::rotate(c.begin(), c.begin() + static_cast<std::ptrdiff_t>(c.size() / 4), c.end());
        }

        [[nodiscard]] static auto equal(C const& c1, C const& c2)
        {
                return std::equal(c1.begin(), c1.end(), c2.begin());
        }
};

template<class Column>
[[nodiscard]] auto one_true()
        -> typename Column::container
{
        auto c      = typename Column::container(size);
        c[set_true] = true;
        return c;
}

} // namespace hinnant

template<class Column>
auto bm_find(benchmark::State& state)
        -> void
{
        auto const c = hinnant::one_true<Column>();
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::find(c));
        }
}

template<class Column>
auto bm_count(benchmark::State& state)
        -> void
{
        auto const c = hinnant::one_true<Column>();
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::count(c));
        }
}

template<class Column>
auto bm_fill(benchmark::State& state)
        -> void
{
        auto c = typename Column::container(hinnant::size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(c);
                Column::fill(c);
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_copy(benchmark::State& state)
        -> void
{
        auto const src = typename Column::container(hinnant::size);
        auto dst       = typename Column::container(hinnant::size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::copy(src, dst));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_swap_ranges(benchmark::State& state)
        -> void
{
        auto c1 = typename Column::container(hinnant::size);
        auto c2 = typename Column::container(hinnant::size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::swap_ranges(c1, c2));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_rotate(benchmark::State& state)
        -> void
{
        auto c = typename Column::container(hinnant::size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::rotate(c));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_equal(benchmark::State& state)
        -> void
{
        auto const c1 = typename Column::container(hinnant::size);
        auto const c2 = typename Column::container(hinnant::size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::equal(c1, c2));
        }
}

#endif // XSTD_BITS_BENCHMARK_SEQUENCE_HINNANT_HPP
