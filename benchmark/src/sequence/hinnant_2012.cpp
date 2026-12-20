//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// Hinnant's claims retested on x86-64-v2, his 2012 machine's level: bytes, packed bools and bit_vector.

#include "hinnant.hpp"              // bit_algorithms, bm_copy, bm_count, bm_equal, bm_fill, bm_find, bm_rotate, bm_swap_ranges, std_algorithms
#include <xstd/bits/bit_vector.hpp> // bit_vector
#include <benchmark/benchmark.h>    // BENCHMARK_TEMPLATE, BENCHMARK_MAIN
#include <vector>                   // vector

namespace {

// One byte a position, the non-specialized sequence Hinnant normalized to.
struct bytes_x86_64_v2 : hinnant::std_algorithms<std::vector<unsigned char>>
{};

// The standard library's packed vector<bool>, through whichever adaptations its algorithms carry.
struct vector_bool_x86_64_v2 : hinnant::std_algorithms<std::vector<bool>>
{};

// This library's packed bit_vector, through the standard algorithms.
struct bit_vector_std_x86_64_v2 : hinnant::std_algorithms<xstd::bit_vector>
{};

// This library's packed bit_vector, through its bit_ algorithms.
struct bit_vector_bit_x86_64_v2 : hinnant::bit_algorithms
{};

} // namespace

BENCHMARK_TEMPLATE(bm_find, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_find, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_find, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_find, bit_vector_bit_x86_64_v2);
BENCHMARK_TEMPLATE(bm_count, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_count, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_count, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_count, bit_vector_bit_x86_64_v2);
BENCHMARK_TEMPLATE(bm_fill, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_fill, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_fill, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_fill, bit_vector_bit_x86_64_v2);
BENCHMARK_TEMPLATE(bm_copy, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_copy, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_copy, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_copy, bit_vector_bit_x86_64_v2);
BENCHMARK_TEMPLATE(bm_swap_ranges, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_swap_ranges, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_swap_ranges, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_swap_ranges, bit_vector_bit_x86_64_v2);
BENCHMARK_TEMPLATE(bm_rotate, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_rotate, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_rotate, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_rotate, bit_vector_bit_x86_64_v2);
BENCHMARK_TEMPLATE(bm_equal, bytes_x86_64_v2);
BENCHMARK_TEMPLATE(bm_equal, vector_bool_x86_64_v2);
BENCHMARK_TEMPLATE(bm_equal, bit_vector_std_x86_64_v2);
BENCHMARK_TEMPLATE(bm_equal, bit_vector_bit_x86_64_v2);

BENCHMARK_MAIN();
