//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// Howard Hinnant's seven algorithms from "On vector<bool>" (2012), each over 100,000 positions, in seven columns.

#include <xstd/bits/bit_algorithm/bit_copy.hpp>        // bit_copy
#include <xstd/bits/bit_algorithm/bit_count.hpp>       // bit_count
#include <xstd/bits/bit_algorithm/bit_equal.hpp>       // bit_equal
#include <xstd/bits/bit_algorithm/bit_fill.hpp>        // bit_fill
#include <xstd/bits/bit_algorithm/bit_find.hpp>        // bit_find
#include <xstd/bits/bit_algorithm/bit_rotate.hpp>      // bit_rotate
#include <xstd/bits/bit_algorithm/bit_swap_ranges.hpp> // bit_swap_ranges
#include <xstd/bits/bit_vector.hpp>                    // bit_vector
#include <boost/container/vector.hpp>                  // vector
#include <boost/dynamic_bitset/dynamic_bitset.hpp>     // dynamic_bitset
#include <algorithm>                                   // copy, count, equal, fill, find, rotate, swap_ranges
#include <benchmark/benchmark.h>                       // ClobberMemory, DoNotOptimize, BENCHMARK_TEMPLATE, BENCHMARK_MAIN, State
#include <cstddef>                                     // size_t
#include <ranges>                                      // views::iota
#include <vector>                                      // vector

namespace {

inline constexpr auto size     = 100'000UZ;
inline constexpr auto set_true = 95'000UZ;

// A byte loop kept to one position a step: not vectorized, and not turned into memchr, memset, memmove or memcmp.
#if defined(__clang__)
#define HINNANT_SCALAR_FUNCTION [[clang::noinline]] __attribute__((no_builtin))
#define HINNANT_SCALAR_LOOP _Pragma("clang loop vectorize(disable) interleave(disable)")
#elif defined(__GNUC__)
#define HINNANT_SCALAR_FUNCTION [[gnu::noinline, gnu::optimize("no-tree-vectorize", "no-tree-loop-distribute-patterns")]]
#define HINNANT_SCALAR_LOOP _Pragma("GCC novector")
#elif defined(_MSC_VER)
#define HINNANT_SCALAR_FUNCTION __declspec(noinline)
#define HINNANT_SCALAR_LOOP __pragma(loop(no_vector))
#else
#define HINNANT_SCALAR_FUNCTION
#define HINNANT_SCALAR_LOOP
#endif

// One byte a position, a position a step: the non-specialized sequence Hinnant normalized to.
struct scalar_loops
{
        using container = std::vector<unsigned char>;

        static constexpr auto one = static_cast<unsigned char>(true);

        HINNANT_SCALAR_FUNCTION [[nodiscard]] static auto find(container const& c)
                -> container::const_iterator
        {
                HINNANT_SCALAR_LOOP
                for (auto const i : std::views::iota(0UZ, c.size())) {
                        if (c[i] == one) {
                                return c.begin() + static_cast<std::ptrdiff_t>(i);
                        }
                }
                return c.end();
        }

        HINNANT_SCALAR_FUNCTION [[nodiscard]] static auto count(container const& c)
                -> std::size_t
        {
                auto n = 0UZ;
                HINNANT_SCALAR_LOOP
                for (auto const i : std::views::iota(0UZ, c.size())) {
                        n += c[i] == one ? 1UZ : 0UZ;
                }
                return n;
        }

        HINNANT_SCALAR_FUNCTION static auto fill(container& c)
                -> void
        {
                HINNANT_SCALAR_LOOP
                for (auto const i : std::views::iota(0UZ, c.size())) {
                        c[i] = one;
                }
        }

        HINNANT_SCALAR_FUNCTION [[nodiscard]] static auto copy(container const& src, container& dst)
                -> container::iterator
        {
                HINNANT_SCALAR_LOOP
                for (auto const i : std::views::iota(0UZ, src.size())) {
                        dst[i] = src[i];
                }
                return dst.begin() + static_cast<std::ptrdiff_t>(src.size());
        }

        HINNANT_SCALAR_FUNCTION [[nodiscard]] static auto swap_ranges(container& c1, container& c2)
                -> container::iterator
        {
                HINNANT_SCALAR_LOOP
                for (auto const i : std::views::iota(0UZ, c1.size())) {
                        auto const byte = c1[i];
                        c1[i]           = c2[i];
                        c2[i]           = byte;
                }
                return c2.begin() + static_cast<std::ptrdiff_t>(c1.size());
        }

        HINNANT_SCALAR_FUNCTION static auto reverse(container& c, std::size_t lo, std::size_t hi)
                -> void
        {
                HINNANT_SCALAR_LOOP
                for (; lo + 1UZ < hi; ++lo, --hi) {
                        auto const byte = c[lo];
                        c[lo]           = c[hi - 1UZ];
                        c[hi - 1UZ]     = byte;
                }
        }

        // Three reversals, the rotation a generic algorithm without a buffer performs.
        [[nodiscard]] static auto rotate(container& c)
                -> container::iterator
        {
                auto const mid = c.size() / 4;
                reverse(c, 0UZ, mid);
                reverse(c, mid, c.size());
                reverse(c, 0UZ, c.size());
                return c.begin() + static_cast<std::ptrdiff_t>(c.size() - mid);
        }

        HINNANT_SCALAR_FUNCTION [[nodiscard]] static auto equal(container const& c1, container const& c2)
                -> bool
        {
                HINNANT_SCALAR_LOOP
                for (auto const i : std::views::iota(0UZ, c1.size())) {
                        if (c1[i] != c2[i]) {
                                return false;
                        }
                }
                return true;
        }
};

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

// The bit_ algorithms over bit_vector's iterators, in the classic shape Hinnant called the standard ones in.
struct bit_algorithms
{
        using container = xstd::bit_vector;

        [[nodiscard]] static auto find(container const& c)
        {
                return xstd::bit_find(c.begin(), c.end(), true);
        }

        [[nodiscard]] static auto count(container const& c)
        {
                return xstd::bit_count(c.begin(), c.end(), true);
        }

        static auto fill(container& c)
                -> void
        {
                xstd::bit_fill(c.begin(), c.end(), true);
        }

        [[nodiscard]] static auto copy(container const& src, container& dst)
        {
                return xstd::bit_copy(src.begin(), src.end(), dst.begin());
        }

        [[nodiscard]] static auto swap_ranges(container& c1, container& c2)
        {
                return xstd::bit_swap_ranges(c1.begin(), c1.end(), c2.begin());
        }

        [[nodiscard]] static auto rotate(container& c)
        {
                return xstd::bit_rotate(c.begin(), c.begin() + static_cast<std::ptrdiff_t>(c.size() / 4), c.end());
        }

        [[nodiscard]] static auto equal(container const& c1, container const& c2)
        {
                return xstd::bit_equal(c1.begin(), c1.end(), c2.begin());
        }
};

// Boost.DynamicBitset's members where one does the work, else the standard algorithm through its iterators.
struct dynamic_bitset_members
{
        using container = boost::dynamic_bitset<>;

        [[nodiscard]] static auto find(container const& c)
        {
                return c.find_first();
        }

        [[nodiscard]] static auto count(container const& c)
        {
                return c.count();
        }

        static auto fill(container& c)
                -> void
        {
                c.set();
        }

        [[nodiscard]] static auto copy(container const& src, container& dst)
                -> container&
        {
                dst = src;
                return dst;
        }

        // Its member swap exchanges the two buffers in constant time, and its bit reference has no swap of its own.
        [[nodiscard]] static auto swap_ranges(container& c1, container& c2)
        {
                for (auto const i : std::views::iota(0UZ, c1.size())) {
                        bool const bit = c1[i];
                        c1[i]          = c2[i];
                        c2[i]          = bit;
                }
                return c2.end();
        }

        [[nodiscard]] static auto rotate(container& c)
                -> container&
        {
                auto const mid = c.size() / 4;
                c              = (c >> mid) | (c << (c.size() - mid));
                return c;
        }

        [[nodiscard]] static auto equal(container const& c1, container const& c2)
        {
                return c1 == c2;
        }
};

using bytes_scalar = scalar_loops;

// One byte a position through the standard algorithms, which the standard libraries and compilers vectorize.
using bytes_std = std_algorithms<std::vector<unsigned char>>;

// Boost.Container does not specialize vector<bool>, so it stores one bool a byte.
using unpacked_std = std_algorithms<boost::container::vector<bool>>;

// The standard library's packed vector<bool>, through whichever adaptations its algorithms carry.
using vector_bool_std = std_algorithms<std::vector<bool>>;

using dynamic_bitset_own = dynamic_bitset_members;

using bit_vector_std = std_algorithms<xstd::bit_vector>;
using bit_vector_bit = bit_algorithms;

template<class Column>
[[nodiscard]] auto one_true()
        -> typename Column::container
{
        auto c      = typename Column::container(size);
        c[set_true] = true;
        return c;
}

} // namespace

template<class Column>
auto bm_find(benchmark::State& state)
        -> void
{
        auto const c = one_true<Column>();
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::find(c));
        }
}

template<class Column>
auto bm_count(benchmark::State& state)
        -> void
{
        auto const c = one_true<Column>();
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::count(c));
        }
}

template<class Column>
auto bm_fill(benchmark::State& state)
        -> void
{
        auto c = typename Column::container(size);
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
        auto const src = typename Column::container(size);
        auto dst       = typename Column::container(size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::copy(src, dst));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_swap_ranges(benchmark::State& state)
        -> void
{
        auto c1 = typename Column::container(size);
        auto c2 = typename Column::container(size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::swap_ranges(c1, c2));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_rotate(benchmark::State& state)
        -> void
{
        auto c = typename Column::container(size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::rotate(c));
                benchmark::ClobberMemory();
        }
}

template<class Column>
auto bm_equal(benchmark::State& state)
        -> void
{
        auto const c1 = typename Column::container(size);
        auto const c2 = typename Column::container(size);
        for (auto _ : state) {
                benchmark::DoNotOptimize(Column::equal(c1, c2));
        }
}

BENCHMARK_TEMPLATE(bm_find, bytes_scalar);
BENCHMARK_TEMPLATE(bm_find, bytes_std);
BENCHMARK_TEMPLATE(bm_find, unpacked_std);
BENCHMARK_TEMPLATE(bm_find, vector_bool_std);
BENCHMARK_TEMPLATE(bm_find, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_find, bit_vector_std);
BENCHMARK_TEMPLATE(bm_find, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_count, bytes_scalar);
BENCHMARK_TEMPLATE(bm_count, bytes_std);
BENCHMARK_TEMPLATE(bm_count, unpacked_std);
BENCHMARK_TEMPLATE(bm_count, vector_bool_std);
BENCHMARK_TEMPLATE(bm_count, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_count, bit_vector_std);
BENCHMARK_TEMPLATE(bm_count, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_fill, bytes_scalar);
BENCHMARK_TEMPLATE(bm_fill, bytes_std);
BENCHMARK_TEMPLATE(bm_fill, unpacked_std);
BENCHMARK_TEMPLATE(bm_fill, vector_bool_std);
BENCHMARK_TEMPLATE(bm_fill, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_fill, bit_vector_std);
BENCHMARK_TEMPLATE(bm_fill, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_copy, bytes_scalar);
BENCHMARK_TEMPLATE(bm_copy, bytes_std);
BENCHMARK_TEMPLATE(bm_copy, unpacked_std);
BENCHMARK_TEMPLATE(bm_copy, vector_bool_std);
BENCHMARK_TEMPLATE(bm_copy, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_copy, bit_vector_std);
BENCHMARK_TEMPLATE(bm_copy, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_swap_ranges, bytes_scalar);
BENCHMARK_TEMPLATE(bm_swap_ranges, bytes_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, unpacked_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, vector_bool_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_swap_ranges, bit_vector_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_rotate, bytes_scalar);
BENCHMARK_TEMPLATE(bm_rotate, bytes_std);
BENCHMARK_TEMPLATE(bm_rotate, unpacked_std);
BENCHMARK_TEMPLATE(bm_rotate, vector_bool_std);
BENCHMARK_TEMPLATE(bm_rotate, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_rotate, bit_vector_std);
BENCHMARK_TEMPLATE(bm_rotate, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_equal, bytes_scalar);
BENCHMARK_TEMPLATE(bm_equal, bytes_std);
BENCHMARK_TEMPLATE(bm_equal, unpacked_std);
BENCHMARK_TEMPLATE(bm_equal, vector_bool_std);
BENCHMARK_TEMPLATE(bm_equal, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_equal, bit_vector_std);
BENCHMARK_TEMPLATE(bm_equal, bit_vector_bit);

BENCHMARK_MAIN();
