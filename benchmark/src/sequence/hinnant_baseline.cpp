//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// Hinnant's baseline: the standard algorithms over vector<unsigned char>, built for plain x86-64.

#include "hinnant.hpp"           // bm_copy, bm_count, bm_equal, bm_fill, bm_find, bm_rotate, bm_swap_ranges, std_algorithms
#include <benchmark/benchmark.h> // BENCHMARK_TEMPLATE, BENCHMARK_MAIN
#include <vector>                // vector

namespace {

// One byte a position, the non-specialized sequence Hinnant normalized to.
struct bytes_x86_64 : hinnant::std_algorithms<std::vector<unsigned char>>
{};

} // namespace

BENCHMARK_TEMPLATE(bm_find, bytes_x86_64);
BENCHMARK_TEMPLATE(bm_count, bytes_x86_64);
BENCHMARK_TEMPLATE(bm_fill, bytes_x86_64);
BENCHMARK_TEMPLATE(bm_copy, bytes_x86_64);
BENCHMARK_TEMPLATE(bm_swap_ranges, bytes_x86_64);
BENCHMARK_TEMPLATE(bm_rotate, bytes_x86_64);
BENCHMARK_TEMPLATE(bm_equal, bytes_x86_64);

BENCHMARK_MAIN();
