//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

// The bit_ algorithms of [alg.modifying.operations], each against its standard form and dynamic_bitset's member where it has one.

#include <xstd/bits/bit_algorithm/bit_copy.hpp>            // bit_copy, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_copy_backward.hpp>   // bit_copy_backward, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_copy_if.hpp>         // bit_copy_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_copy_n.hpp>          // bit_copy_n, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fill.hpp>            // bit_fill, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_fill_n.hpp>          // bit_fill_n, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_generate.hpp>        // bit_generate, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_generate_n.hpp>      // bit_generate_n, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_move.hpp>            // bit_move, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_move_backward.hpp>   // bit_move_backward, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_remove.hpp>          // bit_remove, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_remove_copy.hpp>     // bit_remove_copy, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_remove_copy_if.hpp>  // bit_remove_copy_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_remove_if.hpp>       // bit_remove_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_replace.hpp>         // bit_replace, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_replace_copy.hpp>    // bit_replace_copy, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_replace_copy_if.hpp> // bit_replace_copy_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_replace_if.hpp>      // bit_replace_if, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_reverse.hpp>         // bit_reverse, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_reverse_copy.hpp>    // bit_reverse_copy, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_rotate.hpp>          // bit_rotate, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_rotate_copy.hpp>     // bit_rotate_copy, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_sample.hpp>          // bit_sample, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_shift_left.hpp>      // bit_shift_left
#include <xstd/bits/bit_algorithm/bit_shift_right.hpp>     // bit_shift_right
#include <xstd/bits/bit_algorithm/bit_shuffle.hpp>         // bit_shuffle, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_swap_ranges.hpp>     // bit_swap_ranges, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_transform.hpp>       // bit_transform, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_unique.hpp>          // bit_unique, spelled by XSTD_SWEEP_FORMS
#include <xstd/bits/bit_algorithm/bit_unique_copy.hpp>     // bit_unique_copy, spelled by XSTD_SWEEP_FORMS
#include "sweep.hpp"                                       // compare, dynamic, input, XSTD_SWEEP_FORMS
#include <benchmark/benchmark.h>                           // Initialize, RunSpecifiedBenchmarks, Shutdown
#include <algorithm>                                       // the standard forms
#include <cstddef>                                         // size_t
#include <cstdint>                                         // uint64_t
#include <functional>                                      // bit_and, identity, logical_not
#include <random>                                          // mt19937_64
#include <utility>                                         // forward

namespace {

// One generator across the runs, its own cost the same in each column.
[[nodiscard]] auto generator()
        -> std::mt19937_64&
{
        static auto engine = std::mt19937_64{};
        return engine;
}

// Marsaglia's 64-bit xorshift, one bool a step.
struct xorshift
{
        std::uint64_t state = 88172645463325252U;

        [[nodiscard]] auto operator()() noexcept
                -> bool
        {
                state ^= state << 13U;
                state ^= state >> 7U;
                state ^= state << 17U;
                return (state & 1U) != 0U;
        }
};

XSTD_SWEEP_FORMS(copy);
XSTD_SWEEP_FORMS(copy_n);
XSTD_SWEEP_FORMS(copy_if);
XSTD_SWEEP_FORMS(copy_backward);
XSTD_SWEEP_FORMS(move);
XSTD_SWEEP_FORMS(move_backward);
XSTD_SWEEP_FORMS(swap_ranges);
XSTD_SWEEP_FORMS(transform);
XSTD_SWEEP_FORMS(replace);
XSTD_SWEEP_FORMS(replace_if);
XSTD_SWEEP_FORMS(replace_copy);
XSTD_SWEEP_FORMS(replace_copy_if);
XSTD_SWEEP_FORMS(fill);
XSTD_SWEEP_FORMS(fill_n);
XSTD_SWEEP_FORMS(generate);
XSTD_SWEEP_FORMS(generate_n);
XSTD_SWEEP_FORMS(remove);
XSTD_SWEEP_FORMS(remove_if);
XSTD_SWEEP_FORMS(remove_copy);
XSTD_SWEEP_FORMS(remove_copy_if);
XSTD_SWEEP_FORMS(unique);
XSTD_SWEEP_FORMS(unique_copy);
XSTD_SWEEP_FORMS(reverse);
XSTD_SWEEP_FORMS(reverse_copy);
XSTD_SWEEP_FORMS(rotate);
XSTD_SWEEP_FORMS(rotate_copy);

// The classic form, which every standard library has.
struct shift_left_forms
{
        static constexpr auto standard = [](auto first, auto last, auto n) { return std::shift_left(first, last, n); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_shift_left(std::forward<decltype(x)>(x)...); };
};

// The classic form, which every standard library has.
struct shift_right_forms
{
        static constexpr auto standard = [](auto first, auto last, auto n) { return std::shift_right(first, last, n); };
        static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_shift_right(std::forward<decltype(x)>(x)...); };
};

XSTD_SWEEP_FORMS(sample);
XSTD_SWEEP_FORMS(shuffle);

auto register_all()
        -> void
{
        using namespace sweep;
        compare<copy_forms>("copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target()); });
        dynamic("copy", scrambled{}, input::kept, [](auto& s) { return &(s.b = s.a); });
        compare<copy_n_forms>("copy_n", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.n, s.target()); });
        dynamic("copy_n", scrambled{}, input::kept, [](auto& s) { return &(s.b = s.a); });
        compare<copy_if_forms>("copy_if", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), std::identity{}); });
        compare<copy_backward_forms>("copy_backward", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target() + s.n); });
        compare<move_forms>("move", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target()); });
        compare<move_backward_forms>("move_backward", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target() + s.n); });
        compare<swap_ranges_forms>("swap_ranges", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2()); });
        compare<transform_forms>("transform", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.first2(), s.last2(), s.target(), std::bit_and<>{}); });
        dynamic("transform", scrambled{}, input::kept, [](auto& s) { return &(s.b &= s.a); });
        compare<replace_forms>("replace", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true, false); });
        compare<replace_if_forms>("replace_if", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::identity{}, false); });
        compare<replace_copy_forms>("replace_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), true, false); });
        compare<replace_copy_if_forms>("replace_copy_if", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), std::identity{}, false); });
        compare<fill_forms>("fill", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), true); });
        dynamic("fill", scrambled{}, input::kept, [](auto& s) { return &(s.a.set()); });
        compare<fill_n_forms>("fill_n", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.n, true); });
        dynamic("fill_n", scrambled{}, input::kept, [](auto& s) { return &(s.a.set()); });
        // Random bools, and a counter that costs next to nothing and so times the writing alone.
        compare<generate_forms>("generate", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), xorshift{}); });
        compare<generate_n_forms>("generate_n", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.n, xorshift{}); });
        compare<generate_forms>("generate_counter", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), [x = 0U]() mutable -> bool { return (++x % 3U) == 0U; }); });
        compare<remove_forms>("remove", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), false); });
        compare<remove_if_forms>("remove_if", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), std::logical_not<>{}); });
        compare<remove_copy_forms>("remove_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), false); });
        compare<remove_copy_if_forms>("remove_copy_if", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), std::logical_not<>{}); });
        compare<unique_forms>("unique", scrambled{}, input::restored, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<unique_copy_forms>("unique_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target()); });
        compare<reverse_forms>("reverse", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last()); });
        compare<reverse_copy_forms>("reverse_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target()); });
        compare<rotate_forms>("rotate", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.first() + (s.n / 3) + 5, s.last()); });
        compare<rotate_copy_forms>("rotate_copy", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.first() + (s.n / 3) + 5, s.last(), s.target()); });
        compare<shift_left_forms>("shift_left", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), (s.n / 3) + 5); });
        dynamic("shift_left", scrambled{}, input::kept, [](auto& s) { return &(s.a >>= static_cast<std::size_t>((s.n / 3) + 5)); });
        compare<shift_right_forms>("shift_right", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), (s.n / 3) + 5); });
        dynamic("shift_right", scrambled{}, input::kept, [](auto& s) { return &(s.a <<= static_cast<std::size_t>((s.n / 3) + 5)); });
        compare<sample_forms>("sample", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), s.target(), s.n / 4, generator()); });
        compare<shuffle_forms>("shuffle", scrambled{}, input::kept, [](auto alg, auto& s) -> decltype(auto) { return alg(s.first(), s.last(), generator()); });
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
