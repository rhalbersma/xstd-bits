//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// Hinnant's benchmark, every column but the byte-a-step baseline, which runs in a process of its own.

#include "hinnant.hpp"                             // bit_algorithms, bm_copy, bm_count, bm_equal, bm_fill, bm_find, bm_rotate, bm_swap_ranges, std_algorithms
#include <xstd/bits/bit_vector.hpp>                // bit_vector
#include <boost/container/vector.hpp>              // vector
#include <boost/dynamic_bitset/dynamic_bitset.hpp> // dynamic_bitset
#include <benchmark/benchmark.h>                   // BENCHMARK_TEMPLATE, BENCHMARK_MAIN
#include <cstddef>                                 // ptrdiff_t, size_t
#include <ranges>                                  // views::iota
#include <vector>                                  // vector

namespace {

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

// One byte a position through the standard algorithms, which the standard libraries and compilers vectorize.
using bytes_std = hinnant::std_algorithms<std::vector<unsigned char>>;

// Boost.Container does not specialize vector<bool>, so it stores one bool a byte.
using unpacked_std = hinnant::std_algorithms<boost::container::vector<bool>>;

// The standard library's packed vector<bool>, through whichever adaptations its algorithms carry.
using vector_bool_std = hinnant::std_algorithms<std::vector<bool>>;

using dynamic_bitset_own = dynamic_bitset_members;

using bit_vector_std = hinnant::std_algorithms<xstd::bit_vector>;
using bit_vector_bit = hinnant::bit_algorithms;

} // namespace

BENCHMARK_TEMPLATE(bm_find, bytes_std);
BENCHMARK_TEMPLATE(bm_find, unpacked_std);
BENCHMARK_TEMPLATE(bm_find, vector_bool_std);
BENCHMARK_TEMPLATE(bm_find, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_find, bit_vector_std);
BENCHMARK_TEMPLATE(bm_find, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_count, bytes_std);
BENCHMARK_TEMPLATE(bm_count, unpacked_std);
BENCHMARK_TEMPLATE(bm_count, vector_bool_std);
BENCHMARK_TEMPLATE(bm_count, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_count, bit_vector_std);
BENCHMARK_TEMPLATE(bm_count, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_fill, bytes_std);
BENCHMARK_TEMPLATE(bm_fill, unpacked_std);
BENCHMARK_TEMPLATE(bm_fill, vector_bool_std);
BENCHMARK_TEMPLATE(bm_fill, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_fill, bit_vector_std);
BENCHMARK_TEMPLATE(bm_fill, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_copy, bytes_std);
BENCHMARK_TEMPLATE(bm_copy, unpacked_std);
BENCHMARK_TEMPLATE(bm_copy, vector_bool_std);
BENCHMARK_TEMPLATE(bm_copy, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_copy, bit_vector_std);
BENCHMARK_TEMPLATE(bm_copy, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_swap_ranges, bytes_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, unpacked_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, vector_bool_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_swap_ranges, bit_vector_std);
BENCHMARK_TEMPLATE(bm_swap_ranges, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_rotate, bytes_std);
BENCHMARK_TEMPLATE(bm_rotate, unpacked_std);
BENCHMARK_TEMPLATE(bm_rotate, vector_bool_std);
BENCHMARK_TEMPLATE(bm_rotate, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_rotate, bit_vector_std);
BENCHMARK_TEMPLATE(bm_rotate, bit_vector_bit);

BENCHMARK_TEMPLATE(bm_equal, bytes_std);
BENCHMARK_TEMPLATE(bm_equal, unpacked_std);
BENCHMARK_TEMPLATE(bm_equal, vector_bool_std);
BENCHMARK_TEMPLATE(bm_equal, dynamic_bitset_own);
BENCHMARK_TEMPLATE(bm_equal, bit_vector_std);
BENCHMARK_TEMPLATE(bm_equal, bit_vector_bit);

BENCHMARK_MAIN();
