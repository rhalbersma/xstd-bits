//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/bit_exchange.hpp>                   // converts_between, exchanges_from_bits
#include <test/block_types.hpp>                    // graded_extents
#include <test/endian.hpp>                         // IWYU pragma: keep; TEST_BYTES_ARE_POSITIONS
#include <test/set/ascending.hpp>                  // yields_ascending_keys
#include <test/set/strong_index.hpp>               // agrees_with_std_set_of_strong_indices, offset_mapping, strong_index
#include <test/value_reference.hpp>                // value_reference
#include <xstd/bits/bit/bit_convert.hpp>           // bit_convert
#include <xstd/bits/bit_ranges/from_blocks.hpp>    // from_blocks
#include <xstd/bits/bit_set/bit_fixed_set.hpp>     // basic_bit_fixed_set, bit_fixed_set
#include <xstd/bits/bit_set/bit_key_mapping.hpp>   // bit_key_mapping
#include <xstd/bits/bit_type_traits/bit_align.hpp> // bit_align
#include <xstd/bits/bit_type_traits/bit_fast.hpp>  // bit_fast
#include <xstd/bits/bit_type_traits/bit_least.hpp> // bit_least, least_block_t
#include <boost/test/unit_test.hpp>                // BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END, BOOST_CHECK, BOOST_CHECK_EQUAL, BOOST_TEST_CONTEXT
#include <algorithm>                               // ranges::equal
#include <array>                                   // array
#include <bitset>                                  // bitset
#include <concepts>                                // regular, same_as, totally_ordered
#include <cstddef>                                 // size_t
#include <cstdint>                                 // uint16_t, uint32_t, uint64_t, uint8_t, uint_fast16_t, uint_fast64_t, uint_fast8_t
#include <functional>                              // greater
#include <iterator>                                // bidirectional_iterator
#include <limits>                                  // numeric_limits
#include <ranges>                                  // bidirectional_range, iota, size, to
#include <stdexcept>                               // out_of_range
#include <tuple>                                   // tuple, tuple_cat
#include <type_traits>                             // integral_constant, is_constructible_v, is_convertible_v, is_member_function_pointer_v
#include <utility>                                 // declval, index_sequence, make_index_sequence

BOOST_AUTO_TEST_SUITE(BitFiniteSet)

// The block and the width as the extents expand them, the key being std::size_t.
template<class Block, std::size_t N>
using fixed_set_of = xstd::basic_bit_fixed_set<std::size_t, Block, N>;

// The least widths the extents miss: a block with bits to spare, and several of the widest.
using least_types = std::tuple<xstd::bit_least<xstd::bit_fixed_set<3>>, xstd::bit_least<xstd::bit_fixed_set<9>>, xstd::bit_least<xstd::bit_fixed_set<17>>, xstd::bit_least<xstd::bit_fixed_set<100>>>;

// Every Block model within one block, the narrow ones across boundaries, and the least widths besides.
using Types = decltype(std::tuple_cat(std::declval<test::graded_extents<fixed_set_of>>(), std::declval<least_types>()));

// The clauses one at a time, so a failure names which one; the umbrella asserts the composite.
BOOST_AUTO_TEST_CASE_TEMPLATE(IsRegular, T, Types)
{
        static_assert(std::regular<T>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(IsTotallyOrdered, T, Types)
{
        static_assert(std::totally_ordered<T>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(IsABidirectionalRange, T, Types)
{
        static_assert(std::ranges::bidirectional_range<T>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(ItsIteratorIsBidirectional, T, Types)
{
        using I = T::iterator;
        static_assert(std::bidirectional_iterator<I>);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(ItsConstReferenceIsAValue, T, Types)
{
        static_assert(test::value_reference<typename T::const_reference>);
}

// A requires-expression on a concrete type is ill-formed rather than false ([expr.prim.req]/5).
template<class X>
constexpr bool has_allocator_type = requires { typename X::allocator_type; };

// The width is the type's, so there is no allocator for the synopsis's allocator lines to name.
BOOST_AUTO_TEST_CASE_TEMPLATE(ItHasNoAllocatorType, T, Types)
{
        static_assert(not has_allocator_type<T>);
}

// Each least width is the fixed set over the smallest block holding it, several of the widest past sixty-four bits.
BOOST_AUTO_TEST_CASE(BitLeastPicksTheSmallestBlock)
{
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<3>>, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 3>>);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<8>>, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 8>>);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<9>>, xstd::basic_bit_fixed_set<std::size_t, std::uint16_t, 9>>);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<16>>, xstd::basic_bit_fixed_set<std::size_t, std::uint16_t, 16>>);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<17>>, xstd::basic_bit_fixed_set<std::size_t, std::uint32_t, 17>>);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<64>>, xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 64>>);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_fixed_set<100>>, xstd::basic_bit_fixed_set<std::size_t, std::uint64_t, 100>>);

        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<3>>) == sizeof(std::uint8_t));
        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<8>>) == sizeof(std::uint8_t));
        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<9>>) == sizeof(std::uint16_t));
        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<16>>) == sizeof(std::uint16_t));
        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<17>>) == sizeof(std::uint32_t));
        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<64>>) == sizeof(std::uint64_t));
        static_assert(sizeof(xstd::bit_least<xstd::bit_fixed_set<100>>) == 2UZ * sizeof(std::uint64_t));

        // The key, its mapping and the direction pass through; only the block changes.
        using descending = xstd::bit_least<xstd::basic_bit_fixed_set<std::size_t, std::size_t, 9, xstd::bit_key_mapping<std::size_t>, std::greater<>>>;
        static_assert(std::same_as<descending, xstd::basic_bit_fixed_set<std::size_t, std::uint16_t, 9, xstd::bit_key_mapping<std::size_t>, std::greater<>>>);
        auto const a = descending({0UZ, 8UZ, 3UZ});
        BOOST_CHECK(std::ranges::equal(a, std::array{8UZ, 3UZ, 0UZ}));
        BOOST_CHECK_EQUAL((~a).size(), 6UZ);
}

// The fast blocks are the platform's, so each width is checked against <cstdint>'s name and never a byte count.
BOOST_AUTO_TEST_CASE(BitFastPicksTheFastestBlock)
{
        static_assert(std::same_as<xstd::bit_fast<xstd::bit_fixed_set<3>>, xstd::basic_bit_fixed_set<std::size_t, std::uint_fast8_t, 3>>);
        static_assert(std::same_as<xstd::bit_fast<xstd::bit_fixed_set<9>>, xstd::basic_bit_fixed_set<std::size_t, std::uint_fast16_t, 9>>);
        static_assert(std::same_as<xstd::bit_fast<xstd::bit_fixed_set<100>>, xstd::basic_bit_fixed_set<std::size_t, std::uint_fast64_t, 100>>);
        static_assert(sizeof(xstd::bit_fast<xstd::bit_fixed_set<9>>) == sizeof(std::uint_fast16_t));

        constexpr auto fast64_digits = static_cast<std::size_t>(std::numeric_limits<std::uint_fast64_t>::digits);
        static_assert(sizeof(xstd::bit_fast<xstd::bit_fixed_set<100>>) == (100UZ + fast64_digits - 1UZ) / fast64_digits * sizeof(std::uint_fast64_t));

        using descending = xstd::bit_fast<xstd::basic_bit_fixed_set<std::size_t, std::size_t, 9, xstd::bit_key_mapping<std::size_t>, std::greater<>>>;
        static_assert(std::same_as<descending, xstd::basic_bit_fixed_set<std::size_t, std::uint_fast16_t, 9, xstd::bit_key_mapping<std::size_t>, std::greater<>>>);
        auto const a = descending({0UZ, 8UZ, 3UZ});
        BOOST_CHECK(std::ranges::equal(a, std::array{8UZ, 3UZ, 0UZ}));
        BOOST_CHECK_EQUAL((~a).size(), 6UZ);
}

// The width rounds up to whole blocks of the block the set already has, and a whole width stays as it is.
BOOST_AUTO_TEST_CASE(BitAlignRoundsTheWidthUpToWholeBlocks)
{
        constexpr auto digits = static_cast<std::size_t>(std::numeric_limits<std::size_t>::digits);
        static_assert(std::same_as<xstd::bit_align<xstd::bit_fixed_set<9>>, xstd::bit_fixed_set<digits>>);
        static_assert(std::same_as<xstd::bit_align<xstd::bit_fixed_set<digits>>, xstd::bit_fixed_set<digits>>);
        static_assert(std::same_as<xstd::bit_align<xstd::bit_fixed_set<0>>, xstd::bit_fixed_set<0>>);
        static_assert(std::same_as<xstd::bit_align<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 9>>, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 16>>);

        using descending = xstd::bit_align<xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 9, xstd::bit_key_mapping<std::size_t>, std::greater<>>>;
        static_assert(std::same_as<descending, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 16, xstd::bit_key_mapping<std::size_t>, std::greater<>>>);
}

// Least then align is the compact form with no unused tail; align then least has already widened to the default block.
BOOST_AUTO_TEST_CASE(TheTransformationsComposeInEitherOrder)
{
        using three = xstd::bit_fixed_set<3>;
        static_assert(std::same_as<xstd::bit_align<xstd::bit_least<three>>, xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 8>>);
        static_assert(sizeof(xstd::bit_align<xstd::bit_least<three>>) == 1UZ);
        constexpr auto word_digits = static_cast<std::size_t>(std::numeric_limits<std::size_t>::digits);
        static_assert(std::same_as<xstd::bit_least<xstd::bit_align<three>>, xstd::basic_bit_fixed_set<std::size_t, xstd::least_block_t<word_digits>, word_digits>>);
        static_assert(sizeof(xstd::bit_least<xstd::bit_align<three>>) == sizeof(std::size_t));

        constexpr auto fast8_digits = static_cast<std::size_t>(std::numeric_limits<std::uint_fast8_t>::digits);
        static_assert(std::same_as<xstd::bit_align<xstd::bit_fast<three>>, xstd::basic_bit_fixed_set<std::size_t, std::uint_fast8_t, fast8_digits>>);
        static_assert(sizeof(xstd::bit_align<xstd::bit_fast<three>>) == sizeof(std::uint_fast8_t));

        // Each is idempotent, so applying one twice says nothing new.
        static_assert(std::same_as<xstd::bit_least<xstd::bit_least<three>>, xstd::bit_least<three>>);
        static_assert(std::same_as<xstd::bit_fast<xstd::bit_fast<three>>, xstd::bit_fast<three>>);
        static_assert(std::same_as<xstd::bit_align<xstd::bit_align<three>>, xstd::bit_align<three>>);

        auto a = xstd::bit_align<xstd::bit_least<three>>({0UZ, 2UZ});
        a.insert(7UZ);
        BOOST_CHECK(std::ranges::equal(a, std::array{0UZ, 2UZ, 7UZ}));
}

// The positions there are to hold are the type's, so max_size is a constant; size() and empty() count the keys.
BOOST_AUTO_TEST_CASE(MaxSizeIsAConstantOfTheTypeAndTheCountsAreFunctions)
{
        using T = xstd::basic_bit_fixed_set<std::size_t, std::uint8_t, 9>;
        static_assert(std::same_as<decltype(T::max_size), std::integral_constant<std::size_t, 9> const>);
        static_assert(std::same_as<decltype(xstd::bit_fixed_set<0>::max_size), std::integral_constant<std::size_t, 0> const>);
        // NOLINTBEGIN(readability-static-accessed-through-instance): the call through an object is what is checked.
        static_assert(std::same_as<decltype(std::declval<T const&>().max_size()), T::size_type>);
        static_assert(noexcept(std::declval<T const&>().max_size()));
        static_assert(std::is_member_function_pointer_v<decltype(&T::size)>);
        static_assert(std::is_member_function_pointer_v<decltype(&T::empty)>);

        static_assert(T::max_size == 9UZ);
        auto const a = T({1UZ, 8UZ});
        BOOST_CHECK_EQUAL(a.max_size(), 9UZ);
        BOOST_CHECK_EQUAL(std::ranges::size(a), 2UZ);
        BOOST_CHECK(not a.empty());
        // NOLINTEND(readability-static-accessed-through-instance)
}

// Total lookups, swept over every width because no single one exposed all six operations.
template<class X>
auto check_key_outside_the_domain(X a, std::size_t x)
        -> void
{
        auto const original = a;

        BOOST_CHECK(not a.contains(x));
        BOOST_CHECK_EQUAL(a.count(x), 0UZ);
        BOOST_CHECK(a.find(x) == a.end());
        BOOST_CHECK(a.lower_bound(x) == a.end());
        BOOST_CHECK(a.upper_bound(x) == a.end());

        auto const [first, last] = a.equal_range(x);
        BOOST_CHECK(first == a.end());
        BOOST_CHECK(last == a.end());

        // A no-op that must stay one: this is the write.
        BOOST_CHECK_EQUAL(a.erase(x), 0UZ);
        BOOST_CHECK(a == original);
}

BOOST_AUTO_TEST_CASE_TEMPLATE(LookupIsTotalOverKeyType, T, Types)
{
        auto const N    = T().max_size();
        auto const full = std::views::iota(0UZ, N) | std::ranges::to<T>();

        // Just past the end, past the last block, and the value that would wrap any n + 1.
        for (auto const x : {N, N + 1, (2 * N) + 1, static_cast<std::size_t>(-1)}) {
                check_key_outside_the_domain(T(), x);
                check_key_outside_the_domain(full, x);
        }
}

// Ascending keys at every width and whatever the insertion order: what makes this a set rather than a bag.
BOOST_AUTO_TEST_CASE_TEMPLATE(ItYieldsAscendingKeys, T, Types)
{
        auto c = T();
        test::set::yields_ascending_keys(c); // empty is trivially ascending

        // Inserted high to low and across block boundaries, so the ascending answer is the container's doing.
        for (auto const key : {70UZ, 64UZ, 63UZ, 9UZ, 1UZ, 0UZ}) {
                if (key < c.max_size()) {
                        c.insert(key);
                }
        }
        test::set::yields_ascending_keys(c);
}

// At every width up to three narrow blocks, an empty set begins at its end and a set of one key begins at that key.
BOOST_AUTO_TEST_CASE(EveryWidthUpToThreeBlocksBeginsAtItsFirstKey)
{
        auto const at_width = []<std::size_t N> -> void {
                using S = fixed_set_of<std::uint8_t, N>;
                BOOST_TEST_CONTEXT("N = " << N)
                {
                        auto const empty = S();
                        BOOST_CHECK(empty.begin() == empty.end());
                        for (auto const key : std::views::iota(0UZ, N)) {
                                auto c = S();
                                c.insert(key);
                                BOOST_CHECK_EQUAL(*c.begin(), key);
                        }
                }
        };
        [&]<std::size_t... N>(std::index_sequence<N...>) -> void { (at_width.template operator()<N>(), ...); }(std::make_index_sequence<25>());
}

// A static width is a capacity and a std::bitset's own width both, so position n here is bit n there.
BOOST_AUTO_TEST_CASE_TEMPLATE(ItRoundTripsThroughStdBitset, T, Types)
{
        constexpr auto N = T().max_size();
        if constexpr (std::is_constructible_v<T, std::bitset<N>>) {
                auto bs = std::bitset<N>();
                for (auto i = 0UZ; i < N; i += 7UZ) {
                        bs.set(i);
                }

                auto const c = T(bs);
                BOOST_CHECK_EQUAL(c.size(), bs.count());
                for (auto const i : std::views::iota(0UZ, N)) {
                        BOOST_CHECK_EQUAL(c.contains(i), bs.test(i));
                }

                // Out again, and the identity: the two keep the same tail invariant.
                BOOST_CHECK(static_cast<std::bitset<N>>(c) == bs);

                // The empty and the full set, the two the loop above reaches neither of.
                BOOST_CHECK(static_cast<std::bitset<N>>(T()) == std::bitset<N>());
                BOOST_CHECK(static_cast<std::bitset<N>>(T(std::bitset<N>().flip())) == std::bitset<N>().flip());
        }
}

// The same claim in a constant expression, which is what shifts rather than a memcpy buy.
BOOST_AUTO_TEST_CASE_TEMPLATE(ItRoundTripsAtCompileTime, T, Types)
{
        constexpr auto N = T().max_size();
        if constexpr (std::is_constructible_v<T, std::bitset<N>>) {
                static_assert([] -> bool {
                        // A pattern, not a mutation: ~0ULL masks to the width, which at the zero width is no position.
                        auto const bs = std::bitset<N>(~0ULL);
                        auto const c  = T(bs);
                        return c.size() == bs.count() and static_cast<std::bitset<N>>(c) == bs;
                }());
        }
}

// A constant set read by another constant's initializer, as a board's squares fill its move tables at compile time.
inline constexpr auto board_squares      = fixed_set_of<std::uint64_t, 50>{0, 7, 49};
inline constexpr auto board_square_count = [] -> std::size_t {
        auto count = 0UZ;
        for ([[maybe_unused]] auto const square : board_squares) {
                ++count;
        }
        return count;
}();

BOOST_AUTO_TEST_CASE(AnInlineConstantIteratesAtCompileTime)
{
        static_assert(board_square_count == 3UZ);
}

// Explicit both ways, not because either could fail: a reader picks the reading rather than a conversion picking it.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheConversionsAreExplicitBothWays, T, Types)
{
        constexpr auto N = T().max_size();
        // Guarded on the constructor rather than the concept, so this asks the public question and not the detail one.
        if constexpr (std::is_constructible_v<T, std::bitset<N>>) {
                static_assert(not std::is_convertible_v<std::bitset<N>, T>);
                static_assert(std::is_constructible_v<std::bitset<N>, T>);
                static_assert(not std::is_convertible_v<T, std::bitset<N>>);
        }
}

// Any other width is no conversion rather than a narrower one, so a mismatch does not compile.
BOOST_AUTO_TEST_CASE_TEMPLATE(AnyOtherWidthIsNoConversionAtAll, T, Types)
{
        constexpr auto N = T().max_size();
        if constexpr (std::is_constructible_v<T, std::bitset<N>>) {
                static_assert(not std::is_constructible_v<T, std::bitset<N + 1UZ>>);
                if constexpr (N > 1UZ) {
                        static_assert(not std::is_constructible_v<T, std::bitset<N - 1UZ>>);
                }
        }
}

// The two conversions are named by a concept and not by std::bitset, and an unsigned integer proves nothing.
BOOST_AUTO_TEST_CASE_TEMPLATE(AnUnsignedIntegerIsAFieldOfBitsToo, T, Types)
{
        constexpr auto N = T().max_size();
        if constexpr (std::is_constructible_v<T, std::uint64_t>) {
                // Every position and none, said without a shift: 1ULL << N still compiles at sixty-four (MSVC's C4293).
                constexpr auto all = std::bitset<N>().flip().to_ullong();
                auto const full    = T(all);
                BOOST_CHECK_EQUAL(full.size(), N);
                BOOST_CHECK(static_cast<std::uint64_t>(full) == all);

                auto const none = T(std::uint64_t{});
                BOOST_CHECK_EQUAL(none.size(), 0UZ);
                BOOST_CHECK(static_cast<std::uint64_t>(none) == 0ULL);

                static_assert(not std::is_convertible_v<std::uint64_t, T>);
                static_assert(not std::is_convertible_v<T, std::uint64_t>);
        }
}

// Raw blocks cross on the same rule and the block width is free, the byte being the common ground.
BOOST_AUTO_TEST_CASE(RawBlocksCrossOnTheSameRule)
{
        constexpr auto N = 256UZ;
        using Set        = xstd::bit_fixed_set<N>;
        using Wide       = std::array<std::uint64_t, 4>;
        using Narrow     = std::array<std::uint32_t, 8>;

        auto const blocks = Wide{0x0123'4567'89AB'CDEFULL, 1ULL, 0ULL, 0x8000'0000'0000'0000ULL};
        auto const s      = Set(xstd::from_blocks, blocks);

        BOOST_CHECK(s.contains(0UZ));
        BOOST_CHECK(s.contains(64UZ));
        BOOST_CHECK(s.contains(N - 1UZ));
        BOOST_CHECK(xstd::bit_convert<Wide>(s) == blocks);

        // The same positions over a different block width.
        auto const narrow = xstd::bit_convert<Narrow>(s);
        BOOST_CHECK_EQUAL(narrow[0], 0x89AB'CDEFU);
        BOOST_CHECK_EQUAL(narrow[1], 0x0123'4567U);
        BOOST_CHECK_EQUAL(narrow[7], 0x8000'0000U);
        BOOST_CHECK(Set(xstd::from_blocks, narrow) == s);

        static_assert([] -> bool {
                auto const b = Wide{0xDEAD'BEEFULL, 0ULL, 0ULL, 0ULL};
                return xstd::bit_convert<Wide>(Set(xstd::from_blocks, b)) == b;
        }());

        // Too narrow is no exchange and wider is admitted; the door is the stronger question over is_constructible_v.
        static_assert(not test::exchanges_from_bits<Set, std::array<std::uint64_t, 3>>);
        static_assert(test::exchanges_from_bits<Set, std::array<std::uint64_t, 5>>);
        static_assert(test::exchanges_from_bits<Set, Wide> and test::converts_between<Set, Wide>);
        static_assert(test::exchanges_from_bits<Set, Narrow> and test::converts_between<Set, Narrow>);

        // And the unnamed door is closed, so a sequence of blocks does not read as the from_range spelling.
        static_assert(not std::is_constructible_v<Set, Wide>);
        static_assert(not std::is_constructible_v<Set, Narrow>);
}

// A mapping of its own closes the universe: keys 10 to 29 at positions 0 to 19, answering as std::set does.
BOOST_AUTO_TEST_CASE(AStrongIndexWithItsOwnMappingKeysItAsStdSetIsKeyed)
{
        using mapping = test::set::offset_mapping<10UZ, 20UZ>;
        using X       = xstd::basic_bit_fixed_set<test::set::strong_index, std::uint8_t, 20UZ, mapping>;
        static_assert(std::same_as<X::key_type, test::set::strong_index>);
        static_assert(std::same_as<X::key_mapping_type, mapping>);
        static_assert(std::same_as<std::iter_value_t<X::iterator>, test::set::strong_index>);
        static_assert(X::max_size() == 20UZ);

        test::set::agrees_with_std_set_of_strong_indices<X>({}, 10UZ, 30UZ);
        test::set::agrees_with_std_set_of_strong_indices<X>({10UZ, 17UZ, 18UZ, 29UZ}, 10UZ, 30UZ);
        test::set::agrees_with_std_set_of_strong_indices<X>({10UZ, 11UZ, 12UZ, 13UZ, 14UZ, 15UZ, 16UZ, 17UZ, 18UZ, 19UZ, 20UZ, 21UZ, 22UZ, 23UZ, 24UZ, 25UZ, 26UZ, 27UZ, 28UZ, 29UZ}, 10UZ, 30UZ);

#ifdef TEST_BYTES_ARE_POSITIONS
        // The positions are the keys less 10, which is what the blocks hold.
        auto const x = X({test::set::strong_index{.value = 10UZ}, test::set::strong_index{.value = 19UZ}});
        BOOST_CHECK(xstd::bit_convert<std::bitset<20>>(x) == std::bitset<20>(0x201ULL));
#endif
        BOOST_CHECK_THROW(static_cast<void>(X({test::set::strong_index{.value = 30UZ}})), std::out_of_range);
}

template<class X, class K>
constexpr bool meets_a_key = requires (X x, K k) { x |= k; } or requires (X x, K k) { x &= k; } or requires (X x, K k) { x ^= k; } or requires (X x, K k) { x -= k; } or requires (X x, K k) { x | k; } or requires (X x, K k) { k | x; };

// A strong index is one key, as an enumerator is: the operators with it are the unchecked doors and throw nothing.
BOOST_AUTO_TEST_CASE(AStrongIndexMeetsTheSetAsOneKey)
{
        using test::set::strong_index;
        using X = xstd::basic_bit_fixed_set<strong_index, std::uint8_t, 20UZ, test::set::offset_mapping<10UZ, 20UZ>>;
        auto x  = X();
        static_assert(noexcept(x |= strong_index{}) and noexcept(x ^= strong_index{}) and noexcept(x -= strong_index{}) and noexcept(x &= strong_index{}));
        static_assert(noexcept(x | strong_index{}) and noexcept(strong_index{} ^ x) and noexcept(x - strong_index{}) and noexcept(strong_index{} & x));
        static_assert(not noexcept(x.insert(strong_index{.value = 10UZ})));

        x |= strong_index{.value = 12UZ};
        x ^= strong_index{.value = 29UZ};
        x |= strong_index{.value = 17UZ};
        x -= strong_index{.value = 12UZ};
        BOOST_CHECK(x == X({strong_index{.value = 17UZ}, strong_index{.value = 29UZ}}));
        BOOST_CHECK((x ^ strong_index{.value = 29UZ}) == X({strong_index{.value = 17UZ}}));
        BOOST_CHECK((strong_index{.value = 10UZ} - x) == X({strong_index{.value = 10UZ}}));
        x &= strong_index{.value = 17UZ};
        BOOST_CHECK(x == X({strong_index{.value = 17UZ}}));

        // A braced list on the right is the one key it names, whichever overload takes it.
        x |= {12UZ};
        BOOST_CHECK(x == X({strong_index{.value = 12UZ}, strong_index{.value = 17UZ}}));
}

// An integer key could pass for a mask, as a std::bitset user writes one, so a set of integers meets no key as a set.
BOOST_AUTO_TEST_CASE(AnIntegerKeyMeetsNoSetAsOneKey)
{
        static_assert(not meets_a_key<xstd::bit_fixed_set<8>, std::size_t>);
        static_assert(not meets_a_key<xstd::bit_fixed_set<8>, int>);
        static_assert(meets_a_key<xstd::basic_bit_fixed_set<test::set::strong_index, std::uint8_t, 20UZ, test::set::offset_mapping<10UZ, 20UZ>>, test::set::strong_index>);
        BOOST_CHECK(true);
}

// The subscript is the unchecked lookup: inside the width it reads what contains reads, and it throws nothing.
BOOST_AUTO_TEST_CASE(TheSubscriptReadsWhatContainsReads)
{
        auto const s = xstd::bit_fixed_set<100>({3UZ, 64UZ, 99UZ});
        static_assert(noexcept(s[0UZ]));
        static_assert(std::same_as<decltype(s[0UZ]), bool>);
        for (auto const i : std::views::iota(0UZ, xstd::bit_fixed_set<100>::max_size())) {
                BOOST_CHECK_EQUAL(s[i], s.contains(i));
        }
}

BOOST_AUTO_TEST_SUITE_END()
