#ifndef XSTD_BITS_BENCHMARK_SEQUENCE_SWEEP_HPP
#define XSTD_BITS_BENCHMARK_SEQUENCE_SWEEP_HPP

//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <xstd/bits/bit_array.hpp>  // bit_array
#include <xstd/bits/bit_vector.hpp> // bit_vector
#include <boost/dynamic_bitset.hpp> // dynamic_bitset
#include <benchmark/benchmark.h>    // ClobberMemory, DoNotOptimize, RegisterBenchmark, State
#include <array>                    // array
#include <cstddef>                  // ptrdiff_t, size_t
#include <cstdint>                  // uint64_t
#include <ranges>                   // iota
#include <string>                   // string
#include <tuple>                    // tuple_size, tuple_size_v
#include <type_traits>              // is_void_v, remove_pointer_t
#include <utility>                  // declval, forward
#include <vector>                   // vector

// One harness for every bit_ algorithm, against the standard one over each container and dynamic_bitset's own member.
namespace sweep {

// Which positions are set, by position and width; each algorithm names the pattern it works hardest on.
struct zeros
{
        [[nodiscard]] static constexpr auto operator()(std::size_t, std::size_t) noexcept -> bool
        {
                return false;
        }
};

struct ones
{
        [[nodiscard]] static constexpr auto operator()(std::size_t, std::size_t) noexcept -> bool
        {
                return true;
        }
};

struct last_one
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                return i + 1UZ == n;
        }
};

struct first_one
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t) noexcept -> bool
        {
                return i == 0UZ;
        }
};

struct all_but_last
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                return i + 1UZ != n;
        }
};

struct alternating
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t) noexcept -> bool
        {
                return i % 2UZ != 0UZ;
        }
};

struct upper_half
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                return n / 2UZ <= i;
        }
};

struct lower_half
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                return i < n / 2UZ;
        }
};

// Two sorted halves, the input of a merge.
struct sorted_halves
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                auto const half = n / 2UZ;
                return i < half ? half / 3UZ < i : half + (half / 3UZ) < i;
        }
};

// The arrangement whose successor moves every bit, a zero, the ones, then the zeros; its mirror for the predecessor.
struct before_carry
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                return 0UZ < i and i <= n / 2UZ;
        }
};

struct before_borrow
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t n) noexcept -> bool
        {
                return i == 0UZ or n / 2UZ < i;
        }
};

// Splitmix's bits, half of them set and none predictable.
struct scrambled
{
        [[nodiscard]] static constexpr auto operator()(std::size_t i, std::size_t) noexcept
                -> bool
        {
                auto z = (static_cast<std::uint64_t>(i) + 1U) * 0x9E37'79B9'7F4A'7C15U;
                z      = (z ^ (z >> 30U)) * 0xBF58'476D'1CE4'E5B9U;
                z      = (z ^ (z >> 27U)) * 0x94D0'49BB'1331'11EBU;
                return ((z ^ (z >> 31U)) & 1U) != 0U;
        }
};

// A container of n zeros, or an array, whose type has the width.
template<class C>
[[nodiscard]] auto zeroed(std::size_t n)
        -> C
{
        if constexpr (requires { std::tuple_size<C>::value; }) {
                return C{};
        } else {
                return C(n);
        }
}

template<class C, class Pattern>
[[nodiscard]] auto patterned(std::size_t off, std::size_t n, Pattern pattern)
        -> C
{
        auto c = zeroed<C>(off + n);
        for (auto const i : std::views::iota(0UZ, n)) {
                c[off + i] = pattern(i, n);
        }
        return c;
}

// The width of an array as a constant, and of anything else as a number.
template<class C>
struct extent
{
        using type = std::ptrdiff_t;
};

template<class C>
        requires requires { std::tuple_size<C>::value; }
struct extent<C>
{
        struct type
        {
                [[nodiscard]] constexpr explicit(false) type(std::ptrdiff_t) noexcept {}

                [[nodiscard]] constexpr explicit(false) operator std::ptrdiff_t() const noexcept
                {
                        return static_cast<std::ptrdiff_t>(std::tuple_size_v<C>);
                }
        };
};

template<class C>
using extent_t = extent<C>::type;

// What an algorithm works on: an input, an equal second one, and somewhere to write, each from the same offset.
template<class C>
struct subject
{
        C seed;
        C a;
        C b;
        C out;
        C out2;
        std::ptrdiff_t off;
        extent_t<C> n;

        template<class Pattern>
        subject(std::size_t offset, std::size_t width, Pattern pattern)
                : seed(patterned<C>(offset, width, pattern))
                , a(seed)
                , b(seed)
                , out(zeroed<C>(offset + (2UZ * width)))
                , out2(zeroed<C>(offset + (2UZ * width)))
                , off(static_cast<std::ptrdiff_t>(offset))
                , n(static_cast<std::ptrdiff_t>(width))
        {}

        // An array's positions are constants, as they are to its users: the whole of it, from its beginning.
        [[nodiscard]] auto from_offset(C& c) const
        {
                if constexpr (requires { std::tuple_size<C>::value; }) {
                        return c.begin();
                } else {
                        return c.begin() + off;
                }
        }

        [[nodiscard]] auto first()
        {
                return from_offset(a);
        }

        [[nodiscard]] auto last()
        {
                return a.end();
        }

        [[nodiscard]] auto first2()
        {
                return from_offset(b);
        }

        [[nodiscard]] auto last2()
        {
                return b.end();
        }

        [[nodiscard]] auto target()
        {
                return from_offset(out);
        }

        [[nodiscard]] auto target2()
        {
                return from_offset(out2);
        }

        [[nodiscard]] auto middle()
        {
                return first() + (n / 2);
        }

        // A pattern that occurs at the very end, unless the haystack's own bits put it earlier.
        [[nodiscard]] auto needle()
        {
                return last2() - (n < 148 ? n / 4 : 37);
        }
};

// Whether the input is put back before each run: a sort would otherwise meet a sorted input from the second run on.
enum class input : unsigned char
{
        kept,
        restored,
};

// Keeps a result as numbers: an iterator of two words stored whole and read back stalls, which only one form would pay.
template<class C, class Result>
auto keep(subject<C>& s, Result const& result)
        -> void
{
        if constexpr (requires { result - s.first(); }) {
                benchmark::DoNotOptimize(static_cast<std::ptrdiff_t>(result - s.first()));
        } else if constexpr (requires { result.value; }) {
                keep(s, result.value);
        } else if constexpr (requires { result.has_value(); }) {
                // Two parts: an optional written in pieces and read back whole stalls for longer than a short fold takes.
                keep(s, result.has_value());
                keep(s, result.value_or({}));
        } else if constexpr (requires { result.in1; result.in2; }) {
                keep(s, result.in1);
        } else if constexpr (requires { result.in; }) {
                keep(s, result.in);
        } else if constexpr (requires { result.begin(); result.end(); }) {
                keep(s, result.begin());
                keep(s, result.end());
        } else {
                auto value = result;
                benchmark::DoNotOptimize(value);
        }
}

template<class C, class Pattern, class Body>
auto time(benchmark::State& state, Pattern pattern, input policy, Body body)
        -> void
{
        auto s = subject<C>(static_cast<std::size_t>(state.range(1)), static_cast<std::size_t>(state.range(0)), pattern);
        for (auto _ : state) {
                if (policy == input::restored) {
                        s.a = s.seed;
                }
                if constexpr (std::is_void_v<decltype(body(s))>) {
                        body(s);
                } else {
                        keep(s, body(s));
                }
                benchmark::ClobberMemory();
        }
}

// What registering a benchmark returns, whose name differs between versions of the library.
using registered_benchmark = std::remove_pointer_t<decltype(benchmark::RegisterBenchmark(std::string(), std::declval<void (*)(benchmark::State&)>()))>;

// Widths of one block, a short run and Hinnant's 100,000, each from a block boundary and from three past one.
inline auto shapes(registered_benchmark* b)
        -> void
{
        b->ArgsProduct({{64, 1'000, 100'000}, {0, 3}});
}

// dynamic_bitset's members take the whole container, so they run from a block boundary only.
inline auto whole_shapes(registered_benchmark* b)
        -> void
{
        b->ArgsProduct({{64, 1'000, 100'000}, {0}});
}

template<class C, class Pattern, class Body>
auto add(std::string const& name, char const* column, Pattern pattern, input policy, Body body)
        -> registered_benchmark*
{
        return benchmark::RegisterBenchmark(name + "/" + column, [=](benchmark::State& state) -> void { time<C>(state, pattern, policy, body); });
}

// The standard algorithm over bytes, vector<bool> and bit_vector, and the bit_ one over bit_vector.
template<class Forms, class Pattern, class Body>
auto compare(std::string const& name, Pattern pattern, input policy, Body body, void (*widths)(registered_benchmark*) = shapes)
        -> void
{
        auto const standard = [=](auto& s) -> decltype(auto) { return body(Forms::standard, s); };
        auto const bitwise  = [=](auto& s) -> decltype(auto) { return body(Forms::bitwise, s); };
        add<std::vector<unsigned char>>(name, "bytes", pattern, policy, standard)->Apply(widths);
        add<std::vector<bool>>(name, "vector_bool", pattern, policy, standard)->Apply(widths);
        if constexpr (not requires { Forms::takes_proxies; }) {
                add<xstd::bit_vector>(name, "bit_vector_std", pattern, policy, standard)->Apply(widths);
        }
        add<xstd::bit_vector>(name, "bit_vector_bit", pattern, policy, bitwise)->Apply(widths);
        // An algorithm that writes past its input's width has no array to write to.
        if constexpr (not requires { Forms::outgrows_input; }) {
                add<std::array<unsigned char, 64>>(name + "_fixed", "bytes", pattern, policy, standard)->Args({64, 0});
                add<xstd::bit_array<64>>(name + "_fixed", "bit_vector_bit", pattern, policy, bitwise)->Args({64, 0});
                add<std::array<unsigned char, 128>>(name + "_fixed", "bytes", pattern, policy, standard)->Args({128, 0});
                add<xstd::bit_array<128>>(name + "_fixed", "bit_vector_bit", pattern, policy, bitwise)->Args({128, 0});
        }
}

// The member of dynamic_bitset that does the same.
template<class Pattern, class Body>
auto dynamic(std::string const& name, Pattern pattern, input policy, Body body)
        -> void
{
        add<boost::dynamic_bitset<>>(name, "dynamic_bitset", pattern, policy, body)->Apply(whole_shapes);
}

} // namespace sweep

// The two spellings of one algorithm as objects, since neither overload set can be passed on its own.
#define XSTD_SWEEP_FORMS(name) \
        struct name##_forms \
        { \
                static constexpr auto standard = [](auto&&... x) -> decltype(auto) { return std::ranges::name(std::forward<decltype(x)>(x)...); }; \
                static constexpr auto bitwise  = [](auto&&... x) -> decltype(auto) { return xstd::ranges::bit_##name(std::forward<decltype(x)>(x)...); }; \
        }

#endif // XSTD_BITS_BENCHMARK_SEQUENCE_SWEEP_HPP
