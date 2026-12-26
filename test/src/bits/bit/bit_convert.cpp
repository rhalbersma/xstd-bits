//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/endian.hpp>                               // IWYU pragma: keep; TEST_BYTES_ARE_POSITIONS, bytes_are_positions
#include <test/for_each_type.hpp>                        // for_each_type
#include <test/whole_blocks.hpp>                         // block_bits, whole_blocks
#include <xstd/bits/bit/bit_convert.hpp>                 // bit_convert
#include <xstd/bits/bit_algorithm/bit_count.hpp>         // bit_count
#include <xstd/bits/bit_array.hpp>                       // basic_bit_array, bit_array
#include <xstd/bits/bit_concepts/bit_convertible_to.hpp> // bit_convertible_to
#include <xstd/bits/bit_inplace_vector.hpp>              // basic_bit_inplace_vector, bit_inplace_vector
#include <xstd/bits/bit_ranges/from_blocks.hpp>          // from_blocks
#include <xstd/bits/bit_set/bit_fixed_set.hpp>           // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_inplace_set.hpp>         // basic_bit_inplace_set, bit_inplace_set
#include <xstd/bits/bit_set/bit_set.hpp>                 // basic_bit_set, bit_set
#include <xstd/bits/bit_set/bit_set_view.hpp>            // bit_set_view
#include <xstd/bits/bit_span/bit_span.hpp>               // bit_span
#include <xstd/bits/bit_span/bit_subspan.hpp>            // bit_subspan
#include <xstd/bits/bit_vector.hpp>                      // basic_bit_vector, bit_vector
#include <xstd/bits/detail/bit_convertible.hpp>          // adopts_from, bit_source, fixed_target, fixed_width, same_block_owners
#include <xstd/bits/detail/bit_width.hpp>                // bit_width_v
#include <xstd/bits/detail/ownership.hpp>                // owner, view
#include <xstd/bits/ext/boost/bit_small_set.hpp>         // basic_bit_small_set, bit_small_set
#include <xstd/bits/ext/boost/bit_small_vector.hpp>      // basic_bit_small_vector, bit_small_vector
#include <xstd/ints/cstdint/bit_int.hpp>                 // bit_uint
#include <xstd/ints/cstdint/int128.hpp>                  // uint128
#include <xstd/ints/memory.hpp>                          // align_up
#include <boost/test/unit_test.hpp>                      // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_CHECK_THROW
#include <array>                                         // array
#include <bit>                                           // bit_cast
#include <bitset>                                        // bitset
#include <concepts>                                      // constructible_from, same_as
#include <cstddef>                                       // size_t
#include <cstdint>                                       // uint8_t, uint16_t, uint32_t, uint64_t
#include <limits>                                        // numeric_limits
#include <new>                                           // bad_alloc
#include <ranges>                                        // filter, iota, to, transform
#include <span>                                          // dynamic_extent
#include <stdexcept>                                     // overflow_error
#include <tuple>                                         // tuple
#include <utility>                                       // as_const, declval, move
#include <vector>                                        // vector

BOOST_AUTO_TEST_SUITE(BitConvert)

namespace {

template<class T>
concept is_set = requires { typename T::key_type; };

// A built-in array of blocks, named once so the storage under test is spelled where the check can be told why.
using four_blocks = std::uint64_t[4]; // NOLINT(modernize-avoid-c-arrays): the storage under test

// The positions a reading holds: a set's keys, and a sequence's true indices.
template<class T>
[[nodiscard]] constexpr auto positions(T const& x)
        -> std::vector<std::size_t>
{
        if constexpr (is_set<T>) {
                return {x.begin(), x.end()};
        } else {
                return std::views::iota(0UZ, x.size()) | std::views::filter([&](std::size_t i) -> bool { return x[i]; }) | std::ranges::to<std::vector>();
        }
}

// A set built from its keys, a sequence at its width with those positions true.
template<class T>
[[nodiscard]] constexpr auto make(std::size_t width, std::vector<std::size_t> const& keys)
        -> T
{
        if constexpr (is_set<T>) {
                return T(keys.begin(), keys.end());
        } else {
                auto x = [&] -> T {
                        if constexpr (std::constructible_from<T, std::size_t>) {
                                return T(width);
                        } else {
                                return T();
                        }
                }();
                for (auto const k : keys) {
                        x[k] = true;
                }
                return x;
        }
}

// The width a source of 100 positions has: a run-time set's whole blocks, and the 100 itself for everything else.
template<class From>
[[nodiscard]] consteval auto width_of_100()
        -> std::size_t
{
        constexpr auto grows = [] -> bool {
                if constexpr (is_set<From>) {
                        return not From::has_static_width;
                } else {
                        return false;
                }
        }();
        if constexpr (grows) {
                return xstd::align_up(100UZ, static_cast<std::size_t>(std::numeric_limits<typename From::block_container_type::value_type>::digits));
        } else {
                return 100UZ;
        }
}

template<class Block>
using sources_of = std::tuple<
        xstd::basic_bit_fixed_set<std::size_t, Block, 100>,
        xstd::basic_bit_array<Block, 100>,
        xstd::basic_bit_set<std::size_t, std::vector<Block>>,
        xstd::basic_bit_vector<std::vector<Block>>,
        xstd::basic_bit_inplace_set<std::size_t, Block, 128>,
        xstd::basic_bit_inplace_vector<Block, 128>,
        xstd::basic_bit_small_set<std::size_t, Block, 128>,
        xstd::basic_bit_small_vector<Block, 128>>;

using sources = decltype(std::tuple_cat(
        sources_of<std::uint8_t>(), sources_of<std::uint16_t>(), sources_of<std::uint32_t>(), sources_of<std::uint64_t>()
));

template<class Block>
using targets_of = std::tuple<
        xstd::basic_bit_set<std::size_t, std::vector<Block>>,
        xstd::basic_bit_vector<std::vector<Block>>,
        xstd::basic_bit_inplace_set<std::size_t, Block, 128>,
        xstd::basic_bit_inplace_vector<Block, 128>,
        xstd::basic_bit_small_set<std::size_t, Block, 128>,
        xstd::basic_bit_small_vector<Block, 128>>;

using targets = decltype(std::tuple_cat(targets_of<std::uint8_t>(), targets_of<std::uint64_t>()));

// A set of one fixed width into the sequence of it and back, the sequence holding the set's keys as its true positions.
template<class Set, class Sequence>
[[nodiscard]] constexpr auto crosses_both_ways()
        -> bool
{
        constexpr auto last = xstd::bits::detail::bit_width_v<Set> - 1UZ;
        auto const set      = Set{0, 7, last};
        auto const sequence = xstd::bit_convert<Sequence>(set);
        return sequence[0] and sequence[7] and sequence[last] and xstd::ranges::bit_count(sequence, true) == 3UZ and xstd::bit_convert<Set>(sequence) == set;
}

} // namespace

// Ours are owners or views, a window among the views, and nothing else is either.
BOOST_AUTO_TEST_CASE(OwnersAndViewsAreOursAndApart)
{
        using xstd::bits::detail::owner;
        using xstd::bits::detail::view;
        using window = xstd::bit_subspan<std::array<std::uint64_t, 2>, std::dynamic_extent, 100>;
        static_assert(owner<xstd::bit_vector> and owner<xstd::bit_set const> and owner<xstd::bit_array<64>> and owner<xstd::bit_small_set<256>>);
        static_assert(not view<xstd::bit_vector> and not view<xstd::bit_set const> and not view<xstd::bit_array<64>>);
        static_assert(view<xstd::bit_set_view<std::uint64_t>> and view<xstd::bit_span<std::array<std::uint8_t, 3>>> and view<window> and view<window const>);
        static_assert(not owner<xstd::bit_set_view<std::uint64_t>> and not owner<xstd::bit_span<std::array<std::uint8_t, 3>>> and not owner<window>);
        static_assert(not owner<std::bitset<64>> and not view<std::bitset<64>> and not owner<std::uint64_t> and not view<four_blocks>);
        static_assert(not owner<xstd::bit_vector&> and not view<xstd::bit_set_view<std::uint64_t>&>);
        BOOST_CHECK(true);
}

// A whole view has its storage's width and a window has none fixed, so a window is neither a fixed source nor target.
BOOST_AUTO_TEST_CASE(AWindowHasNoFixedWidth)
{
        using xstd::bits::detail::bit_width_v;
        using xstd::bits::detail::fixed_target;
        using xstd::bits::detail::fixed_width;
        using window = xstd::bit_subspan<std::array<std::uint64_t, 2>, std::dynamic_extent, 100>;
        static_assert(bit_width_v<xstd::bit_span<std::array<std::uint8_t, 3>>> == 24UZ and bit_width_v<xstd::bit_set_view<std::uint64_t>> == 64UZ);
        static_assert(bit_width_v<window> == std::dynamic_extent and bit_width_v<window const> == std::dynamic_extent);
        static_assert(not fixed_width<window> and not fixed_target<window> and not fixed_target<xstd::bit_span<std::array<std::uint8_t, 3>>>);
        static_assert(fixed_width<xstd::bit_span<std::array<std::uint8_t, 3>>> and fixed_target<xstd::bit_array<24>> and fixed_target<std::bitset<24>> == test::bytes_are_positions);
        BOOST_CHECK(true);
}

// An owner is read through its storage, whatever its width, and any other fixed width through its bytes.
BOOST_AUTO_TEST_CASE(AnOwnerIsReadThroughItsStorageAndAFixedWidthElseThroughItsBytes)
{
        using xstd::bits::detail::bit_source;
        static_assert(not std::same_as<decltype(bit_source<xstd::bit_array<64>>::blocks(std::declval<xstd::bit_array<64> const&>())), std::array<unsigned char, 8>>);
        static_assert(not std::same_as<decltype(bit_source<xstd::bit_fixed_set<64> const>::blocks(std::declval<xstd::bit_fixed_set<64> const&>())), std::array<unsigned char, 8>>);
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert(std::same_as<decltype(bit_source<std::bitset<64>>::blocks(std::declval<std::bitset<64> const&>())), std::array<unsigned char, 8>>);
#endif
        static_assert(std::same_as<decltype(bit_source<xstd::bit_set_view<std::uint64_t>>::blocks(std::declval<xstd::bit_set_view<std::uint64_t> const&>())), std::array<unsigned char, 8>>);
        static_assert(std::same_as<decltype(bit_source<xstd::bit_span<std::array<std::uint8_t, 3>>>::blocks(std::declval<xstd::bit_span<std::array<std::uint8_t, 3>> const&>())), std::array<unsigned char, 3>>);
        BOOST_CHECK(true);
}

// Equal fixed widths cross whole, between any two readings and to and from the blocks and a std::bitset.
BOOST_AUTO_TEST_CASE(EqualFixedWidthsCrossWhole)
{
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert([] -> bool {
                auto const set    = xstd::bit_fixed_set<64>{0, 5, 63};
                auto const block  = xstd::bit_convert<std::uint64_t>(set);
                auto const seq    = xstd::bit_convert<xstd::bit_array<64>>(set);
                auto const legacy = xstd::bit_convert<std::bitset<64>>(seq);
                return block == ((1ULL << 63U) | (1ULL << 5U) | 1ULL) and seq[5] and legacy.test(63) and legacy.count() == 3 and xstd::bit_convert<xstd::bit_fixed_set<64>>(legacy) == set;
        }());

        // A width that is no whole number of blocks round-trips through a std::bitset of the same width.
        auto const narrow = xstd::bit_array<20>(xstd::from_blocks, std::array<std::uint8_t, 3>{0x01, 0x00, 0x08});
        auto const legacy = xstd::bit_convert<std::bitset<20>>(narrow);
        BOOST_CHECK(legacy.test(0) and legacy.test(19));
        BOOST_CHECK(xstd::bit_convert<xstd::bit_array<20>>(legacy) == narrow);

        // Width zero has no bytes to copy, and still converts.
        BOOST_CHECK(xstd::bit_convert<std::bitset<0>>(xstd::bit_array<0>()).none());
#endif

        // A view is read from as the blocks it spans.
        auto board = std::uint64_t{0b1010};
        BOOST_CHECK_EQUAL(xstd::bit_convert<std::uint64_t>(xstd::bit_set_view(board)), board);
}

// Two owners over one block cross block for block, at a width short of its last block too; other blocks go by bytes.
BOOST_AUTO_TEST_CASE(OwnersOverOneBlockCrossBlockForBlock)
{
        using wide_set    = xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 100>;
        using wide_array  = xstd::basic_bit_array<std::uint64_t, 100>;
        using split_array = xstd::basic_bit_array<std::uint32_t, 100>;
        using byte_set    = xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 20>;
        using byte_array  = xstd::basic_bit_array<std::uint8_t, 20>;
        static_assert(xstd::bits::detail::same_block_owners<wide_array, wide_set> and xstd::bits::detail::same_block_owners<byte_set, byte_array>);
        static_assert(not xstd::bits::detail::same_block_owners<split_array, wide_set> and not xstd::bits::detail::same_block_owners<std::bitset<100>, wide_set>);

        static_assert(crosses_both_ways<wide_set, wide_array>());
        static_assert(crosses_both_ways<byte_set, byte_array>());
        static_assert(crosses_both_ways<wide_set, split_array>());
        BOOST_CHECK((crosses_both_ways<wide_set, wide_array>()));
        BOOST_CHECK((crosses_both_ways<byte_set, byte_array>()));
        BOOST_CHECK((crosses_both_ways<wide_set, split_array>()));

        // Width zero has no block to copy.
        static_assert(xstd::bit_convert<xstd::bit_array<0>>(xstd::bit_fixed_set<0>()) == xstd::bit_array<0>());
}

// An owner of one block reads as that block's own type, at a width short of the block too; split blocks go by bytes.
BOOST_AUTO_TEST_CASE(AnOwnerOfOneBlockReadsAsItsBlock)
{
        using board     = xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 64>;
        using short_set = xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 10>;
        using split_set = xstd::basic_bit_fixed_set<std::size_t, std::uint32_t, 64>;
        static_assert(xstd::bits::detail::one_block_as_its_type<std::uint64_t, board> and xstd::bits::detail::one_block_as_its_type<std::uint64_t, short_set>);
        static_assert(not xstd::bits::detail::one_block_as_its_type<std::uint64_t, split_set>);

        BOOST_CHECK_EQUAL(xstd::bit_convert<std::uint64_t>(board{0, 5, 63}), (1ULL << 63U) | (1ULL << 5U) | 1ULL);
        BOOST_CHECK_EQUAL(xstd::bit_convert<std::uint64_t>(short_set{1, 9}), (1ULL << 9U) | (1ULL << 1U));
        BOOST_CHECK_EQUAL(xstd::bit_convert<std::uint64_t>(split_set{0, 5, 63}), (1ULL << 63U) | (1ULL << 5U) | 1ULL);
}

// A built-in array converts as the std::array of its blocks does, and is no target: no function returns one.
BOOST_AUTO_TEST_CASE(ABuiltInArrayConvertsAsTheStdArrayOfItsBlocks)
{
        static constexpr four_blocks blocks = {0x8000'0000'0000'0001ULL, 0x0ULL, 0xF0ULL, 0x8000'0000'0000'0000ULL};
        constexpr auto same                 = std::array<std::uint64_t, 4>{0x8000'0000'0000'0001ULL, 0x0ULL, 0xF0ULL, 0x8000'0000'0000'0000ULL};

        // Into every fixed width a std::array reaches, in a constant expression, and without a throw.
        static_assert(xstd::bit_convert<std::array<std::uint64_t, 4>>(blocks) == same);
        static_assert(xstd::bit_convert<std::array<std::uint8_t, 32>>(blocks) == xstd::bit_convert<std::array<std::uint8_t, 32>>(same));
        static_assert(xstd::bit_convert<xstd::bit_array<256>>(blocks) == xstd::bit_convert<xstd::bit_array<256>>(same));
        static_assert(xstd::bit_convert<xstd::bit_fixed_set<256>>(blocks) == xstd::bit_fixed_set<256>{0, 63, 132, 133, 134, 135, 255});
        static_assert(noexcept(xstd::bit_convert<xstd::bit_array<256>>(blocks)));
#ifdef TEST_BYTES_ARE_POSITIONS
        BOOST_CHECK(xstd::bit_convert<std::bitset<256>>(blocks) == xstd::bit_convert<std::bitset<256>>(same));
#endif

        // Into a run-time width, as a copy of its positions.
        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_vector>(blocks)) == positions(xstd::bit_convert<xstd::bit_vector>(same)));
        BOOST_CHECK(xstd::bit_convert<xstd::bit_set>(blocks) == xstd::bit_convert<xstd::bit_set>(same));

        // And back the other way, into the std::array that holds the array's blocks.
        BOOST_CHECK((xstd::bit_convert<std::array<std::uint64_t, 4>>(xstd::bit_convert<xstd::bit_fixed_set<256>>(blocks)) == same));

        // As wide or wider, as for a std::array, and never into the array itself.
        static_assert(xstd::bit_convertible_to<four_blocks const&, xstd::bit_array<256>> and xstd::bit_convertible_to<four_blocks, std::bitset<257>> == test::bytes_are_positions);
        static_assert(not xstd::bit_convertible_to<four_blocks const&, xstd::bit_array<255>>);
        static_assert(not xstd::bit_convertible_to<xstd::bit_array<256>, four_blocks> and not xstd::bit_convertible_to<std::array<std::uint64_t, 4>, four_blocks>);
        static_assert(not xstd::bit_convertible_to<xstd::bit_vector, four_blocks>);
}

// A fixed width widens into a wider fixed one: position i stays position i, and the positions past it are clear.
BOOST_AUTO_TEST_CASE(AFixedWidthWidensZeroExtended)
{
        // An odd width as a word is what std::bitset's to_ulong gives for the same positions.
        static_assert([] -> bool {
                auto five       = xstd::bit_array<5>();
                five[0]         = true;
                five[4]         = true;
                auto const nine = xstd::bit_fixed_set<9>{1, 8};
                return xstd::bit_convert<std::uint8_t>(five) == std::bitset<5>(0b1'0001).to_ulong() and xstd::bit_convert<unsigned long>(nine) == std::bitset<9>(0b1'0000'0010).to_ulong();
        }());

        // A board as the wide word or the blocks that hold its object, which std::bit_cast reads in the same order.
        static constexpr auto board = xstd::bit_fixed_set<100>{0, 63, 64, 99};
        static_assert(xstd::bit_convert<std::array<std::uint64_t, 2>>(board) == std::array<std::uint64_t, 2>{(1ULL << 63U) | 1ULL, (1ULL << 35U) | 1ULL});
        BOOST_CHECK((xstd::bit_convert<std::array<std::uint64_t, 2>>(board) == std::bit_cast<std::array<std::uint64_t, 2>>(board)));
#ifdef XSTD_HAS_INT128
        static_assert(xstd::bit_convert<xstd::uint128>(board) == ((xstd::uint128{1} << 99U) | (xstd::uint128{1} << 64U) | (xstd::uint128{1} << 63U) | xstd::uint128{1}));
        auto const blocks = std::bit_cast<std::array<std::uint64_t, 2>>(board);
        auto const halves = test::bytes_are_positions ? blocks : std::array<std::uint64_t, 2>{blocks[1], blocks[0]}; // a big-endian word stores its high half first
        BOOST_CHECK(xstd::bit_convert<xstd::uint128>(board) == std::bit_cast<xstd::uint128>(halves));
#endif

        // Into and out of a std::bitset, a block, a whole view and another block width.
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert(xstd::bit_convert<std::bitset<64>>(xstd::bit_fixed_set<10>{2, 9}) == std::bitset<64>(0b10'0000'0100));
        static_assert(xstd::bit_convert<xstd::bit_fixed_set<128>>(std::bitset<70>(1ULL << 63U) << 6U) == xstd::bit_fixed_set<128>{69});
#endif
        static_assert(xstd::bit_convert<xstd::bit_array<64>>(std::uint8_t{0x81}) == xstd::bit_array<64>(xstd::from_blocks, std::uint64_t{0x81}));
        static_assert([] -> bool {
                auto word = std::uint8_t{0x81};
                auto a    = xstd::basic_bit_array<std::uint8_t, 13>();
                a[0]      = true;
                a[12]     = true;
                return xstd::bit_convert<std::uint64_t>(xstd::bit_set_view(word)) == 0x81ULL and xstd::bit_convert<xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 64>>(a) == xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 64>{0, 12};
        }());

        // Every position of a full source crosses, and not one past its width.
        static_assert(xstd::ranges::bit_count(xstd::bit_convert<xstd::bit_array<64>>(~xstd::bit_fixed_set<9>()), true) == 9);
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert(xstd::bit_convert<xstd::bit_fixed_set<128>>(std::bitset<70>().set()).size() == 70UZ);
#endif
        static_assert(xstd::bit_convert<std::uint32_t>(std::array<std::uint8_t, 3>{0xFF, 0xFF, 0xFF}) == 0xFF'FFFFU);
#ifdef TEST_BYTES_ARE_POSITIONS
        BOOST_CHECK_EQUAL(xstd::bit_convert<std::bitset<200>>(~xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 100>()).count(), 100UZ);
#endif

        // A bit-precise block widens as any other does.
#ifdef __BITINT_MAXWIDTH__
        static_assert(xstd::bit_convert<std::uint32_t>(~xstd::bit_uint<23>{0}) == 0x7F'FFFFU);
        static_assert(xstd::bit_convert<xstd::bit_uint<23>>(xstd::bit_fixed_set<17>{0, 16}) == xstd::bit_uint<23>{0x1'0001});
#endif

        // Back down through a run-time width, which is checked, gives the source again.
        auto const wide = xstd::bit_convert<xstd::bit_fixed_set<128>>(board);
        BOOST_CHECK(xstd::bit_convert<xstd::bit_fixed_set<100>>(xstd::bit_convert<xstd::bit_set>(wide)) == board);
        BOOST_CHECK(xstd::bit_convert<xstd::bit_array<100>>(xstd::bit_convert<xstd::bit_vector>(xstd::bit_convert<xstd::bit_array<128>>(board))) == xstd::bit_convert<xstd::bit_array<100>>(board));
}

// Nothing throws between fixed widths, and only that pair is noexcept: a run-time end can refuse or allocate.
BOOST_AUTO_TEST_CASE(OnlyTwoFixedWidthsAreNoexcept)
{
        static_assert(noexcept(xstd::bit_convert<std::uint64_t>(std::declval<xstd::bit_fixed_set<64> const&>())));
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert(noexcept(xstd::bit_convert<xstd::bit_array<70>>(std::declval<std::bitset<70> const&>())));
#endif
        static_assert(noexcept(xstd::bit_convert<std::uint8_t>(std::declval<xstd::bit_array<5> const&>())));
        static_assert(noexcept(xstd::bit_convert<std::array<std::uint64_t, 2>>(std::declval<xstd::bit_fixed_set<100> const&>())));
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert(noexcept(xstd::bit_convert<xstd::bit_fixed_set<128>>(std::declval<std::bitset<70> const&>())));
        static_assert(noexcept(xstd::bit_convert<std::bitset<64>>(std::declval<xstd::bit_set_view<std::uint8_t> const&>())));
#endif
        static_assert(not noexcept(xstd::bit_convert<std::uint64_t>(std::declval<xstd::bit_set const&>())));
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert(not noexcept(xstd::bit_convert<xstd::bit_vector>(std::declval<std::bitset<70> const&>())));
#endif
        static_assert(not noexcept(xstd::bit_convert<xstd::bit_vector>(std::declval<xstd::bit_set&&>())));
        BOOST_CHECK(true);
}

// Into a fixed width from a run-time one: zero-extended, and std::overflow_error for a position the target cannot hold.
BOOST_AUTO_TEST_CASE(ARunTimeWidthNarrowsByValue)
{
        // A set over a whole 64-bit block converts to ten positions, as long as its keys fit.
        auto const ten = xstd::bit_convert<xstd::bit_fixed_set<10>>(xstd::bit_set{3, 9});
        BOOST_CHECK(positions(ten) == (std::vector<std::size_t>{3, 9}));
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::bit_fixed_set<10>>(xstd::bit_set{3, 10})), std::overflow_error);

        BOOST_CHECK_EQUAL(xstd::bit_convert<std::uint64_t>(xstd::bit_set{0, 63}), (1ULL << 63U) | 1ULL);
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<std::uint64_t>(xstd::bit_set{3, 64})), std::overflow_error);

        // A sequence wider than the target narrows when its tail is clear, and a shorter one zero-extends.
        auto wide = xstd::bit_vector(70);
        wide[63]  = true;
#ifdef TEST_BYTES_ARE_POSITIONS
        BOOST_CHECK(xstd::bit_convert<std::bitset<64>>(wide).test(63));
        wide[69] = true;
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<std::bitset<64>>(wide)), std::overflow_error);
        BOOST_CHECK_EQUAL(xstd::bit_convert<std::bitset<70>>(wide).count(), 2UZ);
#endif

        auto const short_one = make<xstd::basic_bit_vector<std::vector<std::uint8_t>>>(3, {2});
        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_array<64>>(short_one)) == (std::vector<std::size_t>{2}));
        BOOST_CHECK((xstd::bit_convert<std::array<std::uint16_t, 2>>(short_one) == std::array<std::uint16_t, 2>{4, 0}));

        // Width zero holds nothing, so only an empty source fits.
#ifdef TEST_BYTES_ARE_POSITIONS
        BOOST_CHECK(xstd::bit_convert<std::bitset<0>>(xstd::bit_set()).none());
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<std::bitset<0>>(xstd::bit_set{0})), std::overflow_error);
#endif

        static_assert(xstd::bit_convert<std::uint64_t>(xstd::bit_set{3}) == 8ULL);
}

// Position i is position i, across both readings, every column of source and every block width on either side.
BOOST_AUTO_TEST_CASE(EveryPositionCrossesBetweenReadingsColumnsAndBlockWidths)
{
        auto const keys = std::vector<std::size_t>{0, 1, 7, 8, 15, 16, 31, 32, 63, 64, 99};
        test::for_each_type<sources>([&]<class From> -> void {
                auto const from = make<From>(100, keys);
                test::for_each_type<targets>([&]<class To> -> void {
                        auto const to = xstd::bit_convert<To>(from);
                        BOOST_CHECK(positions(to) == keys);
                        if constexpr (not is_set<To>) {
                                BOOST_CHECK_EQUAL(to.size(), width_of_100<From>());
                        }
                        BOOST_CHECK(positions(xstd::bit_convert<From>(to)) == keys);
                });
        });
}

// A set's universe is its whole blocks: positions up to 129 are a sequence of three 64-bit blocks, or five 32-bit ones.
BOOST_AUTO_TEST_CASE(ASetSourceGivesASequenceItsWholeBlocks)
{
        auto const v = xstd::bit_convert<xstd::bit_vector>(xstd::bit_set{3, 64, 129});
        BOOST_CHECK_EQUAL(v.size(), test::whole_blocks(130UZ));
        BOOST_CHECK(positions(v) == (std::vector<std::size_t>{3, 64, 129}));

        // Never past what the set can hold: a fixed or inplace set of 100 is a sequence of 100.
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_vector>(xstd::bit_fixed_set<100>{99}).size(), 100UZ);
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_vector>(xstd::bit_inplace_set<100>{99}).size(), 100UZ);
}

// A set target covers the source's width in whole blocks of its own: 70 bits come back as 72, or whole size_t blocks.
BOOST_AUTO_TEST_CASE(ASetTargetTakesWholeBlocksOfItsOwn)
{
        auto const v = make<xstd::bit_vector>(70, {0, 69});
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_vector>(xstd::bit_convert<xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>>(v)).size(), 72UZ);
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_vector>(xstd::bit_convert<xstd::bit_set>(v)).size(), test::whole_blocks(70UZ));
}

// A whole view of a run-time width converts as the owner it views: a sequence at its size, a set at its whole blocks.
BOOST_AUTO_TEST_CASE(AWholeViewOfARunTimeWidthConvertsAsItsOwner)
{
        auto v = make<xstd::bit_vector>(70, {0, 69});
        BOOST_CHECK(xstd::bit_convert<xstd::bit_vector>(xstd::bit_span(v)) == v);
        BOOST_CHECK(xstd::bit_convert<xstd::bit_set>(xstd::bit_span(v)) == xstd::bit_convert<xstd::bit_set>(v));
        BOOST_CHECK(xstd::bit_convert<xstd::bit_array<70>>(xstd::bit_span(std::as_const(v))) == xstd::bit_convert<xstd::bit_array<70>>(v));

        auto s = xstd::bit_set{3, 64, 129};
        BOOST_CHECK(xstd::bit_convert<xstd::bit_set>(xstd::bit_set_view(s)) == s);
        BOOST_CHECK(xstd::bit_convert<xstd::bit_vector>(xstd::bit_set_view(std::as_const(s))) == xstd::bit_convert<xstd::bit_vector>(s));

        // A view has nothing to extract, so an rvalue one is copied from and its owner keeps every block.
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_set>(xstd::bit_set_view(s)).size(), 3UZ);
        BOOST_CHECK_EQUAL(s.size(), 3UZ);
}

// A window converts from its own first position, at any offset into blocks of any width, into any block width.
BOOST_AUTO_TEST_CASE(AWindowConvertsFromItsFirstPosition)
{
        auto v = make<xstd::basic_bit_vector<std::vector<std::uint8_t>>>(200, {3, 7, 64, 65, 100, 131, 199});
        for (auto const offset : {0UZ, 1UZ, 7UZ, 8UZ, 63UZ, 64UZ, 65UZ}) {
                for (auto const length : {0UZ, 1UZ, 9UZ, 64UZ, 65UZ, 135UZ}) {
                        auto const window = xstd::bit_span(v).subspan(offset, length);
                        auto const expect = std::views::iota(offset, offset + length) | std::views::filter([&](std::size_t i) -> bool { return v[i]; }) | std::views::transform([&](std::size_t i) -> std::size_t { return i - offset; }) | std::ranges::to<std::vector>();
                        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_vector>(window)) == expect);
                        BOOST_CHECK(positions(xstd::bit_convert<xstd::basic_bit_vector<std::vector<std::uint16_t>>>(window)) == expect);
                        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_set>(window)) == expect);
                        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_vector>(window).size(), length);
                }
        }

        // Into a fixed width: what fits crosses, and a position past it throws as from any run-time width.
        auto const window = xstd::bit_span(v).subspan(3UZ, 62UZ);
        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_array<62>>(window)) == (std::vector<std::size_t>{0, 4, 61}));
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::bit_array<8>>(window)), std::overflow_error);
        static_assert([] -> bool {
                auto const wide = xstd::basic_bit_array<std::uint8_t, 16>(xstd::from_blocks, std::array<std::uint8_t, 2>{0x00, 0x05});
                return xstd::bit_convert<xstd::basic_bit_array<std::uint8_t, 4>>(xstd::bit_span(wide).subspan(8UZ, 4UZ)) == xstd::basic_bit_array<std::uint8_t, 4>(xstd::from_blocks, std::array<std::uint8_t, 1>{0x05});
        }());
}

// The same blocks from an rvalue move over whole: the buffer is the one the source had, and the source is left empty.
BOOST_AUTO_TEST_CASE(AnRvalueOfTheSameBlocksIsAdoptedWithoutACopy)
{
        auto blocks            = std::vector<std::size_t>{0b101, 0, 1};
        auto const* const data = blocks.data();
        auto v                 = xstd::bit_vector(xstd::from_blocks, std::move(blocks));
        // Two blocks and two bits, inside the three adopted, so nothing reallocates.
        v.resize((2UZ * test::block_bits) + 2UZ);

        auto s             = xstd::bit_convert<xstd::bit_set>(std::move(v));
        auto const emptied = v.empty(); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the moved-from state is the check.
        BOOST_CHECK(emptied);
        BOOST_CHECK(positions(s) == (std::vector<std::size_t>{0, 2, 2UZ * test::block_bits}));

        // Adopted whole, a sequence target still takes the source's width: the set's whole blocks.
        auto back = xstd::bit_convert<xstd::bit_vector>(std::move(s));
        BOOST_CHECK(s.empty()); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the moved-from state is the check.
        BOOST_CHECK_EQUAL(back.size(), 3UZ * test::block_bits);
        BOOST_CHECK(std::move(back).extract().data() == data);

        // A sequence to a sequence keeps its width exactly: one block and six bits, inside the two adopted.
        auto two               = std::vector<std::size_t>(2);
        auto const* const wide = two.data();
        auto w                 = xstd::bit_vector(xstd::from_blocks, std::move(two));
        auto const width       = test::block_bits + 6UZ;
        w.resize(width);
        w[width - 1UZ] = true;
        auto same      = xstd::bit_convert<xstd::bit_vector>(std::move(w));
        BOOST_CHECK_EQUAL(same.size(), width);
        BOOST_CHECK(same[width - 1UZ] and not same[width - 2UZ]);
        BOOST_CHECK(std::move(same).extract().data() == wide);
}

// One container type, its allocator with it, and a capacity that is all of it: else the blocks are copied.
BOOST_AUTO_TEST_CASE(OnlyTheSameBlockContainerIsAdopted)
{
        using xstd::bits::detail::adopts_from;
        static_assert(adopts_from<xstd::bit_vector, xstd::bit_set> and adopts_from<xstd::bit_small_set<256>, xstd::bit_small_vector<256>>);
        static_assert(not adopts_from<xstd::bit_vector, xstd::bit_set&> and not adopts_from<xstd::bit_vector, xstd::bit_set const>);
        static_assert(not adopts_from<xstd::bit_vector, xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>>);
        static_assert(not adopts_from<xstd::bit_vector, xstd::bit_array<64>>);

        // An inplace capacity short of its blocks' last bit could not hold all of what it adopts.
        static_assert(adopts_from<xstd::bit_inplace_vector<128>, xstd::bit_inplace_set<100>>);
        static_assert(not adopts_from<xstd::bit_inplace_vector<100>, xstd::bit_inplace_set<128>>);

        auto s       = xstd::bit_inplace_set<100>{5, 99};
        auto const v = xstd::bit_convert<xstd::bit_inplace_vector<128>>(std::move(s));
        BOOST_CHECK_EQUAL(v.size(), 100UZ);
        BOOST_CHECK(positions(v) == (std::vector<std::size_t>{5, 99}));

        auto small   = xstd::bit_small_vector<256>(200);
        small[199]   = true;
        auto const t = xstd::bit_convert<xstd::bit_small_set<256>>(std::move(small));
        BOOST_CHECK(positions(t) == (std::vector<std::size_t>{199}));
}

// A copy leaves its source as it was, from an lvalue and from an rvalue whose blocks cannot be adopted alike.
BOOST_AUTO_TEST_CASE(ACopyLeavesTheSourceUnchanged)
{
        auto v            = make<xstd::bit_vector>(70, {1, 69});
        auto const before = v;

        auto const s = xstd::bit_convert<xstd::bit_set>(v);
        BOOST_CHECK(v == before);
        BOOST_CHECK(positions(s) == (std::vector<std::size_t>{1, 69}));

        auto const narrow = xstd::bit_convert<xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>>(std::move(v));
        BOOST_CHECK(v == before); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): a copy leaves the source, which is the check.
        BOOST_CHECK(positions(narrow) == (std::vector<std::size_t>{1, 69}));
}

// The copy is shifts in a constant expression, and adoption is a move there as everywhere.
BOOST_AUTO_TEST_CASE(TheConversionIsAConstantExpression)
{
        static_assert([] -> bool {
                auto s             = xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>{3, 9, 20};
                auto const wide    = xstd::bit_convert<xstd::basic_bit_vector<std::vector<std::uint32_t>>>(s);
                auto const adopted = xstd::bit_convert<xstd::basic_bit_vector<std::vector<std::uint8_t>>>(std::move(s));
                return wide.size() == 24UZ and wide[20] and adopted.size() == 24UZ and xstd::ranges::bit_count(adopted, true) == 3;
        }());
#ifdef TEST_BYTES_ARE_POSITIONS
        static_assert([] -> bool {
                auto a       = xstd::basic_bit_array<std::uint16_t, 70>();
                a[0]         = true;
                a[69]        = true;
                auto const s = xstd::bit_convert<xstd::bit_set>(a);
                auto const v = xstd::bit_convert<xstd::basic_bit_vector<std::vector<std::uint8_t>>>(std::bitset<70>(0b1011));
                return s.contains(69UZ) and s.size() == 2UZ and v.size() == 70UZ and xstd::ranges::bit_count(v, true) == 3;
        }());
#endif
#ifdef XSTD_BITS_HAS_CONSTEXPR_INPLACE
        static_assert(xstd::ranges::bit_count(xstd::bit_convert<xstd::bit_inplace_vector<100>>(xstd::bit_fixed_set<100>{7, 99}), true) == 2);
#endif
        BOOST_CHECK(true);
}

#ifdef TEST_BYTES_ARE_POSITIONS
// A std::bitset is a sequence of its N, at a whole number of bytes and blocks or not, width zero included.
BOOST_AUTO_TEST_CASE(AStdBitsetIsASequenceOfItsWidth)
{
        auto const check = []<std::size_t N> -> void {
                auto b    = std::bitset<N>();
                auto keys = std::vector<std::size_t>();
                for (auto i = 0UZ; i < b.size(); i += 7UZ) {
                        b.set(i);
                        keys.push_back(i);
                }
                auto const v = xstd::bit_convert<xstd::bit_vector>(b);
                BOOST_CHECK_EQUAL(v.size(), N);
                BOOST_CHECK(positions(v) == keys);
                BOOST_CHECK(positions(xstd::bit_convert<xstd::basic_bit_set<std::size_t, std::vector<std::uint8_t>>>(b)) == keys);
                BOOST_CHECK(positions(xstd::bit_convert<xstd::basic_bit_vector<std::vector<std::uint16_t>>>(b)) == keys);
                BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_small_set<128>>(b)) == keys);
                BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_inplace_vector<128>>(b)) == keys);
        };
        check.operator()<0>();
        check.operator()<8>();
        check.operator()<64>();
        check.operator()<70>();
        check.operator()<128>();
}
#endif

// An inplace target that cannot hold the source throws what its own growth throws, std::bad_alloc.
BOOST_AUTO_TEST_CASE(AInplaceTargetTooSmallThrowsWhatItsGrowthThrows)
{
        // A sequence target takes the source's width, which must fit.
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::bit_inplace_vector<100>>(xstd::bit_vector(101))), std::bad_alloc);
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_inplace_vector<100>>(xstd::bit_vector(100)).size(), 100UZ);
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::bit_inplace_vector<100>>(xstd::bit_set{3, 100})), std::bad_alloc);
#ifdef TEST_BYTES_ARE_POSITIONS
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::bit_inplace_vector<100>>(std::bitset<128>())), std::bad_alloc);
#endif

        // A set target is capped at its capacity, and throws only for a key beyond it.
        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_inplace_set<100>>(xstd::bit_set{3, 64})) == (std::vector<std::size_t>{3, 64}));
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::bit_inplace_set<100>>(xstd::bit_set{3, 150})), std::bad_alloc);
#ifdef TEST_BYTES_ARE_POSITIONS
        BOOST_CHECK_THROW(static_cast<void>(xstd::bit_convert<xstd::basic_bit_inplace_set<std::size_t, std::uint8_t, 100>>(std::bitset<128>(1ULL << 63U) << 64U)), std::bad_alloc);
#endif

        // A wide source with no key past the capacity fits.
        auto wide = xstd::bit_vector(256);
        wide[3]   = true;
        BOOST_CHECK(positions(xstd::bit_convert<xstd::bit_inplace_set<100>>(wide)) == (std::vector<std::size_t>{3}));

        // A set's universe is the blocks up to its highest key, whatever it held before.
        auto grown = xstd::bit_set{3, 255};
        grown.erase(255);
        BOOST_CHECK_EQUAL(xstd::bit_convert<xstd::bit_vector>(grown).size(), xstd::bit_convert<xstd::bit_vector>(xstd::bit_set{3}).size());
}

// A status register is read once, by value, and converts as its value would; a cv target converts into the bare type.
BOOST_AUTO_TEST_CASE(AVolatileRegisterIsReadOnceAndConverted)
{
        std::uint32_t volatile status = 0b1010'0001U;
        auto const flags              = xstd::bit_convert<xstd::bit_array<32>>(status);
        static_assert(std::same_as<decltype(xstd::bit_convert<xstd::bit_array<32> const>(status)), xstd::bit_array<32>>);
        static_assert(std::same_as<decltype(xstd::bit_convert<std::uint32_t const volatile>(flags)), std::uint32_t>);
        BOOST_CHECK(flags == xstd::bit_convert<xstd::bit_array<32>>(std::uint32_t{0b1010'0001U}));
        BOOST_CHECK_EQUAL(xstd::bit_convert<std::uint32_t const>(flags), 0b1010'0001U);
}

BOOST_AUTO_TEST_SUITE_END()
