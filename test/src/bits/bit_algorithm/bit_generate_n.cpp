//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/algorithm/sequences.hpp>               // bools_of, in_pattern, offsets, striped_vector
#include <xstd/bits/bit_algorithm/bit_generate_n.hpp> // bit_generate_n
#include <xstd/bits/bit_array.hpp>                    // bit_array
#include <xstd/bits/bit_vector.hpp>                   // basic_bit_vector, bit_vector
#include <boost/test/unit_test.hpp>                   // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL
#include <algorithm>                                  // generate_n
#include <array>                                      // array
#include <cstddef>                                    // ptrdiff_t, size_t
#include <cstdint>                                    // uint64_t, uint8_t
#include <iterator>                                   // iter_difference_t
#include <ranges>                                     // iterator_t
#include <tuple>                                      // apply, tuple
#include <vector>                                     // vector

BOOST_AUTO_TEST_SUITE(BitGenerateN)

namespace {

template<class I>
concept generate_n_from = requires (I i) { xstd::ranges::bit_generate_n(i, std::iter_difference_t<I>(), [] -> bool { return true; }); xstd::bit_generate_n(i, std::iter_difference_t<I>(), [] -> bool { return true; }); };

// Generators spelled as a caller would: constant, patterned, and one answering an int.
constexpr auto argument_sets = std::tuple(std::tuple([] -> bool { return false; }), std::tuple([] -> bool { return true; }), std::tuple([i = 0UZ] mutable -> bool { return test::algorithm::in_pattern(i++); }), std::tuple([n = 0] mutable -> int { return n++ % 3; }));

// The counts written: none, one, short of a block, across one, and two blocks and more.
constexpr auto counts = std::array{0, 1, 7, 9, 63, 65, 130};

// The algorithm and std::ranges::generate_n over n positions at an offset into a striped sequence over Block.
template<class Block, class... Args>
[[nodiscard]] auto agrees(std::size_t offset, std::ptrdiff_t n, Args... args)
        -> bool
{
        auto v          = test::algorithm::striped_vector<Block>(offset + static_cast<std::size_t>(n) + 5UZ);
        auto model      = test::algorithm::bools_of(v);
        auto classic    = v;
        auto const d    = static_cast<std::ptrdiff_t>(offset);
        auto const want = std::ranges::generate_n(model.begin() + d, n, args...);
        auto const got  = xstd::ranges::bit_generate_n(v.begin() + d, n, args...);
        auto const end  = xstd::bit_generate_n(classic.begin() + d, n, args...);
        return got - v.begin() == want - model.begin() and end - classic.begin() == want - model.begin() and test::algorithm::bools_of(v) == model and classic == v;
}

} // namespace

// Every count at every offset into either block width, under every argument set.
BOOST_AUTO_TEST_CASE(AgreesWithRangesGenerateNAtEveryOffset)
{
        auto wrong = 0;
        for (auto const offset : test::algorithm::offsets) {
                for (auto const n : counts) {
                        std::apply([&](auto const&... sets) -> void {
                                ((wrong += static_cast<int>(not std::apply([&](auto... args) -> bool { return agrees<std::uint8_t>(offset, n, args...) and agrees<std::uint64_t>(offset, n, args...); }, sets))), ...);
                        },
                                   argument_sets);
                }
        }
        BOOST_CHECK_EQUAL(wrong, 0);
}

// A negative count writes nothing and answers first, as std::generate_n does.
BOOST_AUTO_TEST_CASE(ANegativeCountWritesNothing)
{
        auto v       = test::algorithm::striped_vector<std::uint8_t>(20UZ);
        auto const w = v;
        BOOST_CHECK(xstd::ranges::bit_generate_n(v.begin() + 3, -2, [] -> bool { return true; }) == v.begin() + 3);
        BOOST_CHECK(xstd::bit_generate_n(v.begin() + 3, -2, [] -> bool { return true; }) == v.begin() + 3);
        BOOST_CHECK(v == w);
}

// In a constant expression, from a mutable iterator of ours alone.
BOOST_AUTO_TEST_CASE(GeneratesFromOurMutableIteratorsAlone)
{
        static_assert([] -> bool {
                auto a          = xstd::bit_array<70>();
                auto model      = test::algorithm::bools_of(a);
                auto const want = std::ranges::generate_n(model.begin() + 3, 60, [] -> bool { return true; });
                auto const got  = xstd::ranges::bit_generate_n(a.begin() + 3, 60, [] -> bool { return true; });
                return got - a.begin() == want - model.begin() and test::algorithm::bools_of(a) == model;
        }());
        static_assert(generate_n_from<std::ranges::iterator_t<xstd::bit_array<8>>> and not generate_n_from<std::ranges::iterator_t<xstd::bit_array<8> const>>);
        static_assert(not generate_n_from<std::vector<bool>::iterator>);
        BOOST_CHECK(true); // silence Boost.Test's "test case did not check any assertions"
}

BOOST_AUTO_TEST_SUITE_END()
