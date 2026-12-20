//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_BIT_BLOCK_CONTAINER_HPP
#define XSTD_BITS_DETAIL_BIT_BLOCK_CONTAINER_HPP

#include <xstd/bits/detail/allocator_base_type.hpp>          // allocator_aware, allocator_base_type, allocator_param_t
#include <xstd/bits/detail/assert.hpp>                       // XSTD_BITS_ASSERT
#include <xstd/bits/detail/bit_block_range.hpp>              // bit_block_range
#include <xstd/bits/detail/bit_blocks_capacity.hpp>          // bit_blocks_capacity_v
#include <xstd/bits/detail/bit_blocks_extent.hpp>            // bit_blocks_extent_v
#include <xstd/bits/detail/bit_layout.hpp>                   // bit_bytes, bit_layout, copy_bits, fixed_blocks_source
#include <xstd/bits/detail/block_chunks.hpp>                 // for_each_chunk
#include <xstd/bits/detail/block_intersects.hpp>             // block_intersects
#include <xstd/bits/detail/borrowed_block_span.hpp>          // borrowed_block_span
#include <xstd/bits/detail/from_blocks.hpp>                  // from_blocks_t
#include <xstd/bits/detail/non_volatile.hpp>                 // non_volatile
#include <xstd/bits/detail/num_blocks.hpp>                   // holds_width, num_blocks_v, whole_blocks_width_v
#include <xstd/bits/detail/owned_bit_blocks.hpp>             // owned_bit_blocks
#include <xstd/bits/detail/refusal_message.hpp>              // refusal_message
#include <xstd/bits/detail/resizable_bit_blocks.hpp>         // resizable_bit_blocks
#include <xstd/bits/detail/shift.hpp>                        // partial_block_mask, shl, shr
#include <xstd/bits/detail/throw.hpp>                        // throw_exception, XSTD_BITS_HAS_EXCEPTIONS
#include <xstd/bits/detail/walk_block.hpp>                   // drop_highest
#include <xstd/ints/bit/bit_reset_lowest_one.hpp>            // bit_reset_lowest_one
#include <xstd/ints/bit/ranges/countl_zero.hpp>              // ranges::countl_zero
#include <xstd/ints/bit/ranges/countr_zero.hpp>              // ranges::countr_zero
#include <xstd/ints/bit/ranges/popcount.hpp>                 // ranges::popcount
#include <xstd/ints/concepts/unsigned_integer.hpp>           // unsigned_integer
#include <xstd/ints/cstdlib/div.hpp>                         // div, div_result
#include <xstd/ints/limits.hpp>                              // numeric_limits
#include <xstd/misc/type_traits/conditional_data_member.hpp> // XSTD_NO_UNIQUE_ADDRESS, conditional_data_member_t
#include <algorithm>                                         // all_of, any_of, copy, fill, fill_n, find_if, fold_left, max, min, reverse, rotate, shift_left, shift_right
#include <array>                                             // array
#include <bit>                                               // has_single_bit
#include <cassert>                                           // assert
#include <concepts>                                          // default_initializable, same_as
#include <cstddef>                                           // ptrdiff_t, size_t
#include <cstdint>                                           // uint64_t
#include <functional>                                        // plus
#include <iterator>                                          // next, prev
#include <limits>                                            // numeric_limits
#include <memory>                                            // allocator_traits
#include <new>                                               // bad_alloc
#include <ranges>                                            // begin, data, iota, size, subrange, swap, transform
#include <source_location>                                   // source_location
#include <span>                                              // dynamic_extent, span
#include <stdexcept>                                         // length_error
#include <type_traits>                                       // conditional_t, is_const_v, is_nothrow_constructible_v, is_nothrow_move_assignable_v, is_nothrow_move_constructible_v, remove_const_t, remove_reference_t
#include <utility>                                           // exchange, forward, index_sequence, make_index_sequence, move, pair

namespace xstd::bits::detail {

// A span of a dynamic extent, over blocks of any constness.
template<class Blocks>
concept dynamic_span = requires { typename Blocks::element_type; } and std::same_as<Blocks, std::span<typename Blocks::element_type>>;

// The width a range of blocks names by its own type: its fixed width, a dynamic span's length, else its capacity.
template<class Blocks>
consteval auto default_extent() noexcept
        -> std::size_t
{
        if constexpr (not bit_block_range<Blocks> or dynamic_span<Blocks>) {
                return std::dynamic_extent;
        } else if constexpr (xstd::bit_blocks_extent_v<Blocks> != std::dynamic_extent) {
                return xstd::bit_blocks_extent_v<Blocks>;
        } else {
                return bit_blocks_capacity_v<Blocks>;
        }
}

template<class Blocks>
inline constexpr auto default_extent_v = default_extent<Blocks>();

// What N is to an owner, checked here rather than on the owners' heads: a resizable one's capacity holds it whole.
template<class Blocks, std::size_t N>
consteval auto admits_owner_extent() noexcept
        -> bool
{
        if constexpr (xstd::bit_blocks_extent_v<Blocks> != std::dynamic_extent or not resizable_bit_blocks<Blocks>) {
                return N != std::dynamic_extent;
        } else if constexpr (constexpr auto capacity = bit_blocks_capacity_v<Blocks>; capacity == std::dynamic_extent) {
                return N == std::dynamic_extent;
        } else if constexpr (N > capacity) {
                return false;
        } else {
                using block_type = std::ranges::range_value_t<Blocks>;
                return num_blocks_v<block_type, N> * xstd::bit_blocks_extent_v<block_type> == capacity;
        }
}

// Storage whose swap throws nothing without declaring it: its own spec is the answer where it is not listed here.
template<class Blocks>
inline constexpr bool swaps_without_throwing_v = false;

// Whether a copy assignment hands the source's allocator over, which storage without an allocator never does.
template<class Blocks>
inline constexpr bool propagates_on_copy_assignment_v = false;

template<class Blocks>
        requires allocator_aware<Blocks>
inline constexpr bool propagates_on_copy_assignment_v<Blocks> = std::allocator_traits<allocator_param_t<Blocks>>::propagate_on_container_copy_assignment::value;

// The vehicle's two members, the width first: initialized where they are declared, as a vector starts empty.
template<class Width, class Blocks, bool Empty>
class bit_members : public bits::detail::allocator_base_type<Blocks>
{
protected:
        // Dynamic widths only; the tag keeps the absent member distinct from any other in an enclosing layout.
        [[XSTD_NO_UNIQUE_ADDRESS]]
        Width m_size{};

        Blocks m_blocks{};

public:
        [[nodiscard]] bit_members() = default;

        template<class W, class... Args>
        [[nodiscard]] constexpr explicit bit_members(W&& w, Args&&... args) noexcept(std::is_nothrow_constructible_v<Blocks, Args...>)
                : m_size(std::forward<W>(w))
                , m_blocks(std::forward<Args>(args)...)
        {}

        [[nodiscard]] friend auto operator==(bit_members const&, bit_members const&) -> bool = default;
};

// An array at a static width: no initializer on either member, so the layout is trivially default-constructible.
template<class Width, class Blocks>
class static_bit_members : public bits::detail::allocator_base_type<Blocks>
{
protected:
        [[XSTD_NO_UNIQUE_ADDRESS]]
        Width m_size;

        // No NSDMI: a nontrivial default constructor makes GCC's constant evaluator drop T()'s zeroes.
        Blocks m_blocks;

public:
        // As std::array's: T() zeroes the blocks and T t; leaves them unwritten.
        [[nodiscard]] static_bit_members() = default;

        template<class W, class... Args>
        [[nodiscard]] constexpr explicit static_bit_members(W&& w, Args&&... args) noexcept(std::is_nothrow_constructible_v<Blocks, Args...>)
                : m_size(std::forward<W>(w))
                , m_blocks(std::forward<Args>(args)...)
        {}

        [[nodiscard]] friend auto operator==(static_bit_members const&, static_bit_members const&) -> bool = default;
};

// A capacity of nought: both members empty and overlapping, and uninitialized, which [inplace.vector.overview] asks.
template<class Width, class Blocks>
class bit_members<Width, Blocks, true> : public bits::detail::allocator_base_type<Blocks>
{
protected:
        [[XSTD_NO_UNIQUE_ADDRESS]]
        Width m_size;

#ifdef _MSC_VER
        // The MSVC ABI pads a class whose members are all [[msvc::no_unique_address]], which -Wpadded reports.
        Blocks m_blocks;
#else
        [[XSTD_NO_UNIQUE_ADDRESS]]
        Blocks m_blocks;
#endif

public:
        [[nodiscard]] bit_members() = default;

        template<class W, class... Args>
        [[nodiscard]] constexpr explicit bit_members(W&& w, Args&&... args) noexcept(std::is_nothrow_constructible_v<Blocks, Args...>)
                : m_size(std::forward<W>(w))
                , m_blocks(std::forward<Args>(args)...)
        {}

        [[nodiscard]] friend auto operator==(bit_members const&, bit_members const&) -> bool = default;
};

// Blocks of a capacity of nought, under which the width is zero without being stored.
template<class Blocks, std::size_t N>
concept zero_capacity = resizable_bit_blocks<Blocks> and N == 0UZ and bit_blocks_capacity_v<Blocks> == 0UZ;

// A size_t, widened to the blocks' alignment where they out-align one, so that the width fills what would be padding.
template<class Blocks>
using stored_width_t = std::conditional_t<
        (alignof(std::size_t) >= alignof(Blocks)), std::size_t,
        std::conditional_t<(alignof(std::uint64_t) >= alignof(Blocks)), std::uint64_t, std::ranges::range_value_t<Blocks>>>;

// The width a vehicle over these blocks stores: one that moves under growth, where it is not always zero.
template<class Blocks, std::size_t N>
using width_member_t = conditional_data_member_t<resizable_bit_blocks<Blocks> and not zero_capacity<Blocks, N>, stored_width_t<Blocks>, struct size_tag>;

// Blocks held inline and filled by the width, so that every pattern of their blocks is a value.
template<class Blocks, std::size_t N>
inline constexpr bool structural_blocks_v = false;

template<xstd::unsigned_integer Block, std::size_t K, std::size_t N>
inline constexpr bool structural_blocks_v<std::array<Block, K>, N> = (N == xstd::bit_blocks_extent_v<std::array<Block, K>>);

// Blocks held inline at a static width, which a layout with no initializer leaves as std::array leaves them.
template<class Blocks>
inline constexpr bool array_blocks_v = false;

template<xstd::unsigned_integer Block, std::size_t K>
inline constexpr bool array_blocks_v<std::array<Block, K>> = true;

// The members with no invariant to keep: public only so that the owner is structural, not for direct use.
template<class Width, class Blocks>
struct structural_bit_members : bits::detail::allocator_base_type<Blocks>
{
        // A static width's tag, with no NSDMI, so that the default constructor stays trivial.
        [[XSTD_NO_UNIQUE_ADDRESS]]
        Width m_size;

        // Trivially default-constructible, as std::array is: T() zeroes the blocks and T t; leaves them unwritten.
        Blocks m_blocks;

        [[nodiscard]] structural_bit_members() = default;

        template<class W, class... Args>
        [[nodiscard]] constexpr explicit structural_bit_members(W&& w, Args&&... args) noexcept(std::is_nothrow_constructible_v<Blocks, Args...>)
                : m_size(std::forward<W>(w))
                , m_blocks(std::forward<Args>(args)...)
        {}

        [[nodiscard]] friend auto operator==(structural_bit_members const&, structural_bit_members const&) -> bool = default;
};

// A width that grows without bound, and with it a popcount that does: where a set reading keeps its key count.
template<class Blocks, std::size_t N>
concept unbounded_width = resizable_bit_blocks<Blocks> and N == std::dynamic_extent;

// The width, the bits set within it and the blocks, each moved by every write so that size() reads the second.
template<class Width, class Blocks>
class counted_bit_members : public bits::detail::allocator_base_type<Blocks>
{
protected:
        Width m_size{};

        // The width's type, so that where blocks out-align a size_t the count fills what would be padding.
        Width m_count{};

        Blocks m_blocks{};

public:
        [[nodiscard]] counted_bit_members() = default;

        template<class W, class... Args>
        [[nodiscard]] constexpr explicit counted_bit_members(W&& w, Args&&... args) noexcept(std::is_nothrow_constructible_v<Blocks, Args...>)
                : m_size(std::forward<W>(w))
                , m_blocks(std::forward<Args>(args)...)
        {}

        [[nodiscard]] friend auto operator==(counted_bit_members const&, counted_bit_members const&) -> bool = default;
};

// Access cannot follow the width, so the base does: public members where there are no unused bits to keep clear.
template<class Blocks, std::size_t N, bool Counted>
using bit_members_t = std::conditional_t<
        structural_blocks_v<Blocks, N>,
        structural_bit_members<width_member_t<Blocks, N>, Blocks>,
        std::conditional_t<
                Counted,
                counted_bit_members<width_member_t<Blocks, N>, Blocks>,
                std::conditional_t<
                        array_blocks_v<Blocks>,
                        static_bit_members<width_member_t<Blocks, N>, Blocks>,
                        bit_members<width_member_t<Blocks, N>, Blocks, zero_capacity<Blocks, N>>>>>;

// The one vehicle: it owns the unused-tail invariant, and the key count where it keeps one, and has no iterators.
template<class Blocks, std::size_t N = default_extent_v<Blocks>, bool Counted = false>
        requires ((bit_block_range<Blocks> and owned_bit_blocks<Blocks> and admits_owner_extent<Blocks, N>()) or (borrowed_block_span<Blocks> and N == default_extent_v<Blocks>)) and
                 holds_width<std::ranges::range_value_t<Blocks>, N> and ((not Counted) or unbounded_width<Blocks, N>)
class bit_block_container : public bit_members_t<Blocks, N, Counted>
{
        using members_type = bit_members_t<Blocks, N, Counted>;
        using members_type::m_blocks;
        using members_type::m_size;

public:
        using block_type           = std::ranges::range_value_t<Blocks>;
        using block_container_type = Blocks;

        static constexpr auto bits_per_block = static_cast<std::size_t>(xstd::numeric_limits<block_type>::digits);

        // A width that is a member and moves under growth; the other run-time width is the span's own length.
        static constexpr bool has_stored_size = resizable_bit_blocks<Blocks>;
        static constexpr bool has_static_size = not has_stored_size and N != std::dynamic_extent;

        // A run-time width under a capacity the type carries, which is N and may stop short of the blocks' last bit.
        static constexpr bool has_static_capacity = has_stored_size and N != std::dynamic_extent;

        // A capacity of nought holds no position, so the width is zero without a member to store it in.
        static constexpr bool has_zero_capacity = zero_capacity<Blocks, N>;

        // The bits set, kept as a member that every write here moves, so that count() reads it rather than the blocks.
        static constexpr bool has_stored_count = Counted;

        // Every block pattern a value, so the blocks are public and the container a structural type.
        static constexpr bool is_structural = structural_blocks_v<Blocks, N>;

        [[nodiscard]] static constexpr auto static_capacity() noexcept
                -> std::size_t
                requires has_static_capacity
        {
                return N;
        }

        // The width as a type, dynamic_extent where there is none: asked before an object exists.
        static constexpr std::size_t extent = has_static_size ? N : std::dynamic_extent;

        // How many blocks a run-time width needs, none at width zero; total over every size_t, as boost spells it.
        [[nodiscard]] static constexpr auto blocks_for(std::size_t n) noexcept
                -> std::size_t
        {
                return (n / bits_per_block) + (n % bits_per_block != 0UZ ? 1UZ : 0UZ);
        }

        // The two ceilings the readings choose between, neither enforced here; the blocks' own is narrower.
        static constexpr auto max_num_blocks = std::numeric_limits<std::size_t>::max() / bits_per_block;
        static constexpr auto max_width      = max_num_blocks * bits_per_block;

        // A width whose positions a difference_type can all name, which is what std::vector<bool> refuses against.
        static constexpr auto max_addressable_num_blocks = static_cast<std::size_t>(std::numeric_limits<std::ptrdiff_t>::max()) / bits_per_block;
        static constexpr auto max_addressable_width      = max_addressable_num_blocks * bits_per_block;

        // Zero where the width is carried at run time, so an algorithm unrolls only what the type fixes.
        static constexpr auto static_num_blocks = has_static_size ? whole_blocks_width_v<block_type, N> / bits_per_block : 0UZ;

        // Reductions fold one to eight static blocks: over 500 byte blocks, the folds took GCC 15 from 0.7 GB to 14 GB.
        static constexpr bool folds_blocks = has_static_size and 0UZ < static_num_blocks and static_num_blocks <= 8UZ;

private:
        // The width is this container's, so a dynamic one answers zero here rather than compute byte_count of SIZE_MAX.
        static constexpr auto bit_extent = has_static_size ? N : 0UZ;

        static constexpr auto static_num_bits   = has_static_size ? whole_blocks_width_v<block_type, N> : 0UZ;
        static constexpr auto static_last_block = static_num_blocks - 1UZ;

        static constexpr auto left_bit = bits_per_block - 1UZ;
        static constexpr auto unit     = static_cast<block_type>(1);
        static constexpr auto zero     = static_cast<block_type>(0);
        static constexpr auto ones     = static_cast<block_type>(-1);

        static constexpr auto static_num_unused_bits = has_static_size ? static_num_bits - N : 0UZ;
        static constexpr auto static_used_bits       = shr(ones, static_num_unused_bits);
        static constexpr auto static_unused_bits     = static_cast<block_type>(~static_used_bits);
        static constexpr bool static_has_unused_bits = has_static_size and static_used_bits != ones;

        // Whether reordering the positions can move a bit: two of them, or a run-time width that can reach two.
        static constexpr bool can_permute = has_static_size ? N > 1UZ : not has_zero_capacity;

        static_assert(sizeof(stored_width_t<Blocks>) >= sizeof(std::size_t) and alignof(stored_width_t<Blocks>) >= alignof(Blocks));

        // cl rejects a member of the explicit object parameter in a trailing return type (C2228).
        template<class Self>
        using block_reference_t = std::conditional_t<
                std::is_const_v<std::remove_reference_t<Self>>, block_type const&, block_type&>;

public:
        // The two shapes a reading asks for: either family, or the field-of-bits family where integers have a door.
        template<class Bits>
        static constexpr bool exchanges_bits = has_static_size and bit_layout<Bits, bit_extent>;

        [[nodiscard]] bit_block_container()
                requires std::default_initializable<Blocks>
        = default;

        // Someone else's blocks, every bit of which is a position: nothing is copied, and there is no tail to clear.
        [[nodiscard]] constexpr explicit bit_block_container(Blocks blocks) noexcept
                requires borrowed_block_span<Blocks>
                : members_type(0UZ, blocks)
        {}

        // The width is a constructor argument exactly when it is not a template argument.
        [[nodiscard]] constexpr explicit bit_block_container(std::size_t n)
                requires has_stored_size
                : members_type(n)
        {
                check_capacity(n);

                // Grown by resize, not a count constructor: resizable_bit_blocks does not ask for one.
                m_blocks.resize(blocks_for(n), zero);
        }

        // flat_set's adopting constructor: the blocks move in whole, every bit a position, and no tail to clear.
        [[nodiscard]] constexpr bit_block_container(xstd::from_blocks_t, Blocks blocks) noexcept(std::is_nothrow_move_constructible_v<Blocks>)
                requires has_stored_size or (owned_bit_blocks<Blocks> and N == xstd::bit_blocks_extent_v<Blocks>)
                : members_type(has_stored_size ? std::ranges::size(blocks) * bits_per_block : 0UZ, std::move(blocks))
        {
                assert(num_blocks() <= max_num_blocks);
                assert(not has_static_capacity or size() <= N);
                recount();
        }

        // Any bits of a layout this width reads, assigned over unwritten blocks; for Blocks itself, adopting wins.
        template<class Bits>
                requires exchanges_bits<Bits>
        [[nodiscard]] constexpr bit_block_container(xstd::from_blocks_t, Bits const& bits) noexcept
        {
                assign_bits(bits);
        }

        // The storage's allocator, converted as [container.alloc.reqmts] converts it; a storage without one has none.
        [[nodiscard]] constexpr explicit bit_block_container(allocator_param_t<Blocks> const& alloc) noexcept(std::is_nothrow_constructible_v<Blocks, allocator_param_t<Blocks> const&>)
                requires has_stored_size and allocator_aware<Blocks>
                : members_type(0UZ, alloc)
        {}

        [[nodiscard]] constexpr bit_block_container(std::size_t n, allocator_param_t<Blocks> const& alloc)
                requires has_stored_size and allocator_aware<Blocks>
                : members_type(n, blocks_for(n), alloc)
        {
                check_capacity(n);
        }

        // flat_set's allocator-extended adopting constructor: the blocks are moved into storage the allocator provides.
        [[nodiscard]] constexpr bit_block_container(xstd::from_blocks_t, Blocks blocks, allocator_param_t<Blocks> const& alloc)
                requires has_stored_size and allocator_aware<Blocks>
                : members_type(std::ranges::size(blocks) * bits_per_block, alloc)
        {
                take_blocks(blocks);
                assert(num_blocks() <= max_num_blocks);
                recount();
        }

        // [container.alloc.reqmts]'s allocator-extended copy and move; the moved-from is left empty.
        [[nodiscard]] constexpr bit_block_container(bit_block_container const& other, allocator_param_t<Blocks> const& alloc)
                requires has_stored_size and allocator_aware<Blocks>
                : members_type(other.m_size, other.m_blocks, alloc)
        {
                store_count(other.stored_count());
        }

        [[nodiscard]] constexpr bit_block_container(bit_block_container&& other, allocator_param_t<Blocks> const& alloc)
                requires has_stored_size and allocator_aware<Blocks>
                : members_type(std::exchange(other.m_size, 0UZ), alloc)
        {
                take_blocks(other.m_blocks);
                other.m_blocks.clear();
                store_count(other.take_count());
        }

        // Declared because the moves below are; a static width keeps all four trivial where its blocks are.
        [[nodiscard]] bit_block_container(bit_block_container const&) = default;

        auto operator=(bit_block_container const&) -> bit_block_container&
                requires (not has_stored_size or has_static_capacity)
        = default;

        // Blocks that can allocate are copied before the width is assigned, so a refusal leaves both as they were.
        constexpr auto operator=(bit_block_container const& other)
                -> bit_block_container&
                requires has_stored_size and (not has_static_capacity)
        {
                if (this != &other) {
                        copy_blocks(other.m_blocks);
                        m_size = other.m_size;
                        store_count(other.stored_count());
                }
                return *this;
        }

        [[nodiscard]] bit_block_container(bit_block_container&&)
                requires (not has_stored_size or has_zero_capacity)
        = default;

        auto operator=(bit_block_container&&) -> bit_block_container&
                requires (not has_stored_size or has_zero_capacity)
        = default;

        // A run-time width leaves the source at width zero with no blocks, the state a default constructor makes.
        [[nodiscard]] constexpr bit_block_container(bit_block_container&& other) noexcept(std::is_nothrow_move_constructible_v<Blocks>)
                requires has_stored_size and (not has_zero_capacity)
                : members_type(std::exchange(other.m_size, 0UZ), std::move(other.m_blocks))
        {
                other.m_blocks.clear();
                store_count(other.take_count());
        }

        // Assigned in place: a moved-into temporary would allocate the proxy a debug MSVC vector keeps, and can throw.
        constexpr auto operator=(bit_block_container&& other) noexcept(std::is_nothrow_move_constructible_v<Blocks> and std::is_nothrow_move_assignable_v<Blocks>)
                -> bit_block_container&
                requires has_stored_size and (not has_zero_capacity)
        {
                if (this == &other) {
                        return *this;
                }
                move_blocks(other.m_blocks);
                m_size = std::exchange(other.m_size, 0UZ);
                other.m_blocks.clear();
                store_count(other.take_count());
                return *this;
        }

        // [container.reqmts] fixes the type; boost::container::small_vector hands out an allocator derived from it.
        [[nodiscard]] constexpr auto get_allocator() const noexcept
                -> allocator_param_t<Blocks>
                requires allocator_aware<Blocks> and requires (Blocks const& b) { b.get_allocator(); }
        {
                return m_blocks.get_allocator();
        }

        // flat_set's replace: the blocks come in whole, every bit a position, so there is no tail to clear.
        constexpr auto replace(Blocks&& blocks) noexcept(std::is_nothrow_move_assignable_v<Blocks>)
                -> void
                requires has_stored_size
        {
                assert(std::ranges::size(blocks) <= max_num_blocks);
                assert(not has_static_capacity or std::ranges::size(blocks) * bits_per_block <= N);
                m_blocks = std::move(blocks);
                store_size(num_blocks() * bits_per_block);
                recount();
        }

        // flat_set's extract: the blocks go out whole, tail clear, and the source is left at width zero.
        [[nodiscard]] constexpr auto extract() && noexcept(std::is_nothrow_move_constructible_v<Blocks>)
                -> Blocks
                requires has_stored_size
        {
                auto blocks = std::move(m_blocks);
                m_blocks.clear();
                store_size(0UZ);
                store_count(0UZ);
                return blocks;
        }

        // Memberwise, width first, unused bits clear; noexcept by choice, as std::array's and std::vector's == are not.
        [[nodiscard]] friend auto operator==(bit_block_container const&, bit_block_container const&) noexcept -> bool
                requires (not folds_blocks)
        = default;

        // A few static blocks: every block's xor or-ed together and tested once, where memcmp branches per block.
        [[nodiscard]] friend constexpr auto operator==(bit_block_container const& lhs, bit_block_container const& rhs) noexcept
                -> bool
                requires folds_blocks
        {
                return [&]<std::size_t... I>(std::index_sequence<I...>) -> bool {
                        // Each step cast to a block: a fold passes on an int, and absl::uint128's |= is not constexpr.
                        // block_type{}, as MSVC finds no static data member from a generic lambda in a hidden friend.
                        auto differ = block_type{};
                        ((differ = static_cast<block_type>(differ | static_cast<block_type>(lhs.m_blocks[I] ^ rhs.m_blocks[I]))), ...);
                        return differ == block_type{};
                }(std::make_index_sequence<static_num_blocks>());
        }

        // No operator<=>: the two readings order the same bits differently, so the storage picks none.

        // Saturated at the top of size_t rather than wrapped: a wrapped sum passes the ceiling it should fail.
        [[nodiscard]] static constexpr auto check_width(std::size_t n)
                -> std::size_t
        {
                if (n > max_width) {
                        throw_length_error(n);
                }
                return n;
        }

        // The same refusal against the other ceiling: [container.reqmts] puts a sequence's at max_size().
        [[nodiscard]] static constexpr auto check_addressable_width(std::size_t n)
                -> std::size_t
        {
                if (n > max_addressable_width) {
                        throw_addressable_length_error(n);
                }
                return n;
        }

        [[nodiscard]] static constexpr auto width_sum(std::size_t base, std::size_t count) noexcept
                -> std::size_t
        {
                constexpr auto top = std::numeric_limits<std::size_t>::max();
                return count > top - base ? top : base + count;
        }

        // In bits: the width, or the widest whole number of blocks the blocks and the address space allow.
        [[nodiscard]] constexpr auto max_size() const noexcept
                -> std::size_t
        {
                if constexpr (has_static_capacity) {
                        return N;
                } else if constexpr (has_stored_size) {
                        return std::ranges::min(m_blocks.max_size(), max_num_blocks) * bits_per_block;
                } else {
                        return size();
                }
        }

        // std::vector<bool>'s answer, which clamps further: a difference_type counts a random access range.
        [[nodiscard]] constexpr auto addressable_max_size() const noexcept
                -> std::size_t
        {
                return std::ranges::min(max_size(), max_addressable_width);
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> std::size_t
        {
                if constexpr (has_static_size) {
                        return N;
                } else if constexpr (has_zero_capacity) {
                        return 0UZ;
                } else if constexpr (has_stored_size) {
                        return static_cast<std::size_t>(m_size);
                } else {
                        return num_blocks() * bits_per_block;
                }
        }

        [[nodiscard]] constexpr auto num_blocks() const noexcept
                -> std::size_t
        {
                if constexpr (has_static_size) {
                        return static_num_blocks;
                } else {
                        return std::ranges::size(m_blocks);
                }
        }

        // A block, as the wrapped blocks subscript, not a bit; a writer then restores the invariant with erase_unused.
        [[nodiscard]] constexpr auto operator[](this non_volatile auto&& self, std::size_t n) noexcept
                -> block_reference_t<decltype(self)>
        {
                assert(n < self.num_blocks());
                return std::forward<decltype(self)>(self).m_blocks[n];
        }

        // The subscript as a range, so a caller writing every block writes them in one call.
        [[nodiscard]] constexpr auto blocks(this non_volatile auto&& self) noexcept
                -> std::span<std::remove_reference_t<block_reference_t<decltype(self)>>>
        {
                return {std::ranges::data(self.m_blocks), self.num_blocks()};
        }

        // Someone else's blocks as the span that borrows them, writable through a const storage as the span itself is.
        [[nodiscard]] constexpr auto borrowed_blocks() const noexcept
                -> Blocks
                requires borrowed_block_span<Blocks>
        {
                return m_blocks;
        }

        // Public, because restoring the invariant belongs to whoever wrote the blocks that broke it.
        constexpr auto erase_unused() noexcept
                -> void
        {
                if constexpr (has_static_size and static_has_unused_bits) {
                        m_blocks[static_last_block] &= static_used_bits;
                        assert(not bits::detail::block_intersects(m_blocks[static_last_block], static_unused_bits));
                } else if constexpr (has_stored_size) {
                        // The run-time twin of the arm above: what the other asks the compiler, this asks the value.
                        if (has_unused_bits()) {
                                m_blocks[last_block()] &= used_bits();
                        }
                }
        }

        // A whole field of bits in, the width being known here; bit_convert reads them out.
        template<class Bits>
                requires exchanges_bits<Bits>
        constexpr auto assign_bits(Bits const& b) noexcept
                -> void
        {
                if constexpr (fixed_blocks_source<Bits, bit_extent> and std::same_as<std::ranges::range_value_t<decltype(block_span(b))>, block_type>) {
                        // Block for block, as GCC does not fold a copy of byte_count<N> bytes back into whole blocks.
                        auto const source = block_span(b);
                        if constexpr (static_num_blocks <= 2) {
                                // A fold: constant indices let GCC's early inliner see each block as a register.
                                [&]<std::size_t... I>(std::index_sequence<I...>) -> void {
                                        ((m_blocks[I] = source[I]), ...);
                                }(std::make_index_sequence<static_num_blocks>());
                        } else {
                                // A copy vectorizes the tail that a fold of six blocks leaves scalar.
                                std::ranges::copy(source.template first<static_num_blocks>(), std::ranges::begin(m_blocks));
                        }
                        erase_unused();
                } else {
                        assign_bytes(bit_bytes<bit_extent>(b));
                }
        }

        template<std::size_t E>
                requires has_static_size
        [[nodiscard]] constexpr auto to_bytes() const noexcept
                -> std::array<unsigned char, E>
        {
                auto bytes = std::array<unsigned char, E>();
                copy_bits(m_blocks, std::span(bytes));
                return bytes;
        }

        // A block at any position: the bits [n, n + bits_per_block), the clear tail and nothing beyond.
        [[nodiscard]] constexpr auto block_at(std::size_t n) const noexcept
                -> block_type
        {
                auto const [index, offset] = index_offset(n);
                assert(index < num_blocks() and offset < bits_per_block);
                if (offset == 0UZ or index == last_block()) {
                        return shr(m_blocks[index], offset);
                }
                return straddled_block(index, bits_per_block - offset, offset);
        }

        // The write side of block_at, masked: the mask stays inside size(), so the padding above it is untouched.
        constexpr auto block_at(std::size_t n, block_type value, block_type mask) noexcept
                -> void
        {
                auto const [index, offset] = index_offset(n);
                assert(index < num_blocks());
                assert(n + bits_per_block <= size() or shr(mask, size() - n) == zero);
                auto const bits = static_cast<block_type>(value & mask);
                if (offset == 0UZ and mask == ones) {
                        m_blocks[index] = bits;
                        return;
                }

                // Each step lands back in block_type: a promoted operand is what bugprone-signed-bitwise reads.
                auto const low_kept = static_cast<block_type>(m_blocks[index] & static_cast<block_type>(~shl(mask, offset)));
                m_blocks[index]     = static_cast<block_type>(low_kept | shl(bits, offset));
                if (offset != 0UZ and index != last_block()) {
                        auto const shift      = bits_per_block - offset;
                        auto const high_kept  = static_cast<block_type>(m_blocks[index + 1UZ] & static_cast<block_type>(~shr(mask, shift)));
                        m_blocks[index + 1UZ] = static_cast<block_type>(high_kept | shr(bits, shift));
                }
        }

        // boost's ranged forms; the precondition is a subtraction, n + len being what wraps.
        constexpr auto set(std::size_t n, std::size_t len, bool value) noexcept
                -> bit_block_container&
        {
                assert(n <= size() and len <= size() - n);
                auto const before = counted_in(n, len);
                if (len != 0UZ) {
                        // The first and last blocks masked, the whole blocks between stored; one block is both ends.
                        auto const [first, head] = index_offset(n);
                        auto const [last, tail]  = index_offset(n + len - 1UZ);
                        assert(head < bits_per_block and tail < bits_per_block);
                        auto const write = [&](std::size_t index, block_type mask) -> void {
                                m_blocks[index] = static_cast<block_type>(value ? (m_blocks[index] | mask) : (m_blocks[index] & static_cast<block_type>(~mask)));
                        };
                        auto const from_head = shl(ones, head);
                        auto const to_tail   = shr(ones, left_bit - tail);
                        if (first == last) {
                                write(first, static_cast<block_type>(from_head & to_tail));
                        } else {
                                auto const blocks = std::ranges::begin(m_blocks);
                                write(first, from_head);
                                std::ranges::fill(blocks + static_cast<std::ptrdiff_t>(first + 1UZ), blocks + static_cast<std::ptrdiff_t>(last), value ? ones : zero);
                                write(last, to_tail);
                        }
                }
                store_count(stored_count() - before + (len * static_cast<std::size_t>(value)));
                return *this;
        }

        // The ranged queries beside the ranged set, read the same way: a block at a time, masked to [n, n + len).
        [[nodiscard]] constexpr auto count(std::size_t n, std::size_t len) const noexcept
                -> std::size_t
        {
                assert(n <= size() and len <= size() - n);
                if (len == 0UZ) {
                        return 0UZ;
                }
                // The first and last blocks masked, the whole blocks between counted as stored; one block is both ends.
                auto const [first, head] = index_offset(n);
                auto const [last, tail]  = index_offset(n + len - 1UZ);
                auto const from_head     = shl(ones, head);
                auto const to_tail       = shr(ones, left_bit - tail);
                if (first == last) {
                        return xstd::ranges::popcount(static_cast<block_type>(m_blocks[first] & from_head & to_tail));
                }
                auto const blocks = std::ranges::begin(m_blocks);
                auto const middle = std::ranges::subrange(blocks + static_cast<std::ptrdiff_t>(first + 1UZ), blocks + static_cast<std::ptrdiff_t>(last));
                return xstd::ranges::popcount(static_cast<block_type>(m_blocks[first] & from_head)) +
                       std::ranges::fold_left(middle | std::views::transform([](block_type block) { return xstd::ranges::popcount(block); }), 0UZ, std::plus<>()) +
                       xstd::ranges::popcount(static_cast<block_type>(m_blocks[last] & to_tail));
        }

        [[nodiscard]] constexpr auto any(std::size_t n, std::size_t len) const noexcept
                -> bool
        {
                assert(n <= size() and len <= size() - n);
                return find_block(n, len, [](block_type block, block_type mask) -> bool { return static_cast<block_type>(block & mask) != zero; });
        }

        // Not count() == len: a clear position ends it, which is what a block that is not all ones says in one test.
        [[nodiscard]] constexpr auto all(std::size_t n, std::size_t len) const noexcept
                -> bool
        {
                assert(n <= size() and len <= size() - n);
                return not find_block(n, len, [](block_type block, block_type mask) -> bool { return static_cast<block_type>(block & mask) != mask; });
        }

        // Its own 0, and the same instructions the hand-written version emitted.
        [[nodiscard]] constexpr auto find_first() const noexcept
                -> std::size_t
        {
                // Whole blocks: countr_zero of an empty block is its width, so an empty set answers size() itself.
                if constexpr (has_static_size and static_num_blocks == 1 and N == bits_per_block) {
                        return xstd::ranges::countr_zero(m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2 and N == 2UZ * bits_per_block) {
                        return m_blocks[0] != zero ? xstd::ranges::countr_zero(m_blocks[0]) : bits_per_block + xstd::ranges::countr_zero(m_blocks[1]);
                } else {
                        return inclusive_find_next(0UZ);
                }
        }

        // Inclusive, as find_first and a lower bound ask: size() is in its domain, so it guards the end.
        [[nodiscard]] constexpr auto inclusive_find_next(std::size_t n) const noexcept
                -> std::size_t
        {
                assert(n <= size());
                if (n == size()) {
                        return size();
                }
                if constexpr (has_static_size and static_num_blocks == 1) {
                        if (auto const block = shr(m_blocks[0], n); block != zero) {
                                return n + xstd::ranges::countr_zero(block);
                        }
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        // Indexed, not branched: an if cost 10 instructions at -O3.
                        auto const [index, offset] = index_offset(n);
                        if (auto const block = shr(m_blocks[index], offset); block != zero) {
                                return n + xstd::ranges::countr_zero(block);
                        }
                        if (index == 0 and m_blocks[1] != zero) {
                                return bits_per_block + xstd::ranges::countr_zero(m_blocks[1]);
                        }
                } else {
                        // No offset != 0 guard: >> 0 is the identity.
                        auto [index, offset] = index_offset(n);
                        if (auto const block = shr(m_blocks[index], offset); block != zero) {
                                return n + xstd::ranges::countr_zero(block);
                        }
                        ++index;
                        n += bits_per_block - offset;
                        // A plain index walk: drop + find_if made distance() recover the index.
                        for (auto const i : std::views::iota(index, num_blocks())) {
                                if (auto const block = m_blocks[i]; block != zero) {
                                        return n + xstd::ranges::countr_zero(block) + (bits_per_block * (i - index));
                                }
                        }
                }
                return size();
        }

        // A mask over n's own block, not a scan from n + 1: ~1 << offset is defined at every offset, so no end guard.
        [[nodiscard]] constexpr auto exclusive_find_next(std::size_t n) const noexcept
                -> std::size_t
        {
                assert(is_valid(n));
                auto const [index, offset] = index_offset(n);
                auto const block           = static_cast<block_type>(m_blocks[index] & shl(static_cast<block_type>(~unit), offset));
                if constexpr (has_static_size and static_num_blocks == 1 and N == bits_per_block) {
                        // An empty block counts every digit, which is size() here.
                        return xstd::ranges::countr_zero(block);
                } else {
                        if (block != zero) {
                                return (bits_per_block * index) + xstd::ranges::countr_zero(block);
                        }
                        if constexpr (has_static_size and static_num_blocks == 1) {
                                return size();
                        } else if constexpr (has_static_size and static_num_blocks == 2) {
                                return index == 0UZ and m_blocks[1] != zero ? bits_per_block + xstd::ranges::countr_zero(m_blocks[1]) : size();
                        } else {
                                for (auto const i : std::views::iota(index + 1UZ, num_blocks())) {
                                        if (auto const later = m_blocks[i]; later != zero) {
                                                return (bits_per_block * i) + xstd::ranges::countr_zero(later);
                                        }
                                }
                                return size();
                        }
                }
        }

        // The two ends of a non-empty container, deliberately NOT total: no empty case to answer.
        [[nodiscard]] constexpr auto find_front() const noexcept
                -> std::size_t
        {
                assert(any());
                if constexpr (has_static_size and static_num_blocks == 1) {
                        return xstd::ranges::countr_zero(m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        return m_blocks[0] != zero ? xstd::ranges::countr_zero(m_blocks[0]) : xstd::ranges::countr_zero(m_blocks[1]) + bits_per_block;
                } else {
                        // A while, not a for: any() makes a for's exit untestable.
                        auto i = 0UZ;
                        while (m_blocks[i] == zero) {
                                assert(i != last_block());
                                ++i;
                        }
                        return (bits_per_block * i) + xstd::ranges::countr_zero(m_blocks[i]);
                }
        }

        [[nodiscard]] constexpr auto find_back() const noexcept
                -> std::size_t
        {
                assert(any());
                if constexpr (has_static_size and static_num_blocks == 1) {
                        return last_bit() - xstd::ranges::countl_zero(m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        return m_blocks[1] != zero ? last_bit() - xstd::ranges::countl_zero(m_blocks[1]) : left_bit - xstd::ranges::countl_zero(m_blocks[0]);
                } else {
                        // The mirror of find_front, counting up from block i's base to drop the reversed range's term.
                        auto i = last_block();
                        while (m_blocks[i] == zero) {
                                assert(i != 0);
                                --i;
                        }
                        return (bits_per_block * i) + left_bit - xstd::ranges::countl_zero(m_blocks[i]);
                }
        }

        // The lowest set position cleared by the walk's own step, on the first block that holds one; not empty.
        constexpr auto drop_front() noexcept
                -> void
        {
                assert(any());
                if constexpr (has_static_size and static_num_blocks == 1) {
                        m_blocks[0] = xstd::bit_reset_lowest_one(m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        auto& block = m_blocks[0] != zero ? m_blocks[0] : m_blocks[1];
                        block       = xstd::bit_reset_lowest_one(block);
                } else {
                        // A while, not a for: any() makes a for's exit untestable.
                        auto i = 0UZ;
                        while (m_blocks[i] == zero) {
                                assert(i != last_block());
                                ++i;
                        }
                        m_blocks[i] = xstd::bit_reset_lowest_one(m_blocks[i]);
                }
                count_down(1UZ);
        }

        // The highest set position cleared, mirrored from the last block down; the set is not empty.
        constexpr auto drop_back() noexcept
                -> void
        {
                assert(any());
                if constexpr (has_static_size and static_num_blocks == 1) {
                        m_blocks[0] = bits::detail::drop_highest(m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        auto& block = m_blocks[1] != zero ? m_blocks[1] : m_blocks[0];
                        block       = bits::detail::drop_highest(block);
                } else {
                        auto i = last_block();
                        while (m_blocks[i] == zero) {
                                assert(i != 0);
                                --i;
                        }
                        m_blocks[i] = bits::detail::drop_highest(m_blocks[i]);
                }
                count_down(1UZ);
        }

        // Deliberately NOT total: three instructions cheaper, and rend() supplies the guard.
        [[nodiscard]] constexpr auto exclusive_find_prev(std::size_t n) const noexcept
                -> std::size_t
        {
                // States 1 <= n <= size() in one predicate, 0 - 1 being SIZE_MAX.
                assert(is_valid(n - 1));
                assert(any());
                --n;
                if constexpr (has_static_size and static_num_blocks == 1) {
                        return n - xstd::ranges::countl_zero(shl(m_blocks[0], left_bit - n));
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        // Naming the fallback block removes the general path's start-index guard.
                        auto const [index, offset] = index_offset(n);
                        if (auto const block = shl(m_blocks[index], left_bit - offset); block != zero) {
                                return n - xstd::ranges::countl_zero(block);
                        }
                        // Reaching here at index 0 would break the precondition the general path asserts instead.
                        assert(index == 1);
                        assert(m_blocks[0] != zero);
                        return left_bit - xstd::ranges::countl_zero(m_blocks[0]);
                } else {
                        auto [index, offset] = index_offset(n);
                        if (auto const reverse_offset = left_bit - offset; reverse_offset != 0) {
                                if (auto const block = shl(m_blocks[index], reverse_offset); block != zero) {
                                        return n - xstd::ranges::countl_zero(block);
                                }
                                --index;
                                n -= bits_per_block - reverse_offset;
                        }
                        // A while, not a for: the precondition makes a for's exit untestable.
                        auto i = index;
                        while (m_blocks[i] == zero) {
                                assert(i != 0);
                                --i;
                        }
                        return n - xstd::ranges::countl_zero(m_blocks[i]) - (bits_per_block * (index - i));
                }
        }

        // The total twin of exclusive_find_prev: the highest set position below n, or size() where there is none.
        [[nodiscard]] constexpr auto total_find_prev(std::size_t n) const noexcept
                -> std::size_t
        {
                assert(n <= size());
                if constexpr (has_static_size and N == 0) {
                        return size();
                } else {
                        if (n == 0UZ) {
                                return size();
                        }
                        // n - 1's own block first; one block, as at K = 1, leaves no block below it to scan.
                        auto const [index, offset] = index_offset(n - 1UZ);
                        if (auto const block = shl(m_blocks[index], left_bit - offset); block != zero) {
                                return n - 1UZ - xstd::ranges::countl_zero(block);
                        }
                        if constexpr (has_static_size and static_num_blocks == 2) {
                                return index == 1UZ and m_blocks[0] != zero ? left_bit - xstd::ranges::countl_zero(m_blocks[0]) : size();
                        } else {
                                for (auto i = index - 1UZ; i < index; --i) {
                                        if (m_blocks[i] != zero) {
                                                return (bits_per_block * i) + left_bit - xstd::ranges::countl_zero(m_blocks[i]);
                                        }
                                }
                                return size();
                        }
                }
        }

        // Total across two widths and reading-neutral: the blocks the other lacks read as zero. Growing is not here.
        constexpr auto operator&=(bit_block_container const& other) noexcept
                -> bit_block_container&
        {
                return combine(other, [](block_type& lhs, block_type rhs) -> void { lhs &= rhs; });
        }

        constexpr auto operator|=(bit_block_container const& other) noexcept
                -> bit_block_container&
        {
                return combine(other, [](block_type& lhs, block_type rhs) -> void { lhs |= rhs; });
        }

        constexpr auto operator^=(bit_block_container const& other) noexcept
                -> bit_block_container&
        {
                return combine(other, [](block_type& lhs, block_type rhs) -> void { lhs ^= rhs; });
        }

        constexpr auto operator-=(bit_block_container const& other) noexcept
                -> bit_block_container&
        {
                return combine(other, [](block_type& lhs, block_type rhs) -> void { lhs &= static_cast<block_type>(~rhs); });
        }

        // An elementwise kernel over two storages of one width: each block through f, then the padding cleared.
        template<class F>
                requires (not has_stored_count)
        constexpr auto transform(bit_block_container const& other, F f) noexcept
                -> bit_block_container&
        {
                assert(size() == other.size());
                for (auto const i : std::views::iota(0UZ, num_blocks())) {
                        m_blocks[i] = f(m_blocks[i], other.m_blocks[i]);
                }
                erase_unused();
                return *this;
        }

        // The same against one block, which is how an elementwise kernel meets a scalar.
        template<class F>
                requires (not has_stored_count)
        constexpr auto transform(F f) noexcept
                -> bit_block_container&
        {
                for (auto const i : std::views::iota(0UZ, num_blocks())) {
                        m_blocks[i] = f(m_blocks[i]);
                }
                erase_unused();
                return *this;
        }

        constexpr auto operator<<=(std::size_t n [[maybe_unused]]) noexcept
                -> bit_block_container&
        {
                assert(is_valid(n));
                // The top n positions shift out, and only they.
                count_down(counted_in(size() - n, n));
                if constexpr (has_static_size and static_num_blocks == 0) {
                        // No blocks to move, and the general arm would hand a null pointer to fill_n.
                } else if constexpr (has_static_size and static_num_blocks == 1) {
                        // m_blocks[0] <<= n narrows the promoted int, which -fsanitize=implicit-conversion aborts on.
                        m_blocks[0] = shl(m_blocks[0], n);
                } else if constexpr (folds_blocks) {
                        // Top down, so each block reads only unwritten ones: a fixed count unrolls, with no memmove.
                        auto const [n_blocks, L_shift] = xstd::div(n, bits_per_block);
                        for (auto i = static_num_blocks - 1UZ; i < static_num_blocks; --i) {
                                auto const upper = n_blocks <= i ? m_blocks[i - n_blocks] : zero;
                                auto const lower = n_blocks < i ? m_blocks[i - n_blocks - 1UZ] : zero;
                                // Two shifts, so L_shift == 0 brings in nothing without a full-width shift.
                                m_blocks[i] = static_cast<block_type>(shl(upper, L_shift) | shr(shr(lower, 1UZ), bits_per_block - 1UZ - L_shift));
                        }
                } else {
                        auto const [n_blocks, L_shift] = xstd::div(n, bits_per_block);
                        // Restated because GCC drops the range through xstd::div.
                        assert(n_blocks <= last_block());
                        if (L_shift == 0) {
                                std::shift_right(std::ranges::begin(m_blocks), std::ranges::end(m_blocks), static_cast<std::ptrdiff_t>(n_blocks));
                        } else {
                                auto const R_shift = bits_per_block - L_shift;
                                if (n_blocks == 0UZ) {
                                        // Each block from itself and the one below: one fixed offset, so it vectorizes.
                                        for (auto i = last_block(); 0UZ < i; --i) {
                                                m_blocks[i] = static_cast<block_type>(shl(m_blocks[i], L_shift) | shr(m_blocks[i - 1UZ], R_shift));
                                        }
                                        m_blocks[0] = shl(m_blocks[0], L_shift);
                                } else {
                                        for (auto i = last_block(), count = last_block() - n_blocks; i - n_blocks - 1UZ < count; --i) {
                                                // Read one block lower: the splice of [i - n_blocks - 1, i - n_blocks].
                                                m_blocks[i] = straddled_block(i - n_blocks - 1UZ, L_shift, R_shift);
                                        }
                                        m_blocks[n_blocks] = shl(m_blocks[0], L_shift);
                                }
                        }
                        std::ranges::fill_n(std::ranges::begin(m_blocks), static_cast<std::ptrdiff_t>(n_blocks), zero);
                }
                erase_unused();
                return *this;
        }

        constexpr auto operator>>=(std::size_t n [[maybe_unused]]) noexcept
                -> bit_block_container&
        {
                assert(is_valid(n));
                // The bottom n positions shift out, and only they.
                count_down(counted_in(0UZ, n));
                if constexpr (has_static_size and static_num_blocks == 0) {
                        // No blocks to move, and the general arm would hand a null pointer to fill_n.
                } else if constexpr (has_static_size and static_num_blocks == 1) {
                        // m_blocks[0] >>= n narrows the promoted int, which -fsanitize=implicit-conversion sees.
                        m_blocks[0] = shr(m_blocks[0], n);
                } else if constexpr (folds_blocks) {
                        // Bottom up, so each block reads only unwritten ones: a fixed count unrolls, with no memmove.
                        auto const [n_blocks, R_shift] = xstd::div(n, bits_per_block);
                        for (auto const i : std::views::iota(0UZ, static_num_blocks)) {
                                auto const lower = i + n_blocks < static_num_blocks ? m_blocks[i + n_blocks] : zero;
                                auto const upper = i + n_blocks + 1UZ < static_num_blocks ? m_blocks[i + n_blocks + 1UZ] : zero;
                                // Two shifts, so R_shift == 0 brings in nothing without a full-width shift.
                                m_blocks[i] = static_cast<block_type>(shr(lower, R_shift) | shl(shl(upper, 1UZ), bits_per_block - 1UZ - R_shift));
                        }
                } else {
                        auto const [n_blocks, R_shift] = xstd::div(n, bits_per_block);
                        // See operator<<=: the same bound, for the same reason.
                        assert(n_blocks <= last_block());
                        if (R_shift == 0) {
                                std::shift_left(std::ranges::begin(m_blocks), std::ranges::end(m_blocks), static_cast<std::ptrdiff_t>(n_blocks));
                        } else {
                                auto const L_shift = bits_per_block - R_shift;
                                if (n_blocks == 0UZ) {
                                        // Each block from itself and the next: a constant offset, so it vectorizes.
                                        for (auto const i : std::views::iota(0UZ, last_block())) {
                                                m_blocks[i] = static_cast<block_type>(shr(m_blocks[i], R_shift) | shl(m_blocks[i + 1UZ], L_shift));
                                        }
                                        m_blocks[last_block()] = shr(m_blocks[last_block()], R_shift);
                                } else {
                                        for (auto const i : std::views::iota(0UZ, last_block() - n_blocks)) {
                                                // block_at(i * bits_per_block + n), without recomputing the division.
                                                m_blocks[i] = straddled_block(i + n_blocks, L_shift, R_shift);
                                        }
                                        m_blocks[last_block() - n_blocks] = shr(m_blocks[last_block()], R_shift);
                                }
                        }
                        std::ranges::fill_n(std::ranges::prev(std::ranges::end(m_blocks), static_cast<std::ptrdiff_t>(n_blocks)), static_cast<std::ptrdiff_t>(n_blocks), zero);
                }
                return *this;
        }

        // Bit i takes bit (i + n) % size(), as std::ranges::rotate to begin() + n % size(); width zero is left alone.
        constexpr auto rotate(std::size_t n [[maybe_unused]]) noexcept
                -> bit_block_container&
        {
                if constexpr (can_permute) {
                        rotate_down(modulo_width(n));
                }
                return *this;
        }

        // Bit i takes bit size() - 1 - i: the blocks end for end, each block's bits too, then the padding rotated out.
        constexpr auto reverse() noexcept
                -> bit_block_container&
        {
                if constexpr (has_static_size and static_num_blocks == 1) {
                        m_blocks[0] = shr(reversed(m_blocks[0]), static_num_unused_bits);
                } else if constexpr (can_permute) {
                        std::ranges::reverse(m_blocks);
                        for (auto& block : m_blocks) {
                                block = reversed(block);
                        }
                        if constexpr (static_has_unused_bits) {
                                rotate_blocks_down(static_num_unused_bits);
                        } else if constexpr (has_stored_size) {
                                if (has_unused_bits()) {
                                        rotate_blocks_down((num_blocks() * bits_per_block) - size());
                                }
                        }
                }
                return *this;
        }

        constexpr auto set() noexcept
                -> bit_block_container&
        {
                if constexpr (has_static_size and static_num_blocks <= 2) {
                        // Written out: GCC's early inliner sizes a fill as a call, where these are one or two stores.
                        [&]<std::size_t... I>(std::index_sequence<I...>) -> void {
                                ((m_blocks[I] = I == static_last_block ? static_used_bits : ones), ...);
                        }(std::make_index_sequence<static_num_blocks>());
                } else if constexpr (has_static_size and static_has_unused_bits) {
                        std::ranges::fill_n(std::ranges::begin(m_blocks), static_cast<std::ptrdiff_t>(static_last_block), ones);
                        m_blocks[static_last_block] = static_used_bits;
                } else if constexpr (has_static_size) {
                        std::ranges::fill(m_blocks, ones);
                } else {
                        // Every block, then the tail: at width zero there are no blocks and no tail.
                        std::ranges::fill(m_blocks, ones);
                        erase_unused();
                }
                store_count(size());
                assert(all());
                return *this;
        }

        constexpr auto reset() noexcept
                -> bit_block_container&
        {
                if constexpr (has_static_size and static_num_blocks <= 2) {
                        // Written out: GCC's early inliner sizes a fill as a call, where these are one or two stores.
                        [&]<std::size_t... I>(std::index_sequence<I...>) -> void {
                                ((m_blocks[I] = zero), ...);
                        }(std::make_index_sequence<static_num_blocks>());
                } else {
                        std::ranges::fill(m_blocks, zero);
                }
                store_count(0UZ);
                assert(none());
                return *this;
        }

        constexpr auto flip() noexcept
                -> bit_block_container&
        {
                if constexpr (has_static_size and static_num_blocks == 1) {
                        m_blocks[0] = static_cast<block_type>(~m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        m_blocks[0] = static_cast<block_type>(~m_blocks[0]);
                        m_blocks[1] = static_cast<block_type>(~m_blocks[1]);
                } else if constexpr (not(has_static_size and N == 0)) {
                        for (auto const i : std::views::iota(0UZ, num_blocks())) {
                                m_blocks[i] = static_cast<block_type>(~m_blocks[i]);
                        }
                }
                erase_unused();
                store_count(size() - stored_count());
                return *this;
        }

        constexpr auto swap(bit_block_container& other) noexcept(noexcept(std::ranges::swap(this->m_size, other.m_size)) and (swaps_without_throwing_v<Blocks> or noexcept(std::ranges::swap(this->m_blocks, other.m_blocks))))
                -> void
        {
                // m_size is empty_type under a static width, and swapping that is a no-op.
                std::ranges::swap(this->m_size, other.m_size);
                std::ranges::swap(this->m_blocks, other.m_blocks);
                if constexpr (has_stored_count) {
                        std::ranges::swap(this->m_count, other.m_count);
                }
        }

        // ranges::swap finds a free swap by ADL and a member never, so the member is reached through this.
        friend constexpr auto swap(bit_block_container& x, bit_block_container& y) noexcept(noexcept(x.swap(y)))
                -> void
        {
                x.swap(y);
        }

        // Growth, at a run-time width alone; every path leaves the unused tail clear.
        constexpr auto resize(std::size_t n, bool value = false)
                -> void
                requires has_stored_size
        {
                // The ceiling first, so a width this storage cannot count throws before anything below is written.
                resize_to(n, value);
        }

        // Widen to the other's largest element, not its size(); a static width has nothing to widen.
        constexpr auto grow_to_admit(bit_block_container const& other [[maybe_unused]]) noexcept(not has_stored_size)
                -> void
        {
                if constexpr (has_stored_size) {
                        if (not other.any()) {
                                return;
                        }
                        if (auto const n = other.exclusive_find_prev(other.size()) + 1UZ; n > this->size()) {
                                resize_to(n, false);
                        }
                }
        }

        // Width zero and no blocks: the same object a default constructor makes.
        constexpr auto clear()
                -> void
                requires has_stored_size
        {
                resize_to(0UZ, false);
        }

        constexpr auto push_back(bool value)
                -> void
                requires has_stored_size
        {
                resize(size() + 1UZ, value);
        }

        constexpr auto pop_back()
                -> void
                requires has_stored_size
        {
                XSTD_BITS_ASSERT(size() != 0UZ);
                resize_to(size() - 1UZ, false);
        }

        // Boost's append: the block's bits become [size(), size() + bits_per_block), split where unaligned.
        constexpr auto append(block_type value)
                -> void
                requires has_stored_size
        {
                check_capacity(size() + bits_per_block);
                auto const offset = size() % bits_per_block;
                if (offset != 0UZ) {
                        // Pushed first, as boost's is, so a refused push leaves the old last block's unused bits clear.
                        m_blocks.push_back(shr(value, bits_per_block - offset));
                        m_blocks[last_block() - 1UZ] |= shl(value, offset);
                } else {
                        m_blocks.push_back(value);
                }
                store_size(size() + bits_per_block);
                count_up(xstd::ranges::popcount(value));
        }

        // In bits, where the blocks have the member: vector and inplace_vector do, array does not.
        constexpr auto reserve(std::size_t n)
                -> void
                requires has_stored_size and requires (Blocks& b) { b.reserve(blocks_for(n)); }
        {
                check_capacity(n);
                m_blocks.reserve(blocks_for(n));
        }

        [[nodiscard]] constexpr auto capacity() const noexcept
                -> std::size_t
                requires has_stored_size and requires (Blocks const& b) { b.capacity(); }
        {
                if constexpr (has_static_capacity) {
                        return N;
                } else {
                        return m_blocks.capacity() * bits_per_block;
                }
        }

        constexpr auto shrink_to_fit()
                -> void
                requires has_stored_size and requires (Blocks& b) { b.shrink_to_fit(); }
        {
                m_blocks.shrink_to_fit();
        }

        constexpr auto set(std::size_t n) noexcept
                -> bit_block_container&
        {
                assert(is_valid(n));
                auto&& [block, mask] = block_mask(n);
                if constexpr (has_stored_count) {
                        count_up(static_cast<std::size_t>(not bits::detail::block_intersects(block, mask)));
                }
                block |= mask;
                assert(test(n));
                return *this;
        }

        [[nodiscard]] constexpr auto insert(std::size_t n) noexcept
                -> bool
        {
                assert(is_valid(n));
                auto&& [block, mask] = block_mask(n);
                auto const inserted  = not bits::detail::block_intersects(block, mask);
                block |= mask;
                count_up(static_cast<std::size_t>(inserted));
                assert(test(n));
                return inserted;
        }

        // insert(n) above is partial, n being a precondition; this one is total, growing a run-time width.
        constexpr auto growing_insert(std::size_t n) noexcept(not has_stored_size)
                -> bool
        {
                if constexpr (has_stored_size) {
                        if (n >= size()) {
                                // width_sum, not n + 1: at the top of size_t n + 1 is a width of zero.
                                resize(width_sum(n, 1UZ));
                                set(n);
                                return true;
                        }
                }
                return insert(n);
        }

        // set(n) and reset(n) under one name, for a reading holding the value rather than the verb.
        constexpr auto assign(std::size_t n, bool value) noexcept
                -> bit_block_container&
        {
                return value ? set(n) : reset(n);
        }

        // The bulk counterpart: set(bool) would be ambiguous with set(std::size_t) for a literal 0.
        constexpr auto fill(bool value) noexcept
                -> bit_block_container&
        {
                return value ? set() : reset();
        }

        constexpr auto reset(std::size_t n) noexcept
                -> bit_block_container&
        {
                assert(is_valid(n));
                auto&& [block, mask] = block_mask(n);
                if constexpr (has_stored_count) {
                        count_down(static_cast<std::size_t>(bits::detail::block_intersects(block, mask)));
                }
                block &= static_cast<block_type>(~mask);
                assert(not test(n));
                return *this;
        }

        [[nodiscard]] constexpr auto erase(std::size_t n) noexcept
                -> bool
        {
                assert(is_valid(n));
                auto&& [block, mask] = block_mask(n);
                auto const erased    = bits::detail::block_intersects(block, mask);
                block &= static_cast<block_type>(~mask);
                count_down(static_cast<std::size_t>(erased));
                assert(not test(n));
                return erased;
        }

        constexpr auto flip(std::size_t n) noexcept
                -> bit_block_container&
        {
                assert(is_valid(n));
                auto&& [block, mask] = block_mask(n);
                if constexpr (has_stored_count) {
                        // Up one for a bit that was clear and down one for a bit that was set, without a branch.
                        count_up(1UZ);
                        count_down(2UZ * static_cast<std::size_t>(bits::detail::block_intersects(block, mask)));
                }
                block ^= mask;
                return *this;
        }

        // test reads a bit as bool, where std::bitset's subscript gives a proxy and this one a block.
        [[nodiscard]] constexpr auto test(std::size_t n) const noexcept
                -> bool
        {
                assert(is_valid(n));
                // The block shifted down to its low bit, which x86-64 tests with one bt where a built mask takes two.
                auto const [index, offset] = index_offset(n);
                return bits::detail::block_intersects(shr(m_blocks[index], offset), unit);
        }

        [[nodiscard]] constexpr auto count() const noexcept
                -> std::size_t
        {
                if constexpr (has_stored_count) {
                        assert(stored_count() == count_blocks());
                        return stored_count();
                } else {
                        return count_blocks();
                }
        }

        // Public for the reason erase_unused is: whoever writes the blocks directly restores the count they moved.
        constexpr auto recount() noexcept
                -> void
        {
                if constexpr (has_stored_count) {
                        store_count(count_blocks());
                }
        }

        [[nodiscard]] constexpr auto all() const noexcept
                -> bool
        {
                if constexpr (folds_blocks) {
                        // Every block and-ed together with its padding filled in, and tested once: no branch per block.
                        return [&]<std::size_t... I>(std::index_sequence<I...>) -> bool {
                                auto every = ones;
                                ((every = static_cast<block_type>(every & static_cast<block_type>(m_blocks[I] | (I == static_last_block ? static_unused_bits : zero)))), ...);
                                return every == ones;
                        }(std::make_index_sequence<static_num_blocks>());
                } else {
                        // Many blocks, or a run-time width: stop at the first block that is not all ones.
                        return num_blocks() == 0UZ or (all_but_last_are_ones() and m_blocks[last_block()] == used_bits());
                }
        }

        [[nodiscard]] constexpr auto any() const noexcept
                -> bool
        {
                return not none();
        }

        [[nodiscard]] constexpr auto none() const noexcept
                -> bool
        {
                if constexpr (folds_blocks) {
                        // Every block or-ed together and tested once, where all_of branches on each block.
                        return [&]<std::size_t... I>(std::index_sequence<I...>) -> bool {
                                auto some = zero;
                                ((some = static_cast<block_type>(some | m_blocks[I])), ...);
                                return some == zero;
                        }(std::make_index_sequence<static_num_blocks>());
                } else {
                        // Many blocks, or a run-time width: stop at the first set block.
                        return std::ranges::all_of(m_blocks, [](auto block) -> bool { return block == zero; });
                }
        }

        // The first block at which two values differ, with that block's xor; equal values answer a zero xor.
        [[nodiscard]] constexpr auto first_difference(bit_block_container const& other) const noexcept
                -> std::pair<std::size_t, block_type>
        {
                if constexpr (has_static_size and static_num_blocks == 1) {
                        return {0UZ, static_cast<block_type>(this->m_blocks[0] ^ other.m_blocks[0])};
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        if (auto const diff = static_cast<block_type>(this->m_blocks[0] ^ other.m_blocks[0]); diff != zero) {
                                return {0UZ, diff};
                        }
                        return {1UZ, static_cast<block_type>(this->m_blocks[1] ^ other.m_blocks[1])};
                } else {
                        // No blocks is width zero, which has no position to differ at.
                        if (num_blocks() == 0UZ) {
                                return {0UZ, zero};
                        }
                        auto const last = num_blocks() - 1UZ;
                        for (auto const i : std::views::iota(0UZ, last)) {
                                if (auto const diff = static_cast<block_type>(this->m_blocks[i] ^ other.m_blocks[i]); diff != zero) {
                                        return {i, diff};
                                }
                        }
                        return {last, static_cast<block_type>(this->m_blocks[last] ^ other.m_blocks[last])};
                }
        }

        // Whether any position strictly above the given one is set, which one shift down leaves.
        [[nodiscard]] constexpr auto any_above(std::size_t index, std::size_t offset) const noexcept
                -> bool
        {
                assert(not test((index * bits_per_block) + offset));
                if (shr(m_blocks[index], offset) != zero) {
                        return true;
                }
                if constexpr (has_static_size and static_num_blocks == 1) {
                        return false;
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        return index == 0UZ and m_blocks[1] != zero;
                } else {
                        return std::ranges::any_of(std::views::iota(index + 1UZ, num_blocks()), [this](std::size_t i) -> bool { return m_blocks[i] != zero; });
                }
        }

        // Comparing two widths needs blocks one storage lacks; reading them as zero is the invariant restated.
        [[nodiscard]] constexpr auto padded_block(std::size_t index) const noexcept
                -> block_type
        {
                return index < num_blocks() ? m_blocks[index] : zero;
        }

        // Whether any block in the half-open range is set; an empty or inverted range answers no.
        [[nodiscard]] constexpr auto any_block_set(std::size_t first, std::size_t last) const noexcept
                -> bool
        {
                return std::ranges::any_of(std::views::iota(first, std::ranges::max(first, last)), [this](std::size_t index) -> bool { return m_blocks[index] != zero; });
        }

        // any_above with no precondition: the position may lie past this storage's last block.
        [[nodiscard]] constexpr auto padded_any_above(std::size_t index, std::size_t offset) const noexcept
                -> bool
        {
                auto const n = num_blocks();
                if (index < n and shr(m_blocks[index], offset) != zero) {
                        return true;
                }
                return any_block_set(std::ranges::min(index + 1UZ, n), n);
        }

        // The lowest block at which two storages differ, or n when they hold the same positions.
        [[nodiscard]] constexpr auto padded_first_difference(bit_block_container const& other, std::size_t n) const noexcept
                -> std::size_t
        {
                auto const blocks = std::views::iota(0UZ, n);
                auto const found  = std::ranges::find_if(blocks, [&](std::size_t index) -> bool { return this->padded_block(index) != other.padded_block(index); });
                return found == std::ranges::end(blocks) ? n : *found;
        }

        // A block's bits end for end, as log2(digits) swaps of ever narrower halves where the width has them.
        [[nodiscard]] static constexpr auto reversed(block_type block) noexcept
                -> block_type
        {
                if constexpr (std::has_single_bit(bits_per_block)) {
                        auto mask = shr(ones, bits_per_block / 2UZ);
                        for (auto width = bits_per_block / 2UZ; 0UZ < width; width /= 2UZ) {
                                block = static_cast<block_type>(static_cast<block_type>(shr(block, width) & mask) | shl(static_cast<block_type>(block & mask), width));
                                mask  = static_cast<block_type>(mask ^ shl(mask, width / 2UZ));
                        }
                        return block;
                } else {
                        // A width with no halves to swap, as a bit-precise block may have: one position at a time.
                        auto reversed_block = zero;
                        for (auto const i : std::views::iota(0UZ, bits_per_block)) {
                                if (bits::detail::block_intersects(block, shl(unit, i))) {
                                        reversed_block = static_cast<block_type>(reversed_block | shl(unit, left_bit - i));
                                }
                        }
                        return reversed_block;
                }
        }

private:
        // The four compound operators' one kernel: unrolled at one and two static blocks, else a loop.
        template<class Op>
        constexpr auto combine(bit_block_container const& other [[maybe_unused]], Op op [[maybe_unused]]) noexcept
                -> bit_block_container&
        {
                if constexpr (has_static_size and static_num_blocks == 1) {
                        op(this->m_blocks[0], other.m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        // Both operand blocks loaded first, so no store through this can alias them.
                        auto const rhs0 = other.m_blocks[0];
                        auto const rhs1 = other.m_blocks[1];
                        op(this->m_blocks[0], rhs0);
                        op(this->m_blocks[1], rhs1);
                } else if constexpr (has_static_size and N != 0) {
                        for (auto const i : std::views::iota(0UZ, num_blocks())) {
                                op(this->m_blocks[i], other.m_blocks[i]);
                        }
                } else if constexpr (not has_static_size and not has_zero_capacity) {
                        if (this->size() != other.size()) {
                                combine_blocks(op, [&](std::size_t i) -> block_type { return other.padded_block(i); });
                        } else {
                                combine_blocks(op, [&](std::size_t i) -> block_type { return other.m_blocks[i]; });
                        }
                }
                return *this;
        }

        // A run-time width's loop, which sums the kept count in the same pass that writes the blocks.
        template<class Op, class Operand>
        constexpr auto combine_blocks(Op op, Operand operand) noexcept
                -> void
        {
                if constexpr (has_stored_count) {
                        auto kept = 0UZ;
                        for (auto const i : std::views::iota(0UZ, num_blocks())) {
                                op(this->m_blocks[i], operand(i));
                                kept += xstd::ranges::popcount(this->m_blocks[i]);
                        }
                        store_count(kept);
                } else {
                        for (auto const i : std::views::iota(0UZ, num_blocks())) {
                                op(this->m_blocks[i], operand(i));
                        }
                }
        }

        // The blocks refuse growth a whole block at a time, so a capacity short of their last bit is held here.
        static constexpr auto check_capacity(std::size_t n [[maybe_unused]])
                -> void
        {
                if constexpr (has_static_capacity) {
                        if (n > N) {
                                bits::detail::throw_exception(std::bad_alloc());
                        }
                }
        }

        template<std::size_t E>
                requires has_static_size
        constexpr auto assign_bytes(std::array<unsigned char, E> const& bytes) noexcept
                -> void
        {
                std::ranges::fill(m_blocks, zero);
                copy_bits(bytes, std::span(m_blocks));

                // The source keeps its own tail clear, so this restores nothing where the two widths agree.
                erase_unused();
        }

        // Into an unequal allocator the blocks are copied, where boost::container::small_vector takes the storage.
        constexpr auto take_blocks(Blocks& source)
                -> void
        {
                if constexpr (not std::allocator_traits<typename Blocks::allocator_type>::is_always_equal::value) {
                        if (m_blocks.get_allocator() != source.get_allocator()) {
                                m_blocks.resize(std::ranges::size(source));
                                std::ranges::copy(source, std::ranges::begin(m_blocks));
                                return;
                        }
                }
                m_blocks = std::move(source);
        }

        // Under the allocator held: copied in place where the capacity suffices, else built in full and then moved in.
        constexpr auto assign_blocks(Blocks const& source)
                -> void
        {
                if constexpr (requires (Blocks const& b) { b.capacity(); }) {
                        if (std::ranges::size(source) <= m_blocks.capacity()) {
                                m_blocks.resize(std::ranges::size(source), zero);
                                std::ranges::copy(source, std::ranges::begin(m_blocks));
                                return;
                        }
                }
                if constexpr (allocator_aware<Blocks>) {
                        m_blocks = Blocks(source, m_blocks.get_allocator());
                } else {
                        m_blocks = Blocks(source);
                }
        }

        // A propagating allocator that differs comes over with a copy built under it, else the one held stays.
        constexpr auto copy_blocks(Blocks const& source)
                -> void
        {
                if constexpr (propagates_on_copy_assignment_v<Blocks>) {
                        using traits = std::allocator_traits<typename Blocks::allocator_type>;
                        if (m_blocks.get_allocator() != source.get_allocator()) {
                                if constexpr (traits::propagate_on_container_move_assignment::value) {
                                        m_blocks = Blocks(source, source.get_allocator());
                                } else if constexpr (traits::propagate_on_container_swap::value) {
                                        auto blocks = Blocks(source, source.get_allocator());
                                        std::ranges::swap(m_blocks, blocks);
                                } else {
                                        // Nothing installs this allocator without a step that throws: basic only.
#if XSTD_BITS_HAS_EXCEPTIONS
                                        try {
                                                m_blocks = source;
                                        } catch (...) {
                                                m_blocks.clear();
                                                m_size = 0UZ;
                                                store_count(0UZ);
                                                throw;
                                        }
#else
                                        m_blocks = source;
#endif
                                }
                                return;
                        }
                }
                assign_blocks(source);
        }

        // Taken whole where the allocators allow, else copied under the one held, which stays.
        constexpr auto move_blocks(Blocks& source)
                -> void
        {
                if constexpr (not std::is_nothrow_move_assignable_v<Blocks>) {
                        if (m_blocks.get_allocator() != source.get_allocator()) {
                                assign_blocks(source);
                                return;
                        }
                }
                m_blocks = std::move(source);
        }

        // The block straddling index and index + 1, spliced from a shift up and a shift down.
        [[nodiscard]] constexpr auto straddled_block(std::size_t index, std::size_t L_shift, std::size_t R_shift) const noexcept
                -> block_type
        {
                assert(L_shift + R_shift == bits_per_block);
                assert(0UZ < R_shift and R_shift < bits_per_block);
                assert(index + 1UZ < num_blocks());
                return static_cast<block_type>(
                        shl(m_blocks[index + 1UZ], L_shift) |
                        shr(m_blocks[index], R_shift)
                );
        }

        // n modulo the width, where a run-time width of zero takes no modulo and answers zero.
        [[nodiscard]] constexpr auto modulo_width(std::size_t n) const noexcept
                -> std::size_t
        {
                if constexpr (not has_static_size) {
                        if (size() == 0UZ) {
                                return 0UZ;
                        }
                }
                return n % size();
        }

        // A turn towards position zero by n < size(): whole blocks, the bits within them, then the padding closed.
        constexpr auto rotate_down(std::size_t n) noexcept
                -> void
        {
                assert(n == 0UZ or is_valid(n));
                if (n == 0UZ) {
                        return;
                }
                if constexpr (has_static_size and static_num_blocks == 1) {
                        m_blocks[0] = static_cast<block_type>(shr(m_blocks[0], n) | shl(m_blocks[0], N - n));
                } else {
                        auto const [n_blocks, R_shift] = xstd::div(n, bits_per_block);
                        std::ranges::rotate(m_blocks, std::ranges::next(std::ranges::begin(m_blocks), static_cast<std::ptrdiff_t>(n_blocks)));
                        if (R_shift != 0UZ) {
                                rotate_blocks_down(R_shift);
                        }
                        if constexpr (static_has_unused_bits) {
                                close_padding(n);
                        } else if constexpr (has_stored_size) {
                                if (has_unused_bits()) {
                                        close_padding(n);
                                }
                        }
                }
                erase_unused();
        }

        // Every block's bits R_shift lower, the lowest of the first block wrapping round into the top of the last.
        constexpr auto rotate_blocks_down(std::size_t R_shift) noexcept
                -> void
        {
                auto const L_shift = bits_per_block - R_shift;
                auto const first   = m_blocks[0];
                for (auto const i : std::views::iota(0UZ, last_block())) {
                        m_blocks[i] = straddled_block(i, L_shift, R_shift);
                }
                m_blocks[last_block()] = static_cast<block_type>(shl(first, L_shift) | shr(m_blocks[last_block()], R_shift));
        }

        // After all the blocks' bits turn by n, the n that wrapped sit above the clear padding, and move down onto it.
        constexpr auto close_padding(std::size_t n) noexcept
                -> void
        {
                auto const gap = (num_blocks() * bits_per_block) - size();
                for_each_block(size() - n, n, [&](std::size_t pos, block_type mask) -> void { block_at(pos, block_at(pos + gap), mask); });
        }

        [[nodiscard]] constexpr auto last_block() const noexcept
                -> std::size_t
        {
                return num_blocks() - 1UZ;
        }

        [[nodiscard]] constexpr auto last_bit() const noexcept
                -> std::size_t
        {
                return (num_blocks() * bits_per_block) - 1UZ;
        }

        // The blocks a range of positions spans, each with its mask: a head to a block boundary, whole blocks, a tail.
        template<class F>
        constexpr auto for_each_block(std::size_t n, std::size_t len, F f) const noexcept
                -> void
        {
                for_each_chunk<bits_per_block>(n, len, [&](std::size_t k, std::size_t count) -> void { f(n + k, partial_block_mask<block_type>(count)); });
        }

        // Whether a block of [n, n + len), masked to the range, satisfies pred; the first that does ends the walk.
        template<class Pred>
        [[nodiscard]] constexpr auto find_block(std::size_t n, std::size_t len, Pred pred) const noexcept
                -> bool
        {
                if (len == 0UZ) {
                        return false;
                }
                // The first and last blocks masked, the whole blocks between asked as stored; one block is both ends.
                auto const [first, head] = index_offset(n);
                auto const [last, tail]  = index_offset(n + len - 1UZ);
                auto const from_head     = shl(ones, head);
                auto const to_tail       = shr(ones, left_bit - tail);
                if (first == last) {
                        return pred(m_blocks[first], static_cast<block_type>(from_head & to_tail));
                }
                auto const blocks = std::ranges::begin(m_blocks);
                auto const middle = std::ranges::subrange(blocks + static_cast<std::ptrdiff_t>(first + 1UZ), blocks + static_cast<std::ptrdiff_t>(last));
                return pred(m_blocks[first], from_head) or std::ranges::any_of(middle, [&](block_type block) -> bool { return pred(block, ones); }) or pred(m_blocks[last], to_tail);
        }

        [[nodiscard]] constexpr auto all_but_last_are_ones() const noexcept
                -> bool
        {
                auto const first = std::ranges::begin(m_blocks);
                return std::ranges::all_of(first, first + static_cast<std::ptrdiff_t>(last_block()), [](auto block) { return block == ones; });
        }

        // Whether the blocks hold more bits than the width names; width zero is why it is not a modulo.
        [[nodiscard]] constexpr auto has_unused_bits() const noexcept
                -> bool
        {
                return num_blocks() * bits_per_block != size();
        }

        // static_used_bits at a run-time width; every caller has a block, so the width is not zero.
        [[nodiscard]] constexpr auto used_bits() const noexcept
                -> block_type
        {
                assert(size() != 0UZ);
                return shr(ones, (num_blocks() * bits_per_block) - size());
        }

        [[nodiscard]] constexpr auto is_valid(std::size_t n [[maybe_unused]]) const noexcept
                -> bool
        {
                if constexpr (has_static_size and N == 0) {
                        // Unreachable: only an assert calls is_valid, and MSVC's /W4 rejects a bare n < N (C4296).
                        return false; // GCOVR_EXCL_LINE
                } else {
                        return n < size();
                }
        }

        [[nodiscard]] static constexpr auto index_offset(std::size_t n) noexcept
                -> xstd::div_result<std::size_t>
        {
                if constexpr (has_static_size and static_num_blocks == 1) {
                        return {.quotient = 0UZ, .remainder = n};
                } else {
                        return xstd::div(n, bits_per_block);
                }
        }

        [[nodiscard]] constexpr auto block_mask(this non_volatile auto&& self, std::size_t n) noexcept
                -> std::pair<block_reference_t<decltype(self)>, block_type>
        {
                auto const [index, offset] = index_offset(n);
                return {std::forward<decltype(self)>(self).m_blocks[index], shl(unit, offset)};
        }

        // The growth itself, over a width already known to be one this storage can count.
        constexpr auto resize_to(std::size_t n, bool value)
                -> void
                requires has_stored_size
        {
                check_capacity(n);
                // Positions [n, size()) leave and [size(), n) arrive holding value, counted once the growth succeeds.
                auto const kept    = std::ranges::min(n, size());
                auto const leaving = counted_in(kept, size() - kept);
                auto const arrived = (std::ranges::max(n, size()) - size()) * static_cast<std::size_t>(value);
                auto const count   = blocks_for(n);
                if (value and n > size()) {
                        // Which bits become new is read off the old width, and written only once the blocks have grown.
                        auto const partial   = has_unused_bits();
                        auto const tail      = partial ? static_cast<block_type>(~used_bits()) : zero;
                        auto const old_count = num_blocks();
                        m_blocks.resize(count, ones);
                        if (partial) {
                                m_blocks[old_count - 1UZ] |= tail;
                        }
                } else {
                        // No new block can be a one here: either the value is false or the width is not growing.
                        m_blocks.resize(count, zero);
                }
                store_size(n);
                erase_unused();
                store_count(stored_count() - leaving + arrived);
        }

        // The width written back, where there is one to write: a capacity of nought's is zero without a member.
        constexpr auto store_size(std::size_t n [[maybe_unused]]) noexcept
                -> void
        {
                if constexpr (has_zero_capacity) {
                        assert(n == 0UZ);
                } else {
                        m_size = n;
                }
        }

        // The kept count, where there is one: each writer below moves it by what the write changed.
        [[nodiscard]] constexpr auto stored_count() const noexcept
                -> std::size_t
        {
                if constexpr (has_stored_count) {
                        return static_cast<std::size_t>(this->m_count);
                } else {
                        return 0UZ;
                }
        }

        constexpr auto store_count(std::size_t n [[maybe_unused]]) noexcept
                -> void
        {
                if constexpr (has_stored_count) {
                        this->m_count = n;
                }
        }

        // The bits set in [n, n + len) where a count is kept, read before a write over that range changes them.
        [[nodiscard]] constexpr auto counted_in(std::size_t n [[maybe_unused]], std::size_t len [[maybe_unused]]) const noexcept
                -> std::size_t
        {
                if constexpr (has_stored_count) {
                        return count(n, len);
                } else {
                        return 0UZ;
                }
        }

        // The bits above the width, all in the last block: what erase_unused takes from a count that included them.
        [[nodiscard]] constexpr auto counted_above() const noexcept
                -> std::size_t
        {
                if constexpr (has_stored_count) {
                        if (has_unused_bits()) {
                                return xstd::ranges::popcount(static_cast<block_type>(m_blocks[last_block()] & static_cast<block_type>(~used_bits())));
                        }
                }
                return 0UZ;
        }

        // A moved-from source keeps no bits, so its count goes with its blocks.
        [[nodiscard]] constexpr auto take_count() noexcept
                -> std::size_t
        {
                auto const n = stored_count();
                store_count(0UZ);
                return n;
        }

        constexpr auto count_up(std::size_t n [[maybe_unused]]) noexcept
                -> void
        {
                if constexpr (has_stored_count) {
                        store_count(stored_count() + n);
                }
        }

        constexpr auto count_down(std::size_t n [[maybe_unused]]) noexcept
                -> void
        {
                if constexpr (has_stored_count) {
                        assert(n <= stored_count());
                        store_count(stored_count() - n);
                }
        }

        // The popcount itself, which count() answers with where no count is kept.
        [[nodiscard]] constexpr auto count_blocks() const noexcept
                -> std::size_t
        {
                if constexpr (has_static_size and N == 0) {
                        return 0UZ;
                } else if constexpr (has_static_size and static_num_blocks == 1) {
                        return xstd::ranges::popcount(m_blocks[0]);
                } else if constexpr (has_static_size and static_num_blocks == 2) {
                        return xstd::ranges::popcount(m_blocks[0]) + xstd::ranges::popcount(m_blocks[1]);
                } else {
                        return std::ranges::fold_left(
                                m_blocks | std::views::transform([](auto block) { return xstd::ranges::popcount(block); }),
                                0UZ, std::plus<>()
                        );
                }
        }

        // std::length_error, what a container throws for a size it cannot represent; the readings inherit it.
        [[noreturn]] XSTD_BITS_COLD static constexpr auto throw_length_error(std::size_t n, std::source_location const& loc = std::source_location::current())
                -> void
        {
                bits::detail::throw_exception(
                        std::length_error(
                                bits::detail::refusal_message(loc, "argument ‘n‘ is no width this storage can count", n, ">", max_width)
                        )
                );
        }

        // The same, against the ceiling a difference_type sets rather than the one a size_t sets.
        [[noreturn]] XSTD_BITS_COLD static constexpr auto throw_addressable_length_error(std::size_t n, std::source_location const& loc = std::source_location::current())
                -> void
        {
                bits::detail::throw_exception(
                        std::length_error(
                                bits::detail::refusal_message(loc, "argument ‘n‘ is no width a distance can name", n, ">", max_addressable_width)
                        )
                );
        }
};

// One block deduces the array of one block, at the block's width.
template<xstd::unsigned_integer Block>
bit_block_container(xstd::from_blocks_t, Block) -> bit_block_container<std::array<Block, 1>>;

// A built-in array of blocks deduces the std::array of the same blocks.
template<xstd::unsigned_integer Block, std::size_t K>
bit_block_container(xstd::from_blocks_t, Block const (&)[K]) -> bit_block_container<std::array<Block, K>>; // NOLINT(modernize-avoid-c-arrays): a built-in array is what it reads.

// The one vehicle and nothing else, const where a view over a const owner names it.
template<class T>
inline constexpr bool is_bit_block_container_v = false;

template<class Blocks, std::size_t N, bool Counted>
inline constexpr bool is_bit_block_container_v<bit_block_container<Blocks, N, Counted>> = true;

template<class T>
concept bit_block_container_type = is_bit_block_container_v<std::remove_const_t<T>>;

// The storage a set reading holds over these blocks: the key count kept exactly where the width grows unbounded.
template<class Blocks, std::size_t N = default_extent_v<Blocks>>
using set_bits_t = bit_block_container<Blocks, N, unbounded_width<Blocks, N>>;

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_BIT_BLOCK_CONTAINER_HPP
