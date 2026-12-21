//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// The bit_ algorithms beyond Hinnant's seven, a family at a time, against the standard ones and dynamic_bitset.

#include <xstd/bits/bit_algorithm/bit_reverse.hpp>      // bit_reverse
#include <xstd/bits/bit_algorithm/bit_reverse_copy.hpp> // bit_reverse_copy
#include <xstd/bits/bit_algorithm/bit_shift_left.hpp>   // bit_shift_left
#include <xstd/bits/bit_algorithm/bit_shift_right.hpp>  // bit_shift_right
#include <xstd/bits/bit_vector.hpp>                     // bit_vector
#include <boost/dynamic_bitset.hpp>                     // dynamic_bitset
#include <benchmark/benchmark.h>                        // ClobberMemory, DoNotOptimize, BENCHMARK_TEMPLATE, BENCHMARK_MAIN, State
#include <algorithm>                                    // reverse, reverse_copy, shift_left, shift_right
#include <cstddef>                                      // ptrdiff_t, size_t
#include <vector>                                       // vector

namespace {

// range(0) positions from offset range(1), in a container holding exactly those and the offset before them.
auto width(benchmark::State const& state)
        -> std::size_t
{
        return static_cast<std::size_t>(state.range(0));
}

auto offset(benchmark::State const& state)
        -> std::ptrdiff_t
{
        return static_cast<std::ptrdiff_t>(state.range(1));
}

// A shift by a third and a little, so that neither the count nor what remains is a whole number of blocks.
auto shift_count(benchmark::State const& state)
        -> std::ptrdiff_t
{
        return static_cast<std::ptrdiff_t>((width(state) / 3UZ) + 5UZ);
}

// Every third position set, so that a reversal or a shift moves bits rather than zeros.
template<class C>
auto striped(std::size_t n)
        -> C
{
        auto c = C(n);
        for (auto i = 0UZ; i < n; i += 3UZ) {
                c[i] = true;
        }
        return c;
}

// The standard algorithms over a container's own iterators.
template<class C>
struct std_algorithms
{
        using container = C;

        static auto reverse(C& c, std::ptrdiff_t off)
                -> void
        {
                std::reverse(c.begin() + off, c.end());
        }

        [[nodiscard]] static auto reverse_copy(C const& src, std::ptrdiff_t off, C& dst)
        {
                return std::reverse_copy(src.begin() + off, src.end(), dst.begin() + off);
        }

        [[nodiscard]] static auto shift_left(C& c, std::ptrdiff_t off, std::ptrdiff_t n)
        {
                return std::shift_left(c.begin() + off, c.end(), n);
        }

        [[nodiscard]] static auto shift_right(C& c, std::ptrdiff_t off, std::ptrdiff_t n)
        {
                return std::shift_right(c.begin() + off, c.end(), n);
        }
};

// The bit_ algorithms over bit_vector's iterators.
struct bit_algorithms
{
        using container = xstd::bit_vector;

        static auto reverse(container& c, std::ptrdiff_t off)
                -> void
        {
                xstd::bit_reverse(c.begin() + off, c.end());
        }

        [[nodiscard]] static auto reverse_copy(container const& src, std::ptrdiff_t off, container& dst)
        {
                return xstd::bit_reverse_copy(src.begin() + off, src.end(), dst.begin() + off);
        }

        [[nodiscard]] static auto shift_left(container& c, std::ptrdiff_t off, std::ptrdiff_t n)
        {
                return xstd::bit_shift_left(c.begin() + off, c.end(), n);
        }

        [[nodiscard]] static auto shift_right(container& c, std::ptrdiff_t off, std::ptrdiff_t n)
        {
                return xstd::bit_shift_right(c.begin() + off, c.end(), n);
        }
};

// Boost.DynamicBitset's whole-container shifts, filling with zeros; index 0 is its low bit, so >>= is shift_left.
struct dynamic_bitset_members
{
        using container = boost::dynamic_bitset<>;

        [[nodiscard]] static auto shift_left(container& c, std::ptrdiff_t, std::ptrdiff_t n)
                -> container&
        {
                return c >>= static_cast<std::size_t>(n);
        }

        [[nodiscard]] static auto shift_right(container& c, std::ptrdiff_t, std::ptrdiff_t n)
                -> container&
        {
                return c <<= static_cast<std::size_t>(n);
        }
};

using bytes_std          = std_algorithms<std::vector<unsigned char>>;
using vector_bool_std    = std_algorithms<std::vector<bool>>;
using bit_vector_std     = std_algorithms<xstd::bit_vector>;
using bit_vector_bit     = bit_algorithms;
using dynamic_bitset_own = dynamic_bitset_members;

template<class Column>
auto bm_reverse(benchmark::State& state)
        -> void
{
        auto c = striped<typename Column::container>(static_cast<std::size_t>(offset(state)) + width(state));
        for (auto _ : state) {
                Column::reverse(c, offset(state));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_reverse_copy(benchmark::State& state)
        -> void
{
        auto const n   = static_cast<std::size_t>(offset(state)) + width(state);
        auto const src = striped<typename Column::container>(n);
        auto dst       = typename Column::container(n);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::reverse_copy(src, offset(state), dst));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_shift_left(benchmark::State& state)
        -> void
{
        auto c = striped<typename Column::container>(static_cast<std::size_t>(offset(state)) + width(state));
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::shift_left(c, offset(state), shift_count(state)));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_shift_right(benchmark::State& state)
        -> void
{
        auto c = striped<typename Column::container>(static_cast<std::size_t>(offset(state)) + width(state));
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::shift_right(c, offset(state), shift_count(state)));
                benchmark::ClobberMemory();
        }
}

// Widths of one block, a short run and Hinnant's 100,000, each from a block boundary and from three past one.
auto shapes(benchmark::internal::Benchmark* b)
        -> void
{
        b->ArgsProduct({{64, 1'000, 100'000}, {0, 3}});
}

// dynamic_bitset shifts the whole container, so it runs from a block boundary only.
auto whole_shapes(benchmark::internal::Benchmark* b)
        -> void
{
        b->ArgsProduct({{64, 1'000, 100'000}, {0}});
}

} // namespace

BENCHMARK_TEMPLATE(bm_reverse, bytes_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_reverse, vector_bool_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_reverse, bit_vector_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_reverse, bit_vector_bit)->Apply(shapes);

BENCHMARK_TEMPLATE(bm_reverse_copy, bytes_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_reverse_copy, vector_bool_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_reverse_copy, bit_vector_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_reverse_copy, bit_vector_bit)->Apply(shapes);

BENCHMARK_TEMPLATE(bm_shift_left, bytes_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_shift_left, vector_bool_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_shift_left, dynamic_bitset_own)->Apply(whole_shapes);
BENCHMARK_TEMPLATE(bm_shift_left, bit_vector_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_shift_left, bit_vector_bit)->Apply(shapes);

BENCHMARK_TEMPLATE(bm_shift_right, bytes_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_shift_right, vector_bool_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_shift_right, dynamic_bitset_own)->Apply(whole_shapes);
BENCHMARK_TEMPLATE(bm_shift_right, bit_vector_std)->Apply(shapes);
BENCHMARK_TEMPLATE(bm_shift_right, bit_vector_bit)->Apply(shapes);

BENCHMARK_MAIN();
