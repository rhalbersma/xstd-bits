//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#include <test/array_storage.hpp>                     // array_storage
#include <test/block_types.hpp>                       // block_types, digits_v, graded_extents
#include <test/uint128.hpp>                           // IWYU pragma: keep; TEST_HAS_UINT128, uint128
#include <xstd/bits/bit_ranges/from_blocks.hpp>       // from_blocks
#include <xstd/bits/detail/bit_block_container.hpp>   // bit_block_container
#include <xstd/bits/detail/blit.hpp>                  // rotate_bools
#include <xstd/bits/detail/comparisons.hpp>           // set_equal, three_way
#include <xstd/bits/detail/inplace_blocks.hpp>        // inplace_blocks
#include <xstd/bits/detail/owned_bit_blocks.hpp>      // owned_bit_blocks
#include <xstd/bits/detail/ownership.hpp>             // sequence_reading_tag, set_reading_tag
#include <xstd/bits/detail/range_const_reference.hpp> // fallback::range_const_reference_t, range_const_reference_t
#include <xstd/ints/memory.hpp>                       // align_up
#include <boost/test/unit_test.hpp>                   // BOOST_CHECK_EQUAL, BOOST_CHECK_LE, BOOST_CHECK_LT, BOOST_CHECK_THROW, BOOST_AUTO_TEST_CASE, BOOST_AUTO_TEST_CASE_TEMPLATE, BOOST_AUTO_TEST_SUITE, BOOST_AUTO_TEST_SUITE_END
#include <algorithm>                                  // all_of, any_of, count, lexicographical_compare_three_way, max, min, reverse
#include <array>                                      // array
#include <bit>                                        // popcount
#include <bitset>                                     // bitset
#include <compare>                                    // strong_ordering
#include <concepts>                                   // same_as
#include <cstddef>                                    // ptrdiff_t, size_t
#include <cstdint>                                    // uint32_t, uint64_t, uint8_t
#include <functional>                                 // greater, identity, logical_and, logical_or, not_equal_to
#include <initializer_list>                           // initializer_list
#include <limits>                                     // numeric_limits
#include <memory>                                     // addressof, allocator
#include <new>                                        // bad_alloc
#include <ranges>                                     // begin, iota, range_const_reference_t, size, transform
#include <span>                                       // dynamic_extent
#include <stdexcept>                                  // length_error
#include <tuple>                                      // get, tuple
#include <type_traits>                                // is_nothrow_move_assignable_v, is_nothrow_move_constructible_v, is_trivially_*
#include <utility>                                    // declval, move, pair
#include <vector>                                     // vector
#include <version>                                    // IWYU pragma: keep; __cpp_lib_ranges_as_const

BOOST_AUTO_TEST_SUITE(BitBlockContainer)

namespace {

// std::vector<bool> is the reference reading: one bool per bit, no packing, no invariant to get wrong.
using model = std::vector<bool>;

// Bit i takes bit (i + s) % size(), as std::ranges::rotate to begin() + s % size(); width zero is left alone.
template<class BB>
constexpr auto turn_by(BB& b, std::size_t s) noexcept
        -> void
{
        if (auto const width = b.size(); width != 0UZ) {
                xstd::bits::detail::rotate_bools(b, 0UZ, s % std::ranges::max(width, 1UZ), width); // the guard alone draws C4724 at width zero
        }
}

template<class BB>
auto reference(BB const& b)
        -> model
{
        auto m = model(b.size());
        for (auto const i : std::views::iota(0UZ, b.size())) {
                m[i] = b.test(i);
        }
        return m;
}

// One family of checks per member, disagreements counted rather than asserted.
template<class BB>
class checker
{
        BB const& m_x;
        BB const& m_y;
        model m_mx                = reference(m_x);
        model m_my                = reference(m_y);
        std::size_t m_n           = m_x.size();
        std::size_t m_cardinality = static_cast<std::size_t>(std::ranges::count(m_mx, true));
        int& m_disagreements;

        // Two scratch objects by reference: copies per check trip three GCC diagnostics.
        BB& m_a;
        BB& m_b;

        auto fresh_x()
                -> BB&
        {
                m_a = m_x;
                return m_a;
        }

        auto fresh_y()
                -> BB&
        {
                m_b = m_y;
                return m_b;
        }

        // The two sites where a comparison becomes a count, so the cast is not thirty.
        auto disagree(bool ours, bool theirs)
                -> void
        {
                m_disagreements += static_cast<int>(ours != theirs);
        }

        auto unequal(std::size_t ours, std::size_t theirs)
                -> void
        {
                m_disagreements += static_cast<int>(ours != theirs);
        }

        // Position by position against a model of what the operation should have left, and the count beside them.
        auto same(model const& m, BB const& got)
                -> void
        {
                for (auto const i : std::views::iota(0UZ, m_n)) {
                        disagree(got.test(i), m[i]);
                }
                unequal(got.count(), static_cast<std::size_t>(std::ranges::count(m, true)));
        }

public:
        checker(BB const& x, BB const& y, BB& a, BB& b, int& disagreements)
                : m_x(x)
                , m_y(y)
                , m_disagreements(disagreements)
                , m_a(a)
                , m_b(b)
        {}

        auto width()
                -> void
        {
                unequal(m_x.count(), m_cardinality);
                disagree(m_x.any(), m_cardinality != 0);
                disagree(m_x.none(), m_cardinality == 0);
                disagree(m_x.all(), m_cardinality == m_n);
                disagree(m_x == m_y, m_mx == m_my);
        }

        // The scans that take a non-empty set: each end.
        auto ends()
                -> void
        {
                if (m_cardinality != 0) {
                        auto front = 0UZ;
                        while (not m_mx[front]) {
                                ++front;
                        }
                        auto back = m_n - 1;
                        while (not m_mx[back]) {
                                --back;
                        }
                        unequal(m_x.find_front(), front);
                        unequal(m_x.find_back(), back);
                        unequal(m_x.exclusive_find_prev(m_n), back);
                }
        }

        // The total scans: total_find_prev, find_first and exclusive_find_next.
        auto scans()
                -> void
        {
                // The total backward scan over its whole domain: size() where nothing lies below, n == 0 included.
                for (auto const i : std::views::iota(0UZ, m_n + 1UZ)) {
                        auto below = m_n;
                        auto j     = i;
                        while (j-- > 0) {
                                if (m_mx[j]) {
                                        below = j;
                                        break;
                                }
                        }
                        unequal(m_x.total_find_prev(i), below);
                }

                auto first = 0UZ;
                while (first < m_n and not m_mx[first]) {
                        ++first;
                }
                unequal(m_x.find_first(), first);

                for (auto const i : std::views::iota(0UZ, m_n)) {
                        auto next = i + 1;
                        while (next < m_n and not m_mx[next]) {
                                ++next;
                        }
                        unequal(m_x.exclusive_find_next(i), next);
                }

                // The primitive, checked over its whole domain, n == size() included.
                for (auto const i : std::views::iota(0UZ, m_n + 1UZ)) {
                        auto bound = i;
                        while (bound < m_n and not m_mx[bound]) {
                                ++bound;
                        }
                        unequal(m_x.inclusive_find_next(i), bound);
                }
                for (auto i = 1UZ; i <= m_n and m_cardinality != 0; ++i) {
                        auto j = i;
                        while (j-- > 0) {
                                if (m_mx[j]) {
                                        unequal(m_x.exclusive_find_prev(i), j);
                                        break;
                                }
                        }
                }
        }

        // Where the block-at-a-time shortcuts live.
        auto relational()
                -> void
        {
                auto differs = false;
                for (auto const i : std::views::iota(0UZ, m_n)) {
                        differs = differs or (m_mx[i] != m_my[i]);
                }
                disagree(set_equal(m_x, m_y), not differs);
        }

        // On packed bits the set and pointwise sequence operations are one instruction, so one model answers both.
        auto bitwise()
                -> void
        {
                {
                        auto& a = fresh_x();
                        a &= m_y;
                        auto m = model(m_n);
                        for (auto const i : std::views::iota(0UZ, m_n)) {
                                m[i] = m_mx[i] and m_my[i];
                        }
                        same(m, a);
                }
                {
                        auto& a = fresh_x();
                        a |= m_y;
                        auto m = model(m_n);
                        for (auto const i : std::views::iota(0UZ, m_n)) {
                                m[i] = m_mx[i] or m_my[i];
                        }
                        same(m, a);
                }
                {
                        auto& a = fresh_x();
                        a ^= m_y;
                        auto m = model(m_n);
                        for (auto const i : std::views::iota(0UZ, m_n)) {
                                m[i] = m_mx[i] != m_my[i];
                        }
                        same(m, a);
                }
                {
                        auto& a = fresh_x();
                        a -= m_y;
                        auto m = model(m_n);
                        for (auto const i : std::views::iota(0UZ, m_n)) {
                                m[i] = m_mx[i] and not m_my[i];
                        }
                        same(m, a);
                }
        }

        auto shifts()
                -> void
        {
                for (auto const s : std::views::iota(0UZ, m_n)) {
                        {
                                auto& a = fresh_x();
                                a <<= s;
                                auto m = model(m_n);
                                for (auto const i : std::views::iota(s, m_n)) {
                                        m[i] = m_mx[i - s];
                                }
                                same(m, a);
                        }
                        {
                                auto& a = fresh_x();
                                a >>= s;
                                auto m = model(m_n);
                                for (auto const i : std::views::iota(0UZ, m_n - s)) {
                                        m[i] = m_mx[i + s];
                                }
                                same(m, a);
                        }
                }
        }

        // rotate and reverse against the algorithms: turns in [0, 2 size()], past 64 bits those near a multiple of 16.
        auto permutations()
                -> void
        {
                for (auto const s : std::views::iota(0UZ, (2UZ * m_n) + 1UZ)) {
                        if (m_n <= 64UZ or (s + 1UZ) % 16UZ <= 2UZ) {
                                turn(s);
                        }
                }
                turn(std::numeric_limits<std::size_t>::max());

                auto& a = fresh_x();
                a.reverse();
                auto m = m_mx;
                std::ranges::reverse(m);
                same(m, a);
                unequal(a.count(), m_cardinality);
        }

        // The count is the padding's check: a bit left above the width would be counted.
        auto turn(std::size_t s)
                -> void
        {
                auto const by = m_n == 0UZ ? 0UZ : s % m_n;
                // By index, not std::ranges::rotate, which loses a vector<bool> bit under libstdc++ 15: GCC PR 121913.
                auto turned = model(m_n);
                for (auto const i : std::views::iota(0UZ, m_n)) {
                        turned[i] = m_mx[(i + by) % m_n];
                }
                auto& a = fresh_x();
                turn_by(a, s);
                same(turned, a);
                unequal(a.count(), m_cardinality);
                turn_by(a, m_n - by);
                same(m_mx, a);
        }

        // One method apiece: combined, GCC 15 at -O3 reports a free-nonheap-object that is not there.
        auto whole_set()
                -> void
        {
                auto& a = fresh_x();
                a.set();
                disagree(a.all(), true);
                unequal(a.count(), m_n);
        }

        auto whole_reset()
                -> void
        {
                auto& a = fresh_x();
                a.reset();
                disagree(a.none(), true);
                unequal(a.count(), 0UZ);
        }

        auto whole_flip()
                -> void
        {
                auto& a = fresh_x();
                a.flip();
                unequal(a.count(), m_n - m_cardinality);
                for (auto const i : std::views::iota(0UZ, m_n)) {
                        disagree(a.test(i), not m_mx[i]);
                }
        }

        auto whole_swap()
                -> void
        {
                auto& a = fresh_x();
                auto& b = fresh_y();
                swap(a, b);
                disagree(a == m_y, true);
                disagree(b == m_x, true);
        }

        // Per bit, including the two that report whether the bit was already there.
        auto positions()
                -> void
        {
                for (auto const i : std::views::iota(0UZ, m_n)) {
                        // The count after writing position i: the others' bits, and whatever i holds now.
                        auto const others = m_cardinality - static_cast<std::size_t>(m_mx[i]);
                        {
                                auto& a = fresh_x();
                                a.set(i);
                                disagree(a.test(i), true);
                                unequal(a.count(), others + 1UZ);
                        }
                        {
                                auto& a = fresh_x();
                                a.reset(i);
                                disagree(a.test(i), false);
                                unequal(a.count(), others);
                        }
                        {
                                auto& a = fresh_x();
                                a.flip(i);
                                disagree(a.test(i), not m_mx[i]);
                                unequal(a.count(), others + static_cast<std::size_t>(not m_mx[i]));
                        }
                        {
                                auto& a = fresh_x();
                                disagree(a.insert(i), not m_mx[i]);
                                disagree(a.test(i), true);
                                unequal(a.count(), others + 1UZ);
                        }
                        {
                                auto& a = fresh_x();
                                disagree(a.erase(i), m_mx[i]);
                                disagree(a.test(i), false);
                                unequal(a.count(), others);
                        }
                }
        }

        // Writing blocks back is the identity, and all-ones must stop at size(): the unused-tail invariant.
        auto blocks()
                -> void
        {
                disagree(m_x.num_blocks() * BB::bits_per_block >= m_n, true);

                {
                        auto& a = fresh_x();
                        for (auto const i : std::views::iota(0UZ, m_x.num_blocks())) {
                                a[i] = m_x[i];
                        }
                        a.erase_unused();
                        a.settle();
                        disagree(a == m_x, true);
                }
                {
                        auto& a = fresh_x();
                        for (auto const i : std::views::iota(0UZ, m_x.num_blocks())) {
                                a[i] = static_cast<BB::block_type>(-1);
                        }
                        // The writer restores both invariants, which the reference hands it rather than doing itself.
                        a.erase_unused();
                        a.settle();
                        disagree(a.all(), true);
                        unequal(a.count(), m_n);
                }
        }
};

template<class BB>
auto check_ops(BB const& x, BB const& y, int& disagreements)
        -> void
{
        auto a = x;
        auto b = y;
        auto c = checker<BB>(x, y, a, b, disagreements);
        c.width();
        c.ends();
        c.scans();
        c.relational();
        c.bitwise();
        c.shifts();
        c.permutations();
        c.whole_set();
        c.whole_reset();
        c.whole_flip();
        c.whole_swap();
        c.positions();
        c.blocks();
}

// Seven patterns, every pair landing on both sides of each branch.

template<class BB>
auto sweep(BB const& empty)
        -> int
{
        auto const n = empty.size();

        auto values = std::vector<BB>();
        // views::iota, not i < n: at width zero that folds to a comparison against zero.
        auto const push = [&](auto fill) -> void {
                auto b = empty;
                for (auto const i : std::views::iota(0UZ, n)) {
                        if (fill(i)) {
                                b.set(i);
                        }
                }
                values.push_back(b);
        };
        // Captured by reference: a static width folds these to constants.
        push([&](std::size_t) -> bool { return false; });
        push([&](std::size_t) -> bool { return true; });
        push([&](std::size_t i) -> bool { return i % 2 == 0; });
        push([&](std::size_t i) -> bool { return i % 3 == 0; });
        push([&](std::size_t i) -> bool { return i == 0 or i + 1 == n; });
        push([&](std::size_t i) -> bool { return i + 1 == n; });
        push([&](std::size_t i) -> bool { return (i / BB::bits_per_block) + 1UZ < empty.num_blocks(); });

        auto disagreements = 0;
        for (auto const& x : values) {
                for (auto const& y : values) {
                        check_ops(x, y, disagreements);
                }
        }
        return disagreements;
}

// Named rather than immediately-invoked lambdas, so nothing leans on P1102 for no reason.
constexpr auto a_static_width_is_constexpr()
        -> bool
{
        auto b = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 2>, 9>();
        b.set(8);
        return b.count() == 1 and b.find_first() == 8;
}

constexpr auto a_run_time_width_is_constexpr()
        -> bool
{
        auto b = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>(9);
        b.set(8);
        return b.count() == 1 and b.find_first() == 8;
}

// Bit 8 of nine turned on to 1, then with bit 0 reversed onto 7 and 8, then turned back by more than a whole turn.
template<class BB>
constexpr auto it_permutes(BB b)
        -> bool
{
        b.set(8);
        turn_by(b, 7UZ);
        auto const turned = b.test(1) and b.count() == 1;
        b.set(0);
        b.reverse();
        auto const reversed = b.test(7) and b.test(8) and b.count() == 2;
        turn_by(b, 16UZ);
        return turned and reversed and b.test(0) and b.test(1) and b.count() == 2;
}

} // namespace

// Both shipped vehicles satisfy owned_bit_blocks: growth is detected where it exists, never required.
BOOST_AUTO_TEST_CASE(ItsStorageIsAContiguousSizedRangeOfUnsignedIntegers)
{
        static_assert(xstd::bits::detail::owned_bit_blocks<std::array<std::uint8_t, 4>>);
        static_assert(xstd::bits::detail::owned_bit_blocks<std::vector<std::uint64_t>>);

        static_assert(not xstd::bits::detail::owned_bit_blocks<std::vector<bool>>); // not a contiguous range
        static_assert(not xstd::bits::detail::owned_bit_blocks<std::vector<int>>);  // nor unsigned integers

        // The element clause is unsigned_integer, not bit_mask: the <bit> intrinsics want the narrower.
        static_assert(not xstd::bits::detail::owned_bit_blocks<std::array<std::bitset<64>, 4>>);
}

// The vehicle is the bit_block_container_type, const or not, and never the blocks it holds, though they are storage.
BOOST_AUTO_TEST_CASE(OnlyTheVehicleIsABitBlockContainer)
{
        using blocks_type = std::vector<std::uint64_t>;
        static_assert(xstd::bits::detail::bit_block_container_type<xstd::bits::detail::bit_block_container<blocks_type>>);
        static_assert(xstd::bits::detail::bit_block_container_type<xstd::bits::detail::bit_block_container<blocks_type> const>);
        static_assert(not xstd::bits::detail::bit_block_container_type<blocks_type>);
}

// The const subscript against P2278R4's range_const_reference_t: wherever both arms exist they must agree.
BOOST_AUTO_TEST_CASE(TheConstReferenceIsP2278s)
{
#ifdef __cpp_lib_ranges_as_const

        static_assert(std::same_as<xstd::bits::detail::fallback::range_const_reference_t<std::array<std::uint8_t, 4>>, std::ranges::range_const_reference_t<std::array<std::uint8_t, 4>>>);
        static_assert(std::same_as<xstd::bits::detail::fallback::range_const_reference_t<std::vector<std::uint64_t>>, std::ranges::range_const_reference_t<std::vector<std::uint64_t>>>);
        static_assert(std::same_as<xstd::bits::detail::fallback::range_const_reference_t<std::vector<bool>>, std::ranges::range_const_reference_t<std::vector<bool>>>);

#endif

        // What the clause buys: no blocks are writable through a const bit_block_container.
        static_assert(std::same_as<xstd::bits::detail::range_const_reference_t<std::array<std::uint8_t, 4>>, std::uint8_t const&>);
        static_assert(std::same_as<xstd::bits::detail::range_const_reference_t<std::vector<std::uint64_t>>, std::uint64_t const&>);

        // Transcribed, not approximated: a conditional_t over is_const says bool const& where the paper says bool.
        static_assert(std::same_as<xstd::bits::detail::fallback::range_const_reference_t<std::vector<bool>>, bool>);
}

// The three members the readings call: insert(n) is partial where growing_insert(n) is total.
BOOST_AUTO_TEST_CASE(TheTotalInsertGrowsWhereThePartialOneAsserts)
{
        using A = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 2>, 10>;
        using V = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;

        // The width as a type, dynamic_extent where there is none.
        static_assert(A::extent == 10UZ);
        static_assert(V::extent == std::dynamic_extent);

        auto a = A();
        BOOST_CHECK(not a.test(3));
        a.assign(3, true);
        BOOST_CHECK(a.test(3));
        a.assign(3, false);
        BOOST_CHECK(not a.test(3));
        a.fill(true);
        BOOST_CHECK(a.all());
        a.fill(false);
        BOOST_CHECK(a.none());

        // In range, a static width has nowhere to grow and the total form answers as the partial one does.
        BOOST_CHECK(a.growing_insert(4));
        BOOST_CHECK(not a.growing_insert(4));
        BOOST_CHECK_EQUAL(a.size(), 10UZ);

        // Past the end, a run-time width grows to admit the position, and the bit is new by construction.
        auto v = V();
        BOOST_CHECK_EQUAL(v.size(), 0UZ);
        BOOST_CHECK(v.growing_insert(7));
        BOOST_CHECK_EQUAL(v.size(), 8UZ);
        BOOST_CHECK(v.test(7));
        BOOST_CHECK_EQUAL(v.count(), 1UZ);

        // Already there, so no growth and no newness.
        BOOST_CHECK(not v.growing_insert(7));
        BOOST_CHECK_EQUAL(v.size(), 8UZ);

        // And growing leaves the bits below it alone.
        BOOST_CHECK(v.growing_insert(20));
        BOOST_CHECK_EQUAL(v.size(), 21UZ);
        BOOST_CHECK(v.test(7) and v.test(20));
        BOOST_CHECK_EQUAL(v.count(), 2UZ);
}

// The semantic half a concept cannot check: a[i] is *(begin(a) + i), the same object and not merely an equal one.
template<xstd::bits::detail::owned_bit_blocks Blocks>
constexpr auto subscript_agrees_with_iteration(Blocks blocks) noexcept
        -> bool
{
        // The index is the range's difference_type; subscript takes size_type, which is the one cast.
        for (auto const i : std::views::iota(std::ranges::range_difference_t<Blocks>{}, std::ranges::ssize(blocks))) {
                if (std::addressof(blocks[static_cast<Blocks::size_type>(i)]) != std::addressof(*(std::ranges::begin(blocks) + i))) {
                        return false;
                }
        }
        return true;
}

BOOST_AUTO_TEST_CASE(ItsStorageSubscriptIsIterationAtTheSameAddress)
{
        static_assert(subscript_agrees_with_iteration(std::array<std::uint8_t, 4>{1, 2, 3, 4}));
        static_assert(subscript_agrees_with_iteration(std::vector<std::uint64_t>{1, 2, 3, 4}));
        BOOST_CHECK(subscript_agrees_with_iteration(std::vector<std::uint64_t>{1, 2, 3, 4}));
}

// ranges::swap finds a free swap by ADL and a member never, so this storage needs the free one too.
namespace {

int g_storage_swaps = 0;
int g_storage_moves = 0;

// A storage satisfying owned_bit_blocks whose swap and moves are distinguishable.
struct counting_blocks
{
        using size_type = std::size_t;

        std::array<std::uint64_t, 4> m_data{};

        // The move operations are counted rather than used: the free swap is what should be called.
        counting_blocks()                                                           = default;
        [[maybe_unused]] counting_blocks(counting_blocks const&)                    = default;
        [[maybe_unused]] auto operator=(counting_blocks const&) -> counting_blocks& = default;

        [[maybe_unused]] counting_blocks(counting_blocks&& other) noexcept
                : m_data(other.m_data)
        {
                ++g_storage_moves;
        }

        [[maybe_unused]] auto operator=(counting_blocks&& other) noexcept
                -> counting_blocks&
        {
                m_data = other.m_data;
                ++g_storage_moves;
                return *this;
        }

        [[maybe_unused]] ~counting_blocks() = default;

        [[nodiscard, maybe_unused]] auto begin()
                -> std::uint64_t*
        {
                return m_data.data();
        }

        [[nodiscard, maybe_unused]] auto begin() const
                -> std::uint64_t const*
        {
                return m_data.data();
        }

        [[nodiscard, maybe_unused]] auto end()
                -> std::uint64_t*
        {
                return m_data.data() + m_data.size();
        }

        [[nodiscard, maybe_unused]] auto end() const
                -> std::uint64_t const*
        {
                return m_data.data() + m_data.size();
        }

        [[nodiscard, maybe_unused]] auto size() const
                -> std::size_t
        {
                return m_data.size();
        }

        [[nodiscard, maybe_unused]] auto operator[](size_type n)
                -> std::uint64_t&
        {
                return m_data[n];
        }

        [[nodiscard, maybe_unused]] auto operator[](size_type n) const
                -> std::uint64_t const&
        {
                return m_data[n];
        }

        [[maybe_unused]] auto operator==(counting_blocks const&) const -> bool = default;

        friend auto swap(counting_blocks& x, counting_blocks& y) noexcept
                -> void
        {
                ++g_storage_swaps;
                x.m_data.swap(y.m_data);
        }
};

} // namespace

BOOST_AUTO_TEST_CASE(ItsSwapIsReachedThroughAdlAndNotTheMoveFallback)
{
        using bits = xstd::bits::detail::bit_block_container<counting_blocks, 256>;

        auto a = bits();
        auto b = bits();

        g_storage_swaps = 0;
        g_storage_moves = 0;
        a.swap(b);
        BOOST_CHECK_EQUAL(g_storage_swaps, 1); // the member, which does the exchange
        BOOST_CHECK_EQUAL(g_storage_moves, 0);

        g_storage_swaps = 0;
        g_storage_moves = 0;
        swap(a, b);
        BOOST_CHECK_EQUAL(g_storage_swaps, 1); // the hidden friend, which forwards to it
        BOOST_CHECK_EQUAL(g_storage_moves, 0);

        g_storage_swaps = 0;
        g_storage_moves = 0;
        std::ranges::swap(a, b);               // and what every adaptor actually calls, reaching the friend by ADL
        BOOST_CHECK_EQUAL(g_storage_swaps, 1); // 0 swaps and 3 moves before the free swap existed
        BOOST_CHECK_EQUAL(g_storage_moves, 0);
}

// A compile-time width costs nothing: the absent size member takes no storage.
BOOST_AUTO_TEST_CASE(AStaticWidthAddsNothingToItsBlocks)
{
        static_assert(sizeof(xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 1>, 64>) == sizeof(std::array<std::uint64_t, 1>));
        static_assert(sizeof(xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 17>, 129>) == sizeof(std::array<std::uint8_t, 17>));
        static_assert(sizeof(xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 1>, 0>) == sizeof(std::array<std::uint8_t, 1>));

        static_assert(xstd::bits::detail::bit_block_container<std::array<std::size_t, 1>, 64>::has_static_size);
        static_assert(not xstd::bits::detail::bit_block_container<std::vector<std::size_t>>::has_static_size);
}

// As std::array: trivially default-constructible, so T() zeroes the blocks, in GCC's constant evaluator too.
BOOST_AUTO_TEST_CASE(AStaticWidthIsTriviallyDefaultConstructible)
{
        using aligned = xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 2>, 128>;
        using padded  = xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 2>, 100>;
        static_assert(std::is_trivially_default_constructible_v<aligned> and std::is_trivially_default_constructible_v<padded>);
        static_assert(not std::is_trivially_default_constructible_v<xstd::bits::detail::bit_block_container<std::vector<std::uint64_t>>>);
        static_assert(aligned().none() and padded().none());
        BOOST_CHECK(padded().none());
}

// Both widths permute in a constant expression, the run-time one over C++20 constexpr allocation.
BOOST_AUTO_TEST_CASE(BothWidthsPermuteAtCompileTime)
{
        static_assert(it_permutes(xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 2>, 9>()));
        static_assert(it_permutes(xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>(9)));
}

// Both widths in a constant expression; the run-time one needs C++20 constexpr allocation.
BOOST_AUTO_TEST_CASE(BothWidthsAreUsableAtCompileTime)
{
        static_assert(a_static_width_is_constexpr());
        static_assert(a_run_time_width_is_constexpr());
}

// The static width at every extent instantiated; the three owners hold this same storage.
BOOST_AUTO_TEST_CASE_TEMPLATE(AStaticWidthAgreesWithTheModel, T, test::graded_extents<test::array_storage>)
{
        BOOST_CHECK_EQUAL(sweep(T()), 0);
}

// The run-time width, at the same grading: within one block, and across boundaries either side.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARunTimeWidthAgreesWithTheModel, Block, test::block_types)
{
        using T          = xstd::bits::detail::bit_block_container<std::vector<Block>>;
        constexpr auto D = test::digits_v<Block>;

        auto disagreements = 0;
        for (auto const n : {0UZ, 1UZ, D - 1, D, D + 1, (2 * D) - 1, 2 * D, (2 * D) + 1, 3 * D, (3 * D) + 1}) {
                disagreements += sweep(T(n));
        }
        BOOST_CHECK_EQUAL(disagreements, 0);
}

// Two run-time widths share a type, so == must answer a pair a static width can never form.
BOOST_AUTO_TEST_CASE(RunTimeWidthsOfDifferentSizeAreNotEqual)
{
        using T = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;

        BOOST_CHECK(T(8) != T(9));
        BOOST_CHECK(T(8) == T(8));

        auto x = T(9);
        auto y = T(9);
        x.set(0);
        BOOST_CHECK(x != y);
        y.set(0);
        BOOST_CHECK(x == y);
}

// A zero width owns no blocks, and every operation answers for the empty width without reading one.
BOOST_AUTO_TEST_CASE(AZeroWidthOwnsNoBlocksAndReadsEmpty)
{
        auto const b = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>(0);

        BOOST_CHECK_EQUAL(b.size(), 0UZ);
        BOOST_CHECK_EQUAL(b.num_blocks(), 0UZ);
        BOOST_CHECK(b.blocks().empty());
        BOOST_CHECK_EQUAL(b.count(), 0UZ);
        BOOST_CHECK(b.none());
        BOOST_CHECK(b.all()); // vacuously, as std::bitset<0>::all() is
        BOOST_CHECK(not b.any());
}

// Setting and flipping every position of no positions writes nothing, and grows nothing.
BOOST_AUTO_TEST_CASE(AZeroWidthHasNothingToSetOrFlip)
{
        auto b = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>(0);

        b.set();
        BOOST_CHECK(b.none());
        b.flip();
        BOOST_CHECK(b.none());
        BOOST_CHECK_EQUAL(b.num_blocks(), 0UZ);
}

// Default-constructed is zero-width and block-less, as std::vector<bool> is.
BOOST_AUTO_TEST_CASE(ADefaultConstructedRunTimeWidthIsZeroWidthWithNoBlocks)
{
        auto const b = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>();

        BOOST_CHECK_EQUAL(b.size(), 0UZ);
        BOOST_CHECK_EQUAL(b.num_blocks(), 0UZ);
        BOOST_CHECK(b == xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>(0));
}

namespace {

// A run-time width built from the model, so equality doubles as the invariant check: a dirty tail differs.
template<class T>
[[nodiscard]] auto from_model(model const& m)
        -> T
{
        auto b = T(m.size());
        for (auto const i : std::views::iota(0UZ, m.size())) {
                if (m[i]) {
                        b.set(i);
                }
        }
        return b;
}

// Two in three set, so both fill values and every block boundary change something.
[[nodiscard]] auto patterned(std::size_t n)
        -> model
{
        auto m = model(n);
        for (auto const i : std::views::iota(0UZ, n)) {
                m[i] = i % 3 != 1;
        }
        return m;
}

// The same grading the static sweep uses: within one block, and across boundaries either side.
template<class Block>
[[nodiscard]] constexpr auto graded_widths()
        -> std::array<std::size_t, 10>
{
        constexpr auto D = test::digits_v<Block>;
        return {0UZ, 1UZ, D - 1, D, D + 1, (2 * D) - 1, 2 * D, (2 * D) + 1, 3 * D, (3 * D) + 1};
}

template<class Block>
[[nodiscard]] constexpr auto blocks_for(std::size_t n)
        -> std::size_t
{
        constexpr auto D = test::digits_v<Block>;
        return (n + D - 1) / D;
}

// What append(block) should do to the model: the block's bits, least significant first.
template<class Block>
auto append_to(model& m, Block value)
        -> void
{
        for (auto const i : std::views::iota(0UZ, test::digits_v<Block>)) {
                // Cast back before the mask: a shifted narrow block is an int to bugprone-signed-bitwise.
                m.push_back((static_cast<Block>(value >> i) & Block{1}) != Block{0});
        }
}

// Alternating pairs of bits, so a split at any offset lands ones on both sides.
template<class X>
constexpr bool can_resize = requires (X& x) { x.resize(1UZ); x.resize(1UZ, true); };

template<class X>
constexpr bool can_push_pop = requires (X& x) { x.push_back(true); x.pop_back(); };

template<class X>
constexpr bool can_append = requires (X& x) { x.append(x[0UZ]); };

template<class X>
constexpr bool can_clear = requires (X& x) { x.clear(); };

template<class X>
constexpr bool can_reserve = requires (X& x) { x.reserve(1UZ); x.shrink_to_fit(); };

template<class X>
constexpr bool has_capacity = requires (X const& x) { x.capacity(); };

template<class Block>
[[nodiscard]] constexpr auto striped()
        -> Block
{
        auto value = Block{0};
        for (auto i = 0UZ; i < test::digits_v<Block>; i += 4) {
                value = static_cast<Block>(value | static_cast<Block>(Block{3} << i));
        }
        return value;
}

} // namespace

// Every resize path: each graded width to each other, both fill values, against the model and a fresh build.
BOOST_AUTO_TEST_CASE_TEMPLATE(ResizingKeepsTheModelAndTheUnusedTailClear, Block, test::block_types)
{
        using T = xstd::bits::detail::bit_block_container<std::vector<Block>>;

        auto disagreements = 0;
        for (auto const from : graded_widths<Block>()) {
                for (auto const to : graded_widths<Block>()) {
                        for (auto const value : {false, true}) {
                                auto m = patterned(from);
                                auto b = from_model<T>(m);
                                b.resize(to, value);
                                m.resize(to, value);
                                disagreements += static_cast<int>(reference(b) != m);
                                disagreements += static_cast<int>(b != from_model<T>(m));
                                disagreements += static_cast<int>(b.num_blocks() != blocks_for<Block>(to));
                        }
                }
        }
        BOOST_CHECK_EQUAL(disagreements, 0);
}

// push_back and pop_back are resize by one, checked at every width on the way up and back down.
BOOST_AUTO_TEST_CASE_TEMPLATE(PushingAndPoppingAreResizeByOne, Block, test::block_types)
{
        using T          = xstd::bits::detail::bit_block_container<std::vector<Block>>;
        constexpr auto D = test::digits_v<Block>;

        auto disagreements = 0;
        auto b             = T();
        auto m             = model();
        for (auto const i : std::views::iota(0UZ, (3 * D) + 1UZ)) {
                auto const value = i % 3 != 1;
                b.push_back(value);
                m.push_back(value);
                disagreements += static_cast<int>(b.size() != m.size());
                disagreements += static_cast<int>(b != from_model<T>(m));
        }
        while (not m.empty()) {
                b.pop_back();
                m.pop_back();
                disagreements += static_cast<int>(b.size() != m.size());
                disagreements += static_cast<int>(b != from_model<T>(m));
        }
        BOOST_CHECK_EQUAL(disagreements, 0);
        BOOST_CHECK_EQUAL(b.num_blocks(), 0UZ);
}

// Boost's append: a whole block at once, split across two where unaligned; at width zero it is the first block.
BOOST_AUTO_TEST_CASE_TEMPLATE(AppendingABlockSplitsItAtAnUnalignedWidth, Block, test::block_types)
{
        using T = xstd::bits::detail::bit_block_container<std::vector<Block>>;

        auto disagreements = 0;
        for (auto const n : graded_widths<Block>()) {
                auto m = patterned(n);
                auto b = from_model<T>(m);

                b.append(striped<Block>());
                append_to(m, striped<Block>());
                disagreements += static_cast<int>(b != from_model<T>(m));
                disagreements += static_cast<int>(b.size() != n + test::digits_v<Block>);
        }
        BOOST_CHECK_EQUAL(disagreements, 0);
}

// Capacity is in bits and follows the blocks; reserving and shrinking change it and nothing else.
BOOST_AUTO_TEST_CASE(ReservingAndShrinkingChangeCapacityNotTheBits)
{
        using T = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;

        auto const m = patterned(17);
        auto b       = from_model<T>(m);

        b.reserve(40);
        BOOST_CHECK_GE(b.capacity(), 40UZ);
        BOOST_CHECK_EQUAL(b.size(), 17UZ);
        BOOST_CHECK(b == from_model<T>(m));

        b.shrink_to_fit();
        BOOST_CHECK_GE(b.capacity(), b.size());
        BOOST_CHECK(b == from_model<T>(m));
}

// Width zero and no blocks: the object a default constructor makes.
BOOST_AUTO_TEST_CASE(ClearingIsResizeToZero)
{
        using T = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;

        auto b = from_model<T>(patterned(17));
        b.clear();
        BOOST_CHECK_EQUAL(b.size(), 0UZ);
        BOOST_CHECK_EQUAL(b.num_blocks(), 0UZ);
        BOOST_CHECK(b == T());
}

namespace {

// The run-time widths, each of which a move leaves at width zero.
using run_time_storages = std::tuple<xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>, xstd::bits::detail::bit_block_container<xstd::bits::detail::inplace_blocks<std::uint8_t, 8>, 64>>;

// Through two references, so that no compiler reads the self-move below as a mistake in the test.
template<class T>
auto move_assign(T& to, T& from)
        -> void
{
        to = std::move(from);
}

// Through two references, so that no compiler reads the self-copy below as a mistake in the test.
template<class T>
auto copy_assign(T& to, T const& from)
        -> void
{
        to = from;
}

} // namespace

// A moved-from run-time width is at width zero with no blocks, and grows again from there like a new one.
BOOST_AUTO_TEST_CASE_TEMPLATE(AMovedFromRunTimeWidthIsEmptyAndGrowsAgain, T, run_time_storages)
{
        static_assert(std::is_nothrow_move_constructible_v<T> and std::is_nothrow_move_assignable_v<T>);
        auto const m = patterned(19);

        auto source = from_model<T>(m);
        auto target = T(std::move(source));
        BOOST_CHECK(target == from_model<T>(m));
        BOOST_CHECK(source == T()); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the moved-from state is the check.
        source.push_back(true);     // NOLINT(clang-analyzer-cplusplus.Move): growing the moved-from state is the check.
        BOOST_CHECK_EQUAL(source.size(), 1UZ);
        BOOST_CHECK(source.test(0UZ));

        auto assigned = from_model<T>(patterned(5));
        move_assign(assigned, target);
        BOOST_CHECK(assigned == from_model<T>(m));
        BOOST_CHECK(target == T());
        target.resize(9UZ, true);
        BOOST_CHECK_EQUAL(target.count(), 9UZ);

        // A self-move puts back what it took.
        move_assign(assigned, assigned);
        BOOST_CHECK(assigned == from_model<T>(m));
}

// A copy-assigned run-time width takes the source's width and blocks, whether or not they fit where the old ones were.
BOOST_AUTO_TEST_CASE_TEMPLATE(ACopyAssignedRunTimeWidthTakesTheSourcesWidthAndBlocks, T, run_time_storages)
{
        auto const source = from_model<T>(patterned(19));

        auto narrow = from_model<T>(patterned(5));
        copy_assign(narrow, source);
        BOOST_CHECK(narrow == source);

        auto wide = from_model<T>(patterned(40));
        copy_assign(wide, source);
        BOOST_CHECK(wide == source);

        // A self-copy changes nothing.
        copy_assign(wide, wide);
        BOOST_CHECK(wide == source);
}

// The blocks go out with the tail clear and the width zero behind them, and come back as whole blocks.
BOOST_AUTO_TEST_CASE_TEMPLATE(ARunTimeWidthsBlocksGoOutClearAndComeBackWhole, T, run_time_storages)
{
        static_assert(noexcept(std::declval<T>().extract()));
        auto b            = from_model<T>(patterned(19));
        auto const blocks = std::move(b).extract();
        BOOST_CHECK_EQUAL(std::ranges::size(blocks), 3UZ);
        BOOST_CHECK_EQUAL(static_cast<unsigned>(blocks[2]) >> 3U, 0U);
        BOOST_CHECK(b == T()); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): extract leaves width zero, which is the check.

        auto copy = blocks;
        b.replace(std::move(copy));
        BOOST_CHECK_EQUAL(b.size(), 24UZ);
        BOOST_CHECK_EQUAL(b.num_blocks(), 3UZ);
        auto m = patterned(19);
        m.resize(24UZ, false);
        BOOST_CHECK(b == from_model<T>(m));
}

// A static width keeps the moves the members give it, trivial ones included.
BOOST_AUTO_TEST_CASE(AStaticWidthMovesAsItsBlocksDo)
{
        using T = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 3>, 24>;
        static_assert(std::is_trivially_move_constructible_v<T> and std::is_trivially_move_assignable_v<T>);
        static_assert(std::is_trivially_copy_constructible_v<T> and std::is_trivially_copy_assignable_v<T>);
        BOOST_CHECK(true);
}

// A static width has none of it: the members are constrained away rather than asserting.
BOOST_AUTO_TEST_CASE(AStaticWidthDoesNotGrow)
{
        using S = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 1>, 8>;
        using D = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;

        static_assert(not can_resize<S> and not can_push_pop<S> and not can_append<S> and not can_clear<S>);
        static_assert(not can_reserve<S> and not has_capacity<S>);

        static_assert(can_resize<D> and can_push_pop<D> and can_append<D> and can_clear<D>);
        static_assert(can_reserve<D> and has_capacity<D>);
}

// No hole in front of the blocks at any alignment, which is what -Wpadded asks of the class.
BOOST_AUTO_TEST_CASE(TheWidthFillsWhatWouldOtherwisePadTheBlocks)
{
        // Rounded up to the class's own alignment: a sizeof is always a multiple of an alignof.
        constexpr auto tiles = [](std::size_t whole, std::size_t blocks, std::size_t block_align) -> bool {
                auto const slot = std::ranges::max(sizeof(std::size_t), block_align);
                return whole == xstd::align_up(blocks + slot, slot);
        };

        static_assert(tiles(sizeof(xstd::bits::detail::bit_block_container<xstd::bits::detail::inplace_blocks<std::uint8_t, 3>, 24>), sizeof(xstd::bits::detail::inplace_blocks<std::uint8_t, 3>), alignof(xstd::bits::detail::inplace_blocks<std::uint8_t, 3>)));
        static_assert(tiles(sizeof(xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>), sizeof(std::vector<std::uint8_t>), alignof(std::vector<std::uint8_t>)));

        // A static width carries no width member at all, so the class is its blocks exactly.
        static_assert(sizeof(xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 3>, 24>) == sizeof(std::array<std::uint8_t, 3>));

#ifdef TEST_HAS_UINT128

        // The one cell whose storage the ABI may over-align: the width is a block there, and pays nothing for it.
        static_assert(tiles(sizeof(xstd::bits::detail::bit_block_container<xstd::bits::detail::inplace_blocks<xstd::uint128, 3>, 384>), sizeof(xstd::bits::detail::inplace_blocks<xstd::uint128, 3>), alignof(xstd::bits::detail::inplace_blocks<xstd::uint128, 3>)));
        static_assert(alignof(xstd::bits::detail::inplace_blocks<xstd::uint128, 3>) == alignof(xstd::uint128));

        // The heap column never reaches it: a vector is a pointer's alignment whatever it holds.
        static_assert(sizeof(xstd::bits::detail::bit_block_container<std::vector<xstd::uint128>>) == sizeof(xstd::bits::detail::bit_block_container<std::vector<std::uint64_t>>));

#endif
}

// The third storage: a run-time width under a compile-time capacity, growth past it a bad_alloc.
BOOST_AUTO_TEST_CASE(InplaceBlocksAreARunTimeWidthUnderAStaticCapacity)
{
        using T = xstd::bits::detail::bit_block_container<xstd::bits::detail::inplace_blocks<std::uint8_t, 3>, 24>;
        static_assert(not T::has_static_size);
        static_assert(xstd::bits::detail::owned_bit_blocks<xstd::bits::detail::inplace_blocks<std::uint8_t, 3>>);
        static_assert(std::same_as<xstd::bits::detail::range_const_reference_t<xstd::bits::detail::inplace_blocks<std::uint8_t, 3>>, std::uint8_t const&>);

        BOOST_CHECK_EQUAL(sweep(T(17)), 0);

        auto b = T();
        BOOST_CHECK_EQUAL(b.capacity(), 24UZ);
        b.resize(24, true);
        BOOST_CHECK(b.all());
        BOOST_CHECK_EQUAL(b.num_blocks(), 3UZ);
        BOOST_CHECK_THROW(b.push_back(true), std::bad_alloc);
        BOOST_CHECK_THROW(b.resize(25), std::bad_alloc);
        BOOST_CHECK_THROW(b.reserve(25), std::bad_alloc);
        b.shrink_to_fit();
        BOOST_CHECK_EQUAL(b.size(), 24UZ);

        // The one storage whose blocks refuse a width without asking for memory, so the refusal can be watched.
        auto c = T(9UZ);
        c.set(2UZ);
        BOOST_CHECK_THROW(c.resize(25UZ), std::bad_alloc);

        // And a refused growth is not a partial one, which the growth with ones is the case for.
        BOOST_CHECK_THROW(c.resize(25UZ, true), std::bad_alloc);
        BOOST_CHECK_EQUAL(c.size(), 9UZ);
        c.resize(20UZ);
        BOOST_CHECK_EQUAL(c.size(), 20UZ);
        BOOST_CHECK_EQUAL(c.count(), 1UZ);
        BOOST_CHECK(c.test(2UZ));
}

// Every question the readings ask, asked of the storage in its own name and within the contracts it keeps.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheStorageAnswersEveryReadingsQuestion, T, test::graded_extents<test::array_storage>)
{
        constexpr auto N = T::extent;

        auto c = T();

        BOOST_CHECK_EQUAL(c.size(), N);
        BOOST_CHECK_EQUAL(c.find_first(), N);
        BOOST_CHECK_EQUAL(c.count(), 0UZ);

        // One position at a time, set then cleared: assign's two arms are the point.
        for (auto const i : std::views::iota(0UZ, N)) {
                c.assign(i, true);
                BOOST_CHECK(c.test(i));
                BOOST_CHECK_EQUAL(c.count(), 1UZ);
                BOOST_CHECK_EQUAL(c.find_first(), i);
                BOOST_CHECK_EQUAL(c.exclusive_find_prev(i + 1UZ), i);
                BOOST_CHECK_EQUAL(c.exclusive_find_next(i), N);

                c.assign(i, false);
                BOOST_CHECK(not c.test(i));
                BOOST_CHECK_EQUAL(c.count(), 0UZ);
        }
}

// The two the readings cannot synthesize a position at a time: insert reports newness, and fill is bulk.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheInsertAndTheFill, T, test::graded_extents<test::array_storage>)
{
        constexpr auto N = T::extent;

        auto c = T();
        c.fill(true);
        BOOST_CHECK_EQUAL(c.count(), N);
        c.fill(false);
        BOOST_CHECK_EQUAL(c.count(), 0UZ);

        for (auto const i : std::views::iota(0UZ, N)) {
                BOOST_CHECK(c.insert(i));
        }
        BOOST_CHECK_EQUAL(c.count(), N);
}

namespace {

// The set reading: the positions held, in increasing order. The sequence reading is reference() itself.
template<class BB>
auto set_reading(BB const& b)
        -> std::vector<std::size_t>
{
        auto v = std::vector<std::size_t>();
        for (auto const i : std::views::iota(0UZ, b.size())) {
                if (b.test(i)) {
                        v.push_back(i);
                }
        }
        return v;
}

// The values worth pairing at a width: both extremes, the ends, and each block boundary either side of it.
template<class BB>
auto probes(BB const& empty)
        -> std::vector<BB>
{
        auto const n = empty.size();
        auto out     = std::vector<BB>{empty};

        auto full = empty;
        full.set();
        out.push_back(full);

        auto const single = [&](std::size_t i) -> void {
                auto b = empty;
                b.set(i);
                out.push_back(b);
        };

        if (n > 0) {
                single(0UZ);
                single(n - 1UZ);
                for (auto const k : std::views::iota(0UZ, empty.num_blocks())) {
                        auto const lo = k * BB::bits_per_block;
                        if (lo < n) {
                                single(lo);
                                single(std::ranges::min(lo + BB::bits_per_block - 1UZ, n - 1UZ));
                        }
                }
                auto ends = empty;
                ends.set(0UZ);
                ends.set(n - 1UZ);
                out.push_back(ends);
        }
        if (n > 1) {
                single(1UZ);
        }
        return out;
}

// The invariant on both readings: the block-wise answer is the standard algorithm's, or it is wrong.
template<class BB>
auto disagreements(BB const& empty)
        -> int
{
        auto const values = probes(empty);
        auto n            = 0;
        for (auto const& x : values) {
                for (auto const& y : values) {
                        auto const sx = set_reading(x);
                        auto const sy = set_reading(y);
                        if (std::lexicographical_compare_three_way(sx.begin(), sx.end(), sy.begin(), sy.end()) != three_way<xstd::bits::detail::set_reading_tag>(x, y)) {
                                ++n;
                        }
                        // No comparator: vector<bool>'s proxy converts to bool, so it is three_way_comparable.
                        auto const qx = reference(x);
                        auto const qy = reference(y);
                        if (std::lexicographical_compare_three_way(qx.begin(), qx.end(), qy.begin(), qy.end()) != three_way<xstd::bits::detail::sequence_reading_tag>(x, y)) {
                                ++n;
                        }
                }
        }
        return n;
}

} // namespace

// Both orderings, at every static extent, against the algorithms that define them.
BOOST_AUTO_TEST_CASE_TEMPLATE(BothOrderingsAgreeWithTheirReading, T, test::graded_extents<test::array_storage>)
{
        BOOST_CHECK_EQUAL(disagreements(T()), 0);
}

// The same at a run-time width, which shares no instantiation with the static one.
BOOST_AUTO_TEST_CASE_TEMPLATE(BothOrderingsAgreeAtARunTimeWidth, Block, test::block_types)
{
        using T          = xstd::bits::detail::bit_block_container<std::vector<Block>>;
        constexpr auto D = test::digits_v<Block>;

        auto disagreed = 0;
        for (auto const n : {0UZ, 1UZ, D - 1, D, D + 1, (2 * D) - 1, 2 * D, (2 * D) + 1, 3 * D}) {
                disagreed += disagreements(T(n));
        }
        BOOST_CHECK_EQUAL(disagreed, 0);
}

// Two pairs that separate the readings: {0} against {1}, and {0,1} against {1}.
BOOST_AUTO_TEST_CASE(TheTwoOrderingsDisagree)
{
        using T = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 2>, 9>;

        using orderings        = std::tuple<std::strong_ordering, std::strong_ordering>;
        constexpr auto compare = [](std::initializer_list<std::size_t> p, std::initializer_list<std::size_t> q) -> orderings {
                auto x = T();
                for (auto const i : p) {
                        x.set(i);
                }
                auto y = T();
                for (auto const i : q) {
                        y.set(i);
                }
                return {three_way<xstd::bits::detail::set_reading_tag>(x, y), three_way<xstd::bits::detail::sequence_reading_tag>(x, y)};
        };

        // {0} against {1}: [0] < [1]; [1,0] > [0,1].
        constexpr auto singletons = compare({0}, {1});
        static_assert(std::get<0>(singletons) == std::strong_ordering::less);
        static_assert(std::get<1>(singletons) == std::strong_ordering::greater);

        // {0,1} against {1}: [0,1] < [1]; [1,1] > [0,1].
        constexpr auto prefix = compare({0, 1}, {1});
        static_assert(std::get<0>(prefix) == std::strong_ordering::less);
        static_assert(std::get<1>(prefix) == std::strong_ordering::greater);
}

// The prefix clause, which is the whole of what the set reading adds: {1} beats {} only by being longer.
BOOST_AUTO_TEST_CASE(TheSetOrderingPutsAPrefixFirst)
{
        using T = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 2>, 9>;

        auto x = T();
        x.set(1);
        auto const y = T();

        // {} is a prefix of {1}, so it sorts below -- the opposite of what holding the lower position would say.
        BOOST_CHECK(three_way<xstd::bits::detail::set_reading_tag>(x, y) == std::strong_ordering::greater);

        // And with something above that position, the clause no longer applies.
        auto z = T();
        z.set(8);
        BOOST_CHECK(three_way<xstd::bits::detail::set_reading_tag>(x, z) == std::strong_ordering::less);
}

// Dependent, so a storage without an allocator answers false rather than hard-errors.
template<class X>
using allocator_of = X::allocator_type;

template<class X>
constexpr bool has_allocator = requires (X const& x) { sizeof(allocator_of<X>); x.get_allocator(); };

// The allocator where the blocks have one, and max_size in bits at both widths.
BOOST_AUTO_TEST_CASE(TheAllocatorAndTheMaximumWidth)
{
        using V = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;
        static_assert(has_allocator<V>);
        static_assert(std::same_as<V::allocator_type, std::allocator<std::uint8_t>>);
        auto const alloc = std::allocator<std::uint8_t>();
        auto const empty = V(alloc);
        BOOST_CHECK_EQUAL(empty.size(), 0UZ);
        BOOST_CHECK(empty.get_allocator() == alloc);
        auto const nine = V(9UZ, alloc);
        BOOST_CHECK_EQUAL(nine.size(), 9UZ);
        BOOST_CHECK_EQUAL(nine.num_blocks(), 2UZ);
        BOOST_CHECK_EQUAL(nine.max_size() % V::bits_per_block, 0UZ);
        BOOST_CHECK_GE(nine.max_size(), std::vector<std::uint8_t>().max_size() / 2);

        using A = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 2>, 9>;
        static_assert(not has_allocator<A>);
        static_assert(A().max_size() == 9UZ);
}

// The two ceilings a reading can ask for: the storage computes both and keeps neither.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheTwoCeilingsAreComputedHereAndKeptAbove, Block, test::block_types)
{
        using V             = xstd::bits::detail::bit_block_container<std::vector<Block>>;
        constexpr auto top  = std::numeric_limits<std::size_t>::max();
        constexpr auto pmax = static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max());

        // Whole blocks, both widths, and the one a distance can name is the narrower by construction.
        static_assert(V::max_addressable_width % V::bits_per_block == 0UZ);
        static_assert(V::max_addressable_width == V::max_addressable_num_blocks * V::bits_per_block);
        static_assert(V::max_addressable_width <= pmax);
        static_assert(V::max_addressable_width > pmax - V::bits_per_block);
        static_assert(V::max_addressable_width < V::max_width);

        auto const v = V();

        // What the blocks can hold and a size_t can count, which is the set reading's answer.
        BOOST_CHECK_EQUAL(v.max_size() % V::bits_per_block, 0UZ);
        BOOST_CHECK_LE(v.max_size(), V::max_width);

        // std::vector<bool>'s answer, which clamps further, to what a difference_type can count.
        BOOST_CHECK_EQUAL(v.addressable_max_size(), V::max_addressable_width);
        BOOST_CHECK_LT(v.addressable_max_size(), v.max_size());

        // And the refusal the sequence reading spells every growth through: past that width, length_error.
        BOOST_CHECK_EQUAL(V::check_addressable_width(0UZ), 0UZ);
        BOOST_CHECK_EQUAL(V::check_addressable_width(V::max_addressable_width), V::max_addressable_width);
        BOOST_CHECK_THROW((void)V::check_addressable_width(V::max_addressable_width + 1UZ), std::length_error);
        BOOST_CHECK_THROW((void)V::check_addressable_width(top), std::length_error);
}

// The saturating sum every growth computes, and the block count it reaches, said at compile time.
BOOST_AUTO_TEST_CASE(TheBlockCountIsTotalAndTheSumThatReachesItSaturates)
{
        using V            = xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>;
        constexpr auto top = std::numeric_limits<std::size_t>::max();

        // Whole blocks, and no wider than what the blocks themselves can hold.
        static_assert(V::max_width % V::bits_per_block == 0UZ);
        static_assert(V::max_width == V::max_num_blocks * V::bits_per_block);
        BOOST_CHECK_LE(V().max_size(), V::max_width);

        // base + count where that is a width, and the top of size_t where it is not.
        static_assert(V::width_sum(3UZ, 4UZ) == 7UZ);
        static_assert(V::width_sum(top - 1UZ, 1UZ) == top);
        static_assert(V::width_sum(top, 0UZ) == top);
        static_assert(V::width_sum(top, 1UZ) == top);
        static_assert(V::width_sum(1UZ, top) == top);

        // Both arms at run time as well.
        BOOST_CHECK_EQUAL(V::width_sum(3UZ, 4UZ), 7UZ);
        BOOST_CHECK_EQUAL(V::width_sum(top, 1UZ), top);

        // A division that rounds up by the remainder: none at zero, exact on a boundary, one more just past it.
        static_assert(V::blocks_for(0UZ) == 0UZ);
        static_assert(V::blocks_for(1UZ) == 1UZ);
        static_assert(V::blocks_for(V::bits_per_block) == 1UZ);
        static_assert(V::blocks_for(V::bits_per_block + 1UZ) == 2UZ);
        static_assert(V::blocks_for(V::max_width) == V::max_num_blocks);

        // And total above that: the sixty-three widths where adding first would wrap to zero blocks.
        static_assert(V::blocks_for(V::max_width + 1UZ) == V::max_num_blocks + 1UZ);
        static_assert(V::blocks_for(top - 1UZ) == V::max_num_blocks + 1UZ);
        static_assert(V::blocks_for(top) == V::max_num_blocks + 1UZ);

        // Which is what every saturated sum arrives at, the two composing.
        static_assert(V::blocks_for(V::width_sum(top, 1UZ)) == V::max_num_blocks + 1UZ);
        static_assert(V::blocks_for(V::width_sum(V::max_width, V::bits_per_block)) == V::max_num_blocks + 1UZ);

        // Widths the blocks do hold are not refused at all, and each lands where it was asked for.
        auto v = V(8UZ);
        v.set(3UZ);
        v.resize(24UZ);
        BOOST_CHECK_EQUAL(v.size(), 24UZ);
        BOOST_CHECK_EQUAL(v.num_blocks(), V::blocks_for(24UZ));
        BOOST_CHECK(v.test(3UZ));
        BOOST_CHECK(v.growing_insert(31UZ));
        BOOST_CHECK_EQUAL(v.size(), 32UZ);
        BOOST_CHECK_EQUAL(v.count(), 2UZ);
}

// A block read and written at any position, and the ranged forms over it: both at a static width and at a run-time one.
using BlockAtTypes = std::tuple<xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 3>, 20>, xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>>;

namespace {

// Twenty bits with a fixed pattern, grown first where the width is a run-time one: the sample both block cases read.
template<class T>
auto block_at_sample()
        -> T
{
        auto b = T();
        if constexpr (requires { b.resize(20UZ); }) {
                b.resize(20UZ);
        }
        for (auto const i : {0UZ, 3UZ, 7UZ, 8UZ, 12UZ, 15UZ, 19UZ}) {
                b.set(i);
        }
        return b;
}

// A whole number of blocks, so there is no unused tail.
template<class T>
auto aligned_sample()
        -> T
{
        auto b = T();
        if constexpr (requires { b.resize(24UZ); }) {
                b.resize(24UZ);
        }
        for (auto const i : {0UZ, 3UZ, 7UZ, 8UZ, 12UZ, 15UZ, 19UZ, 23UZ}) {
                b.set(i);
        }
        return b;
}

// One start and length through set and reset; a function so the sweeping case stays under the threshold.
template<class T>
auto check_ranged_forms(std::size_t n, std::size_t len)
        -> void
{
        auto e = block_at_sample<T>();
        auto r = reference(e);

        // The ranged queries first, over the sample's own pattern, against the model's slice of it.
        auto const slice = std::views::iota(n, n + len) | std::views::transform([&](std::size_t i) -> bool { return r[i]; });
        BOOST_CHECK_EQUAL(e.count(n, len), static_cast<std::size_t>(std::ranges::count(slice, true)));
        BOOST_CHECK_EQUAL(e.any(n, len), std::ranges::any_of(slice, std::identity()));
        BOOST_CHECK_EQUAL(e.all(n, len), std::ranges::all_of(slice, std::identity()));

        e.set(n, len, true);
        for (auto const i : std::views::iota(n, n + len)) {
                r[i] = true;
        }
        BOOST_CHECK(reference(e) == r);

        e.set(n, len, false);
        for (auto const i : std::views::iota(n, n + len)) {
                r[i] = false;
        }
        BOOST_CHECK(reference(e) == r);
}

} // namespace

BOOST_AUTO_TEST_CASE_TEMPLATE(BlocksAreReadAndWrittenAtAnyPosition, T, BlockAtTypes)
{
        auto const c = block_at_sample<T>();
        // Blocks: 0b1000'1001, 0b1001'0001, 0b0000'1000.
        BOOST_CHECK_EQUAL(c.block_at(0UZ), 0b1000'1001);
        BOOST_CHECK_EQUAL(c.block_at(8UZ), 0b1001'0001);
        BOOST_CHECK_EQUAL(c.block_at(3UZ), 0b0011'0001);
        BOOST_CHECK_EQUAL(c.block_at(12UZ), 0b1000'1001);
        BOOST_CHECK_EQUAL(c.block_at(16UZ), 0b0000'1000);
        BOOST_CHECK_EQUAL(c.block_at(17UZ), 0b0000'0100);

        // block_at lands the masked bits and nothing else, the mask never selecting past size().
        auto d = block_at_sample<T>();
        d.block_at(3UZ, 0b1111'1111, 0b0001'1110);
        auto m = reference(c);
        for (auto const i : {4UZ, 5UZ, 6UZ, 7UZ}) {
                m[i] = true;
        }
        BOOST_CHECK(reference(d) == m);
        d.block_at(5UZ, 0b0000'0000, 0b0111'1000);
        for (auto const i : {8UZ, 9UZ, 10UZ, 11UZ}) {
                m[i] = false;
        }
        BOOST_CHECK(reference(d) == m);
        d.block_at(16UZ, 0b1111'1111, 0b0000'1111);
        for (auto const i : {16UZ, 17UZ, 18UZ, 19UZ}) {
                m[i] = true;
        }
        BOOST_CHECK(reference(d) == m);
        BOOST_CHECK_EQUAL(d[2], 0b0000'1111);
}

// The ranged forms: every start and length, whole blocks and partial ones, against the model.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheRangedFormsGoABlockAtATime, T, BlockAtTypes)
{
        constexpr auto D = 8UZ;
        for (auto const n : {0UZ, 1UZ, 7UZ, 8UZ, 9UZ, 15UZ}) {
                for (auto const len : {0UZ, 1UZ, D - 1, D, D + 1, 20UZ - n}) {
                        if (n + len <= 20UZ) {
                                check_ranged_forms<T>(n, len);
                        }
                }
        }
}

// Three blocks with no tail, so a shift's destination block is exactly the splice and nothing masks it afterwards.
using AlignedBlockAtTypes = std::tuple<xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 3>, 24>, xstd::bits::detail::bit_block_container<std::vector<std::uint8_t>>>;

// The identity behind one primitive for all three sites: a left shift reads one block lower than a right.
BOOST_AUTO_TEST_CASE_TEMPLATE(BothShiftsAreBlockAtOnTheOperand, T, AlignedBlockAtTypes)
{
        constexpr auto D = 8UZ;
        auto const c     = aligned_sample<T>();
        auto const last  = c.num_blocks() - 1UZ;

        for (auto const n : std::views::iota(0UZ, c.size())) {
                auto const n_blocks = n / D;

                auto r = c;
                r >>= n;
                for (auto const i : std::views::iota(0UZ, last - n_blocks + 1UZ)) {
                        BOOST_CHECK_EQUAL(r[i], c.block_at((i * D) + n));
                }

                auto l = c;
                l <<= n;
                for (auto const i : std::views::iota(n_blocks + 1UZ, last + 1UZ)) {
                        BOOST_CHECK_EQUAL(l[i], c.block_at((i * D) - n));
                }
        }
}

// The ranged forms over spans ending where the blocks end, the empty one at the end included: no walk reads past them.
BOOST_AUTO_TEST_CASE_TEMPLATE(TheRangedFormsStopAtTheLastBlock, T, AlignedBlockAtTypes)
{
        auto const c = aligned_sample<T>();
        auto const r = reference(c);
        for (auto const n : {0UZ, 8UZ, 16UZ, 24UZ}) {
                auto const slice = std::views::iota(n, 24UZ) | std::views::transform([&](std::size_t i) -> bool { return r[i]; });
                BOOST_CHECK_EQUAL(c.any(n, 24UZ - n), std::ranges::any_of(slice, std::identity()));
                BOOST_CHECK_EQUAL(c.all(n, 24UZ - n), std::ranges::all_of(slice, std::identity()));
        }
}

namespace {

// Whether the blocks name a vehicle, asked so a refusal answers false rather than erroring.
template<class Blocks>
concept names_a_bit_block_container = requires { typename xstd::bits::detail::bit_block_container<Blocks>; };

// A built-in array of blocks, named once so the storage under test is spelled where the check can be told why.
using four_blocks = std::uint64_t[4]; // NOLINT(modernize-avoid-c-arrays): the storage under test

} // namespace

// A built-in array is read and never held: it deduces the std::array of its blocks, which holds every bit of it.
BOOST_AUTO_TEST_CASE(ABuiltInArrayDeducesTheStdArrayOfItsBlocks)
{
        static constexpr four_blocks blocks = {0x8000'0000'0000'0001ULL, 0x0ULL, 0xF0ULL, 0x8000'0000'0000'0000ULL};
        constexpr auto same                 = std::array<std::uint64_t, 4>{0x8000'0000'0000'0001ULL, 0x0ULL, 0xF0ULL, 0x8000'0000'0000'0000ULL};

        constexpr auto c = xstd::bits::detail::bit_block_container(xstd::from_blocks, blocks);
        static_assert(std::same_as<decltype(c), xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 4>> const>);
        static_assert(std::same_as<decltype(c), decltype(xstd::bits::detail::bit_block_container(xstd::from_blocks, same)) const>);
        static_assert(decltype(c)::extent == 256UZ);
        static_assert(c == xstd::bits::detail::bit_block_container(xstd::from_blocks, same));
        for (auto const i : std::views::iota(0UZ, 256UZ)) {
                BOOST_CHECK_EQUAL(c.test(i), ((same[i / 64UZ] >> (i % 64UZ)) & 1U) != 0U);
        }
        static_assert(not xstd::bits::detail::owned_bit_blocks<four_blocks>);
        static_assert(not names_a_bit_block_container<four_blocks>);
}

// One block deduces the array of one block, and an array of blocks deduces itself through the adopting constructor.
BOOST_AUTO_TEST_CASE(TheTagDeducesTheBlocksAWidthIsHeldIn)
{
        constexpr auto one = xstd::bits::detail::bit_block_container(xstd::from_blocks, std::uint64_t{0x8000'0000'0000'0001ULL});
        static_assert(std::same_as<decltype(one), xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 1>> const>);
        static_assert(decltype(one)::extent == 64UZ and one.test(0UZ) and one.test(63UZ) and one.count() == 2UZ);

        constexpr auto three = xstd::bits::detail::bit_block_container(xstd::from_blocks, std::array<std::uint8_t, 3>{0x01, 0x00, 0x80});
        static_assert(std::same_as<decltype(three), xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 3>> const>);
        static_assert(decltype(three)::extent == 24UZ and three.test(0UZ) and three.test(23UZ) and three.count() == 2UZ);

        auto const grown = xstd::bits::detail::bit_block_container(xstd::from_blocks, std::vector<std::uint64_t>{1U, 2U});
        static_assert(std::same_as<decltype(grown), xstd::bits::detail::bit_block_container<std::vector<std::uint64_t>> const>);
        BOOST_CHECK_EQUAL(grown.size(), 128UZ);
        BOOST_CHECK(grown.test(0UZ) and grown.test(65UZ) and grown.count() == 2UZ);
}

// Adopting a std::array moves its blocks in whole: every bit is a position, so nothing is cleared.
BOOST_AUTO_TEST_CASE(AdoptingAnArrayKeepsEveryBit)
{
        constexpr auto blocks = std::array<std::uint32_t, 3>{0xFFFF'FFFFU, 0x8000'0001U, 0xDEAD'BEEFU};
        constexpr auto c      = xstd::bits::detail::bit_block_container<std::array<std::uint32_t, 3>>(xstd::from_blocks, blocks);
        static_assert(c.num_blocks() == 3UZ and c[0] == blocks[0] and c[1] == blocks[1] and c[2] == blocks[2]);
        for (auto const i : std::views::iota(0UZ, 96UZ)) {
                BOOST_CHECK_EQUAL(c.test(i), ((blocks[i / 32UZ] >> (i % 32UZ)) & 1U) != 0U);
        }
}

// A width short of its last block takes the positions below it, by blocks or by bytes alike, and clears the rest.
BOOST_AUTO_TEST_CASE(AWidthShortOfItsLastBlockClearsThePositionsPastIt)
{
        using Wide          = xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 2>, 100>;
        constexpr auto low  = std::uint64_t{0x0123'4567'89AB'CDEFULL};
        constexpr auto high = std::uint64_t{0xFEDC'BA98'7654'3210ULL};
        constexpr auto top  = std::uint64_t{0x8'7654'3210ULL};
        constexpr auto wide = []<class Bits>(Bits const& bits) -> bool {
                auto const c = Wide(xstd::from_blocks, bits);
                return c[0] == low and c[1] == top and c.count() == static_cast<std::size_t>(std::popcount(low)) + static_cast<std::size_t>(std::popcount(top));
        };

        // The same block width, exactly as wide and wider, and a narrower one, which goes byte by byte.
        static_assert(wide(std::array<std::uint64_t, 2>{low, high}));
        static_assert(wide(std::array<std::uint64_t, 3>{low, high, high}));
        static_assert(wide(std::array<std::uint32_t, 4>{0x89AB'CDEFU, 0x0123'4567U, 0x7654'3210U, 0xFEDC'BA98U}));
        BOOST_CHECK(wide(std::array<std::uint64_t, 2>{low, high}));
        BOOST_CHECK(wide(std::array<std::uint64_t, 3>{low, high, high}));
        BOOST_CHECK(wide(std::array<std::uint32_t, 4>{0x89AB'CDEFU, 0x0123'4567U, 0x7654'3210U, 0xFEDC'BA98U}));

        // A single block, read as the array of one, and byte blocks under a width that is no whole number of bytes.
        constexpr auto one = [](std::uint64_t block) -> bool {
                auto const c = xstd::bits::detail::bit_block_container<std::array<std::uint64_t, 1>, 37>(xstd::from_blocks, block);
                return c[0] == 0x18'7654'3210ULL;
        };
        constexpr auto bytes = [](std::array<std::uint8_t, 3> const& blocks) -> bool {
                auto const c = xstd::bits::detail::bit_block_container<std::array<std::uint8_t, 3>, 20>(xstd::from_blocks, blocks);
                return c[0] == 0xA5 and c[1] == 0x5A and c[2] == 0x0F;
        };
        static_assert(one(high));
        static_assert(bytes({0xA5, 0x5A, 0xFF}));
        BOOST_CHECK(one(high));
        BOOST_CHECK(bytes({0xA5, 0x5A, 0xFF}));
}

// A bare block is no range of blocks, so the vehicle refuses it by its constraint rather than failing inside.
BOOST_AUTO_TEST_CASE(ABareBlockIsRefusedByTheConstraint)
{
        static_assert(not names_a_bit_block_container<std::uint64_t>);
        static_assert(names_a_bit_block_container<std::array<std::uint64_t, 1>>);
}

namespace {

// The bits set in the blocks, counted here rather than asked of the storage that keeps the count under test.
template<class T>
[[nodiscard]] auto popcount_of(T const& b)
        -> std::size_t
{
        auto n = 0UZ;
        for (auto const block : b.blocks()) {
                n += static_cast<std::size_t>(std::popcount(block));
        }
        return n;
}

} // namespace

namespace {

using trimmed = xstd::bits::detail::set_bits_t<std::vector<std::uint8_t>>;

// A set's storage holding the positions a model holds, each inserted as a key is.
[[nodiscard]] auto trimmed_from(std::vector<bool> const& model)
        -> trimmed
{
        auto nrv = trimmed();
        for (auto const n : std::views::iota(0UZ, model.size())) {
                if (model[n]) {
                        nrv.growing_insert(n);
                }
        }
        return nrv;
}

// The kept count against the blocks' own popcount and the count the test expects, and the last block never empty.
[[nodiscard]] auto keeps(trimmed const& b, std::size_t n)
        -> bool
{
        return b.count() == popcount_of(b) and b.count() == n and (n == 0UZ ? b.num_blocks() == 0UZ : b[b.num_blocks() - 1UZ] != 0U);
}

} // namespace

namespace {

// The storage holding exactly the positions the model holds, whatever writes led there: the one form of that set.
template<class T>
[[nodiscard]] auto is_the_form_of(T const& b, model const& m)
        -> bool
{
        auto expected = T();
        for (auto const n : std::views::iota(0UZ, m.size())) {
                if (m[n]) {
                        expected.growing_insert(n);
                }
        }
        auto const last_is_used = b.num_blocks() == 0UZ or b[b.num_blocks() - 1UZ] != typename T::block_type{0};
        return b == expected and last_is_used and b.count() == static_cast<std::size_t>(std::ranges::count(m, true));
}

// Every third position, the top one alone, or none, below n: a full last block, one that a write empties, and none.
template<class T>
[[nodiscard]] auto pattern(std::size_t kind, std::size_t n)
        -> std::pair<T, model>
{
        auto m = kind == 0UZ ? patterned(n) : model(n);
        if (kind == 1UZ and n != 0UZ) {
                m[n - 1UZ] = true;
        }
        auto b = T();
        for (auto const i : std::views::iota(0UZ, n)) {
                if (m[i]) {
                        b.growing_insert(i);
                }
        }
        return {b, m};
}

} // namespace

// Every write at every pair of graded widths leaves the one form of the set the model holds.
BOOST_AUTO_TEST_CASE_TEMPLATE(ATrimmedRunTimeWidthAgreesWithTheModel, Block, test::block_types)
{
        using T          = xstd::bits::detail::set_bits_t<std::vector<Block>>;
        constexpr auto D = test::digits_v<Block>;
        static_assert(T::is_trimmed and T::has_stored_count);
        static_assert(not xstd::bits::detail::bit_block_container<std::vector<Block>>::is_trimmed);

        constexpr auto widths = std::array{0UZ, 1UZ, D - 1, D, D + 1, 2 * D, (2 * D) + 1, (3 * D) + 1};
        constexpr auto top    = 4UZ * D;
        auto disagreements    = 0;
        auto const agree      = [&](bool b) -> void { disagreements += static_cast<int>(not b); };
        auto const combined   = [&](model const& x, model const& y, auto op) -> model {
                auto m = model(top);
                for (auto const i : std::views::iota(0UZ, top)) {
                        m[i] = op(i < x.size() and x[i], i < y.size() and y[i]);
                }
                return m;
        };
        for (auto const n : widths) {
                for (auto const kind : std::views::iota(0UZ, 3UZ)) {
                        auto const [x, mx] = pattern<T>(kind, n);
                        agree(is_the_form_of(x, mx));
                        for (auto const i : std::views::iota(0UZ, x.size())) {
                                auto m = combined(mx, {}, std::logical_or());
                                m[i]   = false;
                                auto a = x;
                                agree(a.erase(i) == x.test(i) and is_the_form_of(a, m));
                                a = x;
                                a.reset(i);
                                agree(is_the_form_of(a, m));
                                m[i] = not x.test(i);
                                a    = x;
                                a.flip(i);
                                agree(is_the_form_of(a, m));
                                a = x;
                                a.set(i, x.size() - i, false);
                                agree(is_the_form_of(a, combined(model(mx.begin(), mx.begin() + static_cast<std::ptrdiff_t>(std::ranges::min(i, mx.size()))), {}, std::logical_or())));
                                a = x;
                                a >>= i;
                                agree(is_the_form_of(a, i < mx.size() ? model(mx.begin() + static_cast<std::ptrdiff_t>(i), mx.end()) : model()));
                        }
                        for (auto const o : widths) {
                                for (auto const other : std::views::iota(0UZ, 3UZ)) {
                                        auto const [y, my] = pattern<T>(other, o);
                                        agree((x == y) == (combined(mx, {}, std::logical_or()) == combined(my, {}, std::logical_or())));
                                        auto a = x;
                                        a &= y;
                                        agree(is_the_form_of(a, combined(mx, my, std::logical_and())));
                                        a = x;
                                        a -= y;
                                        agree(is_the_form_of(a, combined(mx, my, std::greater())));
                                        a = x;
                                        a.grow_to_admit(y);
                                        a |= y;
                                        agree(is_the_form_of(a, combined(mx, my, std::logical_or())));
                                        a = x;
                                        a.grow_to_admit(y);
                                        a ^= y;
                                        agree(is_the_form_of(a, combined(mx, my, std::not_equal_to())));
                                }
                        }
                }
        }
        BOOST_CHECK_EQUAL(disagreements, 0);
}

// Room made is not a value: the write that fills it, or the writer who settles, restores the one form.
BOOST_AUTO_TEST_CASE(TrimmedStorageKeepsItsCountAndItsLastBlockAsItGrowsAndShrinks)
{
        auto b = trimmed_from(patterned(19));
        BOOST_CHECK(keeps(b, 13UZ));
        b.resize(60);
        BOOST_CHECK_EQUAL(b.num_blocks(), 8UZ);
        b.settle();
        BOOST_CHECK(keeps(b, 13UZ));
        b.resize(3);
        BOOST_CHECK(keeps(b, 13UZ));
        BOOST_CHECK(b.growing_insert(40));
        BOOST_CHECK(keeps(b, 14UZ) and b.num_blocks() == 6UZ);
        BOOST_CHECK(not b.growing_insert(40));
        BOOST_CHECK(b.erase(40));
        BOOST_CHECK(keeps(b, 13UZ) and b.num_blocks() == 3UZ);
        b.clear();
        BOOST_CHECK(keeps(b, 0UZ));
}

// A range, one position, and the whole width, each written to either value.
BOOST_AUTO_TEST_CASE(TrimmedStorageKeepsItsCountAndItsLastBlockThroughRangesAndFills)
{
        auto b = trimmed_from(patterned(18));
        b.set(2, 15, true);
        BOOST_CHECK(keeps(b, 17UZ));
        b.set(0, 9, false);
        BOOST_CHECK(keeps(b, 9UZ));
        b.assign(0, true);
        BOOST_CHECK(keeps(b, 10UZ));
        b.set(1, b.size() - 1UZ, false);
        BOOST_CHECK(keeps(b, 1UZ) and b.num_blocks() == 1UZ);
        b.flip(7);
        BOOST_CHECK(keeps(b, 2UZ));
        b.fill(true);
        BOOST_CHECK(keeps(b, 8UZ));
        b.fill(false);
        BOOST_CHECK(keeps(b, 0UZ));
}

// The set operations and the shifts, at two widths: the result has the blocks its highest key needs.
BOOST_AUTO_TEST_CASE(TrimmedStorageKeepsItsCountAndItsLastBlockThroughTheSetOperations)
{
        auto const wide   = trimmed_from(patterned(30));
        auto const narrow = trimmed_from(patterned(9));
        auto c            = wide;
        c &= narrow;
        BOOST_CHECK(keeps(c, 6UZ));
        c = wide;
        c -= narrow;
        BOOST_CHECK(keeps(c, 14UZ));
        c = wide;
        c ^= narrow;
        BOOST_CHECK(keeps(c, 14UZ));
        c ^= c;
        BOOST_CHECK(keeps(c, 0UZ));
        auto grown = trimmed();
        grown.grow_to_admit(wide);
        grown |= wide;
        BOOST_CHECK(keeps(grown, 20UZ) and grown == wide);
        grown >>= 25UZ;
        BOOST_CHECK(grown.count() == popcount_of(grown) and grown.num_blocks() == 1UZ);
}

// Whole blocks in or out, and every copy and move, the moved-from source left with nothing to count.
BOOST_AUTO_TEST_CASE(TrimmedStorageKeepsItsCountThroughItsBlocksAndItsMoves)
{
        using T = xstd::bits::detail::set_bits_t<std::vector<std::uint8_t>>;
        using A = std::allocator<std::uint8_t>;

        auto adopted = T(xstd::from_blocks, std::vector<std::uint8_t>{0xFF, 0x01});
        BOOST_CHECK_EQUAL(adopted.count(), 9UZ);
        auto const allocated = T(xstd::from_blocks, std::vector<std::uint8_t>{0x03}, A());
        BOOST_CHECK_EQUAL(allocated.count(), 2UZ);
        adopted.replace(std::vector<std::uint8_t>{0x07});
        BOOST_CHECK_EQUAL(adopted.count(), 3UZ);

        auto copied = T(adopted, A());
        BOOST_CHECK_EQUAL(copied.count(), 3UZ);
        auto moved = T(std::move(copied), A());
        BOOST_CHECK(moved.count() == 3UZ and copied.count() == 0UZ); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the moved-from state is the check.
        auto taken = T(std::move(moved));
        BOOST_CHECK(taken.count() == 3UZ and moved.count() == 0UZ); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the moved-from state is the check.

        auto target = T();
        copy_assign(target, allocated);
        BOOST_CHECK_EQUAL(target.count(), 2UZ);
        move_assign(target, taken);
        BOOST_CHECK(target.count() == 3UZ and taken.count() == 0UZ); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the moved-from state is the check.

        auto other = T(xstd::from_blocks, std::vector<std::uint8_t>{0xF0, 0xF0});
        swap(target, other);
        BOOST_CHECK(target.count() == 8UZ and other.count() == 3UZ);

        auto const blocks = std::move(target).extract();
        BOOST_CHECK(blocks.size() == 2UZ and target.count() == 0UZ); // NOLINT(bugprone-use-after-move,hicpp-invalid-access-moved,clang-analyzer-cplusplus.Move): the extracted-from state is the check.
}

BOOST_AUTO_TEST_SUITE_END()
