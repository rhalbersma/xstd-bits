//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_SET_DETAIL_SET_ADAPTOR_HPP
#define XSTD_BITS_BIT_SET_DETAIL_SET_ADAPTOR_HPP

#include <xstd/bits/bit_set/detail/bit_key_mapping.hpp> // bit_key_mapping
#include <xstd/bits/bit_set/detail/is_key.hpp>          // is_key
#include <xstd/bits/detail/adapted_bits.hpp>            // adapted_bits
#include <xstd/bits/detail/allocator_base_type.hpp>     // allocator_aware, allocator_base_type, allocator_param_t
#include <xstd/bits/detail/assert.hpp>                  // XSTD_BITS_ASSERT
#include <xstd/bits/detail/bit_block_container.hpp>     // bit_block_container_type
#include <xstd/bits/detail/bit_blocks.hpp>              // bit_blocks
#include <xstd/bits/detail/bit_index_mapping.hpp>       // bit_index_mapping
#include <xstd/bits/detail/bit_mask_mapping.hpp>        // bit_mask_mapping
#include <xstd/bits/detail/borrowed_bits.hpp>           // borrow_bits, borrowable_block, borrowable_blocks, borrowed_bits_t
#include <xstd/bits/detail/comparisons.hpp>             // numeric_three_way, set_equal, three_way
#include <xstd/bits/detail/from_blocks.hpp>             // from_blocks_t
#include <xstd/bits/detail/input_iterator_pair.hpp>     // input_iterator_pair
#include <xstd/bits/detail/non_volatile.hpp>            // non_volatile
#include <xstd/bits/detail/owner_members.hpp>           // owner_members
#include <xstd/bits/detail/ownership.hpp>               // owned_storage, owner_of, owns, set_reading_tag, storage, storage_access
#include <xstd/bits/detail/refusal_message.hpp>         // refusal_message
#include <xstd/bits/detail/sized_bit_index_mapping.hpp> // sized_bit_index_mapping
#include <xstd/bits/detail/storage_ptr.hpp>             // storage_ptr_t, storage_ref_t
#include <xstd/bits/detail/throw.hpp>                   // throw_exception
#include <xstd/misc/concepts/specialization_of.hpp>     // specialization_of
#include <xstd/misc/type_traits/empty_base_type.hpp>    // empty_base_type
#include <algorithm>                                    // min, partition_point
#include <cassert>                                      // assert
#include <compare>                                      // strong_ordering
#include <concepts>                                     // constructible_from, convertible_to, equality_comparable, same_as, totally_ordered
#include <cstddef>                                      // ptrdiff_t, size_t
#include <format>                                       // enable_nonlocking_formatter_optimization, formatter
#include <functional>                                   // greater, less
#include <initializer_list>                             // initializer_list
#include <iterator>                                     // bidirectional_iterator_tag, iter_reference_t, make_reverse_iterator, reverse_iterator
#include <ranges>                                       // begin, enable_borrowed_range, enable_view, end, input_range, iota, iota_view, range_reference_t, from_range_t, subrange
#include <source_location>                              // source_location
#include <span>                                         // dynamic_extent
#include <stdexcept>                                    // out_of_range
#include <type_traits>                                  // conditional_t, integral_constant, is_nothrow_constructible_v, is_nothrow_default_constructible_v, is_nothrow_move_constructible_v, remove_const_t, remove_cvref_t
#include <utility>                                      // forward, in_place, move, pair
#include <version>                                      // __cpp_lib_print

// The set reading, [set] over a bit_block_container, owning it or referring to it.
namespace xstd::bits::detail {

namespace set {

// A mapping that closes the universe says how many keys it has, which an owner's width must then be.
template<class KeyMapping, class Key, std::size_t N>
concept admits_width = (not sized_bit_index_mapping<KeyMapping, Key>) or (KeyMapping::size == N);

// Position order is structural, so a comparator only picks a direction, with the key named or transparently.
template<class Compare, class Key>
concept key_direction = std::same_as<Compare, std::less<Key>> or std::same_as<Compare, std::less<>> or std::same_as<Compare, std::greater<Key>> or std::same_as<Compare, std::greater<>>;

// A comparator that lets a key of another type in, as [associative.reqmts.general]/180 has it.
template<class Compare>
concept transparent = requires { typename Compare::is_transparent; };

// A shift adds n to every key. An unscoped enumerator plus n is an integer and no key, so the sum converts back.
template<class Key>
concept advances_by_count = requires (Key const& k, std::size_t n) { { k + n } -> std::convertible_to<Key>; };

} // namespace set

template<bit_block_container_type Bits, storage Store = storage::owned, class Derived = void, class Key = std::size_t, bit_index_mapping<Key> KeyMapping = bit_key_mapping<Key>, class Compare = std::less<Key>>
class set_adaptor;

template<auto Owner, class Value>
class set_reference;

namespace set {

// The storage an owner has or a view's handle into another's, in a base public exactly where the owner is structural.
template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
using members_t = owner_members<
        adapted_bits<
                std::conditional_t<owns(Store), Bits, storage_ref_t<Bits>>,
                std::conditional_t<owns(Store), allocator_base_type<std::remove_const_t<Bits>, set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>>, xstd::empty_base_type<>>,
                owns(Store) and std::remove_const_t<Bits>::is_structural>,
        std::remove_const_t<Bits>, set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>, owns(Store)>;

// The positions an owner can hold where its type fixes them, its width or its capacity, else dynamic_extent.
template<class Bits, storage Store>
[[nodiscard]] consteval auto static_max_size() noexcept
        -> std::size_t
{
        using bits_type = std::remove_const_t<Bits>;
        if constexpr (owns(Store) and bits_type::extent != std::dynamic_extent) {
                return bits_type::extent;
        } else if constexpr (owns(Store) and bits_type::has_static_capacity) {
                return bits_type::static_capacity();
        } else {
                return std::dynamic_extent;
        }
}

// [container.reqmts]/57's max_size() as a constant, where the type fixes it; a set's size() counts its keys.
template<class Members, std::size_t N>
struct fixed_max_size : Members
{
        using Members::Members;

        static constexpr std::integral_constant<std::size_t, N> max_size = {};

        [[nodiscard]] friend auto operator==(fixed_max_size const&, fixed_max_size const&) -> bool = default;
};

// [container.reqmts]/57, distance(begin(), end()) for the largest container: every position set that names a key.
template<class Members, class Bits, storage Store, class Key, class KeyMapping>
struct run_time_max_size : Members
{
        using Members::Members;

        [[nodiscard]] constexpr auto max_size() const noexcept
                -> std::size_t
        {
                if constexpr ((std::remove_const_t<Bits>::extent != std::dynamic_extent)) {
                        return std::remove_const_t<Bits>::extent;
                } else if constexpr (owns(Store) and sized_bit_index_mapping<KeyMapping, Key>) {
                        return std::ranges::min(static_cast<std::size_t>(KeyMapping::size), this->m_bits.max_size());
                } else if constexpr (owns(Store)) {
                        return this->m_bits.max_size();
                } else {
                        return (*this->m_bits).size();
                }
        }

        [[nodiscard]] friend auto operator==(run_time_max_size const&, run_time_max_size const&) -> bool = default;
};

// The adaptor's base: its storage under max_size() as its column has it, which the adaptor does not declare.
template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
using sizes_t = std::conditional_t<
        static_max_size<Bits, Store>() != std::dynamic_extent,
        fixed_max_size<members_t<Bits, Store, Derived, Key, KeyMapping, Compare>, static_max_size<Bits, Store>()>,
        run_time_max_size<members_t<Bits, Store, Derived, Key, KeyMapping, Compare>, Bits, Store, Key, KeyMapping>>;

} // namespace set

template<bit_block_container_type Bits, storage Store, class Derived, class Key, bit_index_mapping<Key> KeyMapping, class Compare>
class set_adaptor : public set::sizes_t<Bits, Store, Derived, Key, KeyMapping, Compare>
{
        static_assert(set::key_direction<Compare, Key>);

        static constexpr bool is_owner      = owns(Store);
        static constexpr bool is_descending = std::same_as<Compare, std::greater<Key>> or std::same_as<Compare, std::greater<>>;

        // An owner's == is memberwise, so its storage holds equal sets as equal blocks: no width beside them.
        static_assert(not is_owner or not Bits::is_resizable or Bits::is_trimmed or Bits::has_zero_capacity);

        // A zero width answers zero to every question: the exclusive scans need a position it has none to give.
        static constexpr bool is_zero_width = (Bits::extent == 0UZ);

        // A value is the one key it is, unless an integer could pass for it or the mapping reads it as a mask of keys.
        static constexpr bool value_is_one_key = not std::convertible_to<int, Key> and not bit_mask_mapping<KeyMapping, Key>;

        using bits_type = std::remove_const_t<Bits>;

        using members_type = set::sizes_t<Bits, Store, Derived, Key, KeyMapping, Compare>;
        using members_type::m_bits;

        // One accessor: self.m_bits propagates the owner's const, *self.m_bits keeps the view shallow.
        [[nodiscard]] constexpr auto bits(this non_volatile auto&& self) noexcept
                -> auto&&
        {
                if constexpr (is_owner) {
                        return self.m_bits;
                } else {
                        return *self.m_bits;
                }
        }

        // The proxy, keyed by this adaptor as a value: std's specializations match it, and ADL sees the key's alone.
        template<class Value = Key>
        using basic_reference = set_reference<std::type_identity<set_adaptor>{}, Value>;

        template<auto, class>
        friend class set_reference;

        // A position in the set reading, read-only whatever Bits' qualification; a member, so ADL skips Bits'.
        template<class Value = Key>
        class basic_iterator
        {
                // Value exists only to put the key's namespaces among the associated ones: it is no second axis.
                static_assert(std::same_as<Value, Key>);

                storage_ptr_t<bits_type const> m_ptr{};
                std::size_t m_idx{};

                friend set_adaptor;

                friend basic_reference<Value>;

                // The algorithms that step or write a block at a time reach the storage and position through this door.
                friend struct storage_access;

                [[nodiscard]] constexpr basic_iterator(storage_ptr_t<bits_type const> ptr, std::size_t idx) noexcept
                        : m_ptr(ptr)
                        , m_idx(idx)
                {
                        // GCC's -fsanitize=null makes an inline variable's address non-constant against nullptr
                        if !consteval {
                                assert(m_ptr != nullptr);
                        }
                }

        public:
                using iterator_category = std::bidirectional_iterator_tag;
                using value_type        = Value;
                using difference_type   = std::ptrdiff_t;
                using pointer           = void;
                using reference         = basic_reference<Value>;

                [[nodiscard]] basic_iterator() = default;

                // clang-format off: one line, so "= default;" stays where gcovr's branch exclusion looks for it.
                [[nodiscard]] friend auto operator==(basic_iterator const&, basic_iterator const&) -> bool requires (Bits::extent != 0UZ) = default;
                // clang-format on

                // A zero width has one position; a constant answer stops every loop before MSVC's optimizer crashes on it.
                [[nodiscard]] friend constexpr auto operator==(basic_iterator const& /* lhs */, basic_iterator const& /* rhs */) noexcept
                        -> bool
                        requires (Bits::extent == 0UZ)
                {
                        return true;
                }

                [[nodiscard]] constexpr auto operator*() const noexcept
                        -> reference
                {
                        // GCC's -fsanitize=null makes an inline variable's address non-constant against nullptr
                        if !consteval {
                                assert(m_ptr != nullptr);
                        }
                        return {m_ptr, m_idx};
                }

                constexpr auto operator++() noexcept
                        -> basic_iterator&
                {
                        // GCC's -fsanitize=null makes an inline variable's address non-constant against nullptr
                        if !consteval {
                                assert(m_ptr != nullptr);
                        }
                        if constexpr (not is_zero_width) {
                                m_idx = set_adaptor::next_position(m_ptr, m_idx);
                        }
                        return *this;
                }

                constexpr auto operator--() noexcept
                        -> basic_iterator&
                {
                        // GCC's -fsanitize=null makes an inline variable's address non-constant against nullptr
                        if !consteval {
                                assert(m_ptr != nullptr);
                        }
                        if constexpr (not is_zero_width) {
                                m_idx = set_adaptor::prev_position(m_ptr, m_idx);
                        }
                        return *this;
                }

                constexpr auto operator++(int) noexcept
                        -> basic_iterator
                {
                        auto nrv = *this;
                        ++*this;
                        return nrv;
                }

                constexpr auto operator--(int) noexcept
                        -> basic_iterator
                {
                        auto nrv = *this;
                        --*this;
                        return nrv;
                }
        };

        // The walk's step up, in the comparator's direction; a zero width has no position for a scan to start from.
        [[nodiscard]] static constexpr auto next_position(storage_ptr_t<bits_type const> const& ptr, std::size_t n) noexcept
                -> std::size_t
                requires (not is_zero_width)
        {
                assert(n < ptr->size());
                if constexpr (is_descending) {
                        return ptr->position_or_end(ptr->total_find_prev(n));
                } else {
                        return ptr->position_or_end(ptr->exclusive_find_next(n));
                }
        }

        // From the end, a step back is the last key in the comparator's order.
        [[nodiscard]] static constexpr auto prev_position(storage_ptr_t<bits_type const> const& ptr, std::size_t n) noexcept
                -> std::size_t
                requires (not is_zero_width)
        {
                if constexpr (not is_descending) {
                        if constexpr (bits_type::is_trimmed) {
                                if (n == ptr->end_position()) {
                                        return ptr->find_back();
                                }
                        }
                        assert(ptr->find_first() < n);
                        return ptr->exclusive_find_prev(n);
                } else if (n == ptr->end_position()) {
                        assert(ptr->find_first() < ptr->size());
                        return ptr->find_first();
                } else {
                        assert(ptr->exclusive_find_next(n) < ptr->size());
                        return ptr->exclusive_find_next(n);
                }
        }

        // An iterator at a scan's answer, the end where the scan found nothing.
        [[nodiscard]] constexpr auto iterator_at(std::size_t n) const noexcept
                -> basic_iterator<>
        {
                return {&bits(), bits().position_or_end(n)};
        }

        [[nodiscard]] static constexpr auto key_at(std::size_t n) noexcept
                -> Key
        {
                return KeyMapping::from_index(n);
        }

        // The container needs constraints only the vehicle can name; [class.friend]/3 ignores the void a view passes.
        friend Derived;

        // A view refers into this owner's storage, and only a reading that can view it is named.
        template<bit_block_container_type, storage, class, class OtherKey, bit_index_mapping<OtherKey>, class>
        friend class set_adaptor;

        // The free functions over every reading, bit_convert among them, reach the storage through this one door.
        friend struct storage_access;

public:
        // A vehicle used directly is its own container, which is what a view is.
        using derived_type = std::conditional_t<std::is_void_v<Derived>, set_adaptor, Derived>;

        // What a trait asks of this vehicle, every container built on it answering alike.
        using adaptor_type = set_adaptor;
        using reads_as     = set_reading_tag;
        using adapted_type = Bits;

        static constexpr bool owns_storage     = is_owner;
        static constexpr bool has_static_width = (Bits::extent != std::dynamic_extent);
        static constexpr bool has_closed_width = (set::static_max_size<Bits, Store>() != std::dynamic_extent);

        // types
        using key_type               = Key;
        using key_compare            = Compare;
        using value_type             = key_type;
        using value_compare          = key_compare;
        using pointer                = void;
        using const_pointer          = pointer;
        using reference              = basic_reference<>;
        using const_reference        = reference;
        using size_type              = std::size_t;
        using difference_type        = std::ptrdiff_t;
        using iterator               = basic_iterator<>;
        using const_iterator         = iterator;
        using reverse_iterator       = std::reverse_iterator<iterator>;
        using const_reverse_iterator = std::reverse_iterator<const_iterator>;

        // Not in [set.overview]: how a key maps to a position.
        using key_mapping_type = KeyMapping;

private:
        // An allocator argument as [container.alloc.reqmts] takes it: converting, and only where the storage has one.
        static constexpr bool is_allocator_aware = allocator_aware<std::remove_const_t<Bits>>;

        using allocator_param = allocator_param_t<std::remove_const_t<Bits>>;

        // Every position n higher, whatever the keys; n < max_size() is required, and a dynamic width grows towards it.
        constexpr auto move_up(this non_volatile auto&& self, std::size_t n) noexcept(has_static_width or bits_type::has_static_capacity)
                -> void
                requires requires { self.bits() <<= n; } and (has_static_width or requires { self.bits().resize(n); })
        {
                if constexpr (has_static_width) {
                        XSTD_BITS_ASSERT(n < self.bits().size());
                        self.bits() <<= n;
                } else if constexpr (bits_type::has_zero_capacity) {
                        // A capacity of nought holds no element, so there is nothing to translate.
                } else {
                        XSTD_BITS_ASSERT(n < self.max_size());
                        if (self.empty()) {
                                return;
                        }
                        if (auto const top = self.max_size(); n >= top - self.bits().find_front()) {
                                // No key lands below max_size(): the set empties and asks for no growth.
                                self.bits().fill(false);
                        } else {
                                // Room for the highest key's new position, up to max_size(); what passes it goes.
                                self.bits().resize(std::ranges::min(bits_type::width_sum(self.bits().find_back() + 1UZ, n), top));
                                self.bits() <<= n;
                                if (auto const width = self.bits().size(); top < width) {
                                        // A closed universe can end inside the last block, whose rest names no key.
                                        self.bits().set(top, width - top, false);
                                }
                        }
                }
        }

        constexpr auto move_down(this non_volatile auto&& self, std::size_t n) noexcept
                -> void
                requires requires { self.bits() >>= n; }
        {
                if constexpr (has_static_width) {
                        XSTD_BITS_ASSERT(n < self.bits().size());
                        self.bits() >>= n;
                } else {
                        XSTD_BITS_ASSERT(n < self.max_size());
                        if (n < self.bits().size()) {
                                self.bits() >>= n;
                        } else {
                                self.bits().fill(false);
                        }
                }
        }

public:
        // construct/copy/destroy; an owner is built the way std::set is, a view only from what it views.
        [[nodiscard]] set_adaptor() noexcept(std::is_nothrow_default_constructible_v<Bits>)
                requires is_owner
        = default;

        // Built key by key over blocks reset first: default-initialized ones are unwritten, and inserting reads them.
        template<class I, class S>
                requires bits::detail::input_iterator_pair<I, S> and is_owner and std::constructible_from<value_type, std::iter_reference_t<I>>
        [[nodiscard]] constexpr set_adaptor(I first, S last)
        {
                m_bits.reset();
                insert(first, last);
        }

        template<std::ranges::input_range R>
                requires is_owner and std::constructible_from<value_type, std::ranges::range_reference_t<R>>
        [[nodiscard]] constexpr set_adaptor(std::from_range_t, R&& rg)
        {
                m_bits.reset();
                insert(std::ranges::begin(rg), std::ranges::end(rg));
        }

        [[nodiscard]] constexpr set_adaptor(std::initializer_list<value_type> il)
                requires is_owner
        {
                m_bits.reset();
                insert(il.begin(), il.end());
        }

        // [set.cons]'s comparator arguments, taken and dropped: each key_compare a set reading admits has no state.
        [[nodiscard]] constexpr explicit set_adaptor(key_compare const& /* comp */) noexcept(std::is_nothrow_default_constructible_v<Bits>)
                requires is_owner
        {
                m_bits.reset();
        }

        template<class I, class S>
                requires bits::detail::input_iterator_pair<I, S> and is_owner and std::constructible_from<value_type, std::iter_reference_t<I>>
        [[nodiscard]] constexpr set_adaptor(I first, S last, key_compare const& /* comp */)
                : set_adaptor(first, last)
        {}

        template<std::ranges::input_range R>
                requires is_owner and std::constructible_from<value_type, std::ranges::range_reference_t<R>>
        [[nodiscard]] constexpr set_adaptor(std::from_range_t, R&& rg, key_compare const& /* comp */)
                : set_adaptor(std::from_range, std::forward<R>(rg))
        {}

        [[nodiscard]] constexpr set_adaptor(std::initializer_list<value_type> il, key_compare const& /* comp */)
                requires is_owner
                : set_adaptor(il)
        {}

        // [set.cons]'s allocator arguments: converting, and offered only where the storage has an allocator.
        [[nodiscard]] constexpr explicit set_adaptor(allocator_param const& alloc) noexcept(std::is_nothrow_constructible_v<Bits, allocator_param const&>)
                requires is_owner and is_allocator_aware
                : members_type(std::in_place, alloc)
        {}

        [[nodiscard]] constexpr set_adaptor(key_compare const& /* comp */, allocator_param const& alloc) noexcept(std::is_nothrow_constructible_v<Bits, allocator_param const&>)
                requires is_owner and is_allocator_aware
                : members_type(std::in_place, alloc)
        {}

        template<class I, class S>
                requires bits::detail::input_iterator_pair<I, S> and is_owner and is_allocator_aware and std::constructible_from<value_type, std::iter_reference_t<I>>
        [[nodiscard]] constexpr set_adaptor(I first, S last, allocator_param const& alloc)
                : members_type(std::in_place, alloc)
        {
                insert(first, last);
        }

        template<class I, class S>
                requires bits::detail::input_iterator_pair<I, S> and is_owner and is_allocator_aware and std::constructible_from<value_type, std::iter_reference_t<I>>
        [[nodiscard]] constexpr set_adaptor(I first, S last, key_compare const& /* comp */, allocator_param const& alloc)
                : set_adaptor(first, last, alloc)
        {}

        template<std::ranges::input_range R>
                requires is_owner and is_allocator_aware and std::constructible_from<value_type, std::ranges::range_reference_t<R>>
        [[nodiscard]] constexpr set_adaptor(std::from_range_t, R&& rg, allocator_param const& alloc)
                : set_adaptor(std::ranges::begin(rg), std::ranges::end(rg), alloc)
        {}

        template<std::ranges::input_range R>
                requires is_owner and is_allocator_aware and std::constructible_from<value_type, std::ranges::range_reference_t<R>>
        [[nodiscard]] constexpr set_adaptor(std::from_range_t, R&& rg, key_compare const& /* comp */, allocator_param const& alloc)
                : set_adaptor(std::ranges::begin(rg), std::ranges::end(rg), alloc)
        {}

        [[nodiscard]] constexpr set_adaptor(std::initializer_list<value_type> il, allocator_param const& alloc)
                requires is_owner and is_allocator_aware
                : set_adaptor(il.begin(), il.end(), alloc)
        {}

        [[nodiscard]] constexpr set_adaptor(std::initializer_list<value_type> il, key_compare const& /* comp */, allocator_param const& alloc)
                requires is_owner and is_allocator_aware
                : set_adaptor(il.begin(), il.end(), alloc)
        {}

        [[nodiscard]] constexpr set_adaptor(set_adaptor const& other, allocator_param const& alloc)
                requires is_owner and is_allocator_aware
                : members_type(std::in_place, other.m_bits, alloc)
        {}

        [[nodiscard]] constexpr set_adaptor(set_adaptor&& other, allocator_param const& alloc)
                requires is_owner and is_allocator_aware
                : members_type(std::in_place, std::move(other.m_bits), alloc)
        {}

        // flat_set's adopting constructor at a run-time width: the blocks move in, every bit of them a position.
        [[nodiscard]] constexpr set_adaptor(xstd::from_blocks_t, bits_type::block_container_type blocks) noexcept(std::is_nothrow_move_constructible_v<typename bits_type::block_container_type>)
                requires is_owner and bits_type::is_resizable
                : members_type(std::in_place, xstd::from_blocks, std::move(blocks))
        {}

        [[nodiscard]] constexpr set_adaptor(xstd::from_blocks_t, bits_type::block_container_type blocks, allocator_param const& alloc)
                requires is_owner and bits_type::is_resizable and is_allocator_aware
                : members_type(std::in_place, xstd::from_blocks, std::move(blocks), alloc)
        {}

        // Blocks that are bit storage, read as this set's positions; the tag says the blocks are bits and not keys.
        template<class OtherBits>
                requires is_owner and xstd::bit_blocks<OtherBits> and Bits::template
        exchanges_bits<OtherBits> [[nodiscard]] constexpr set_adaptor(xstd::from_blocks_t, OtherBits const& b) noexcept
        {
                m_bits.assign_bits(b);
        }

        [[nodiscard]] constexpr explicit set_adaptor(Bits& c) noexcept
                requires (not is_owner)
                : members_type(std::in_place, &c)
        {}

        // Blocks handed straight over, held as the storage that borrows them, as std::views::all holds a view.
        template<class Blocks>
                requires (not is_owner) and (borrowable_block<Blocks &&> or borrowable_blocks<Blocks &&>) and std::same_as<borrowed_bits_t<Blocks&&>, Bits>
        [[nodiscard]] constexpr explicit set_adaptor(Blocks&& blocks) noexcept
                : members_type(std::in_place, borrow_bits(std::forward<Blocks>(blocks)))
        {}

        // A view over an owner is a view over the storage it wraps; implicit, claiming nothing the owner lacks.
        template<owner_of<Bits, set_reading_tag> Owner>
        [[nodiscard]] constexpr explicit(false) set_adaptor(Owner& c) noexcept // NOLINT(misc-explicit-constructor)
                requires (not is_owner)
                : members_type(std::in_place, &c.m_bits)
        {}

        // span's qualification conversion: a view of mutable bits is implicitly a view of the same bits as const.
        template<class OtherDerived>
                requires (not is_owner) and std::is_const_v<Bits>
        [[nodiscard]] constexpr explicit(false) set_adaptor(set_adaptor<std::remove_const_t<Bits>, Store, OtherDerived, Key, KeyMapping, Compare> const& other) noexcept // NOLINT(misc-explicit-constructor)
                : set_adaptor(other.bits())
        {}

        // NOLINTNEXTLINE(misc-unconventional-assign-operator): the container is what [set] and [vector] return here.
        constexpr auto operator=(std::initializer_list<value_type> il)
                -> derived_type&
                requires is_owner
        {
                clear();
                insert(il.begin(), il.end());
                return self(); // NOLINT(misc-unconventional-assign-operator)
        }

        // An owner's equality is its storage's: one width, or blocks trimmed to one form.
        // clang-format off: one line, so "= default;" stays where gcovr's branch exclusion looks for it.
        [[nodiscard]] friend auto operator==(set_adaptor const&, set_adaptor const&) -> bool requires is_owner = default;
        // clang-format on

        // A view's is the keys it reads, at any two widths and over lent blocks: its own members are where they are.
        [[nodiscard]] friend constexpr auto operator==(set_adaptor const& x, set_adaptor const& y) noexcept
                -> bool
                requires (not is_owner)
        {
                return set_equal(x.bits(), y.bits());
        }

        // The blockwise set order; [associative.reqmts]' order over descending keys is the masks' as unsigned numbers.
        [[nodiscard]] friend constexpr auto operator<=>(set_adaptor const& x, set_adaptor const& y) noexcept
                -> std::strong_ordering
        {
                if constexpr (is_descending) {
                        return numeric_three_way(x.bits(), y.bits());
                } else {
                        return three_way<set_reading_tag>(x.bits(), y.bits());
                }
        }

        // iterators; one type for both, this reading being read-only through its proxy.
        [[nodiscard]] constexpr auto begin() const noexcept
                -> const_iterator
        {
                if constexpr (is_descending) {
                        return iterator_at(bits().total_find_prev(bits().size()));
                } else {
                        return iterator_at(bits().find_first());
                }
        }

        [[nodiscard]] constexpr auto end() const noexcept
                -> const_iterator
        {
                return {&bits(), bits().end_position()};
        }

        [[nodiscard]] constexpr auto rbegin() const noexcept
                -> const_reverse_iterator
        {
                return std::make_reverse_iterator(end());
        }

        [[nodiscard]] constexpr auto rend() const noexcept
                -> const_reverse_iterator
        {
                return std::make_reverse_iterator(begin());
        }

        [[nodiscard]] constexpr auto cbegin() const noexcept
                -> const_iterator
        {
                return begin();
        }

        [[nodiscard]] constexpr auto cend() const noexcept
                -> const_iterator
        {
                return end();
        }

        [[nodiscard]] constexpr auto crbegin() const noexcept
                -> const_reverse_iterator
        {
                return rbegin();
        }

        [[nodiscard]] constexpr auto crend() const noexcept
                -> const_reverse_iterator
        {
                return rend();
        }

        // capacity; a bitset's count() is a set's size(), and max_size() is the positions there are to hold.
        [[nodiscard]] constexpr auto empty() const noexcept
                -> bool
        {
                if constexpr (bits_type::has_stored_count) {
                        return size() == 0UZ;
                } else {
                        // On the blocks, as begin() == end() leaves a countr_zero that GCC does not fold away.
                        return bits().none();
                }
        }

        [[nodiscard]] constexpr auto size() const noexcept
                -> size_type
        {
                return bits().count();
        }

        using members_type::max_size;

        // element access, both with a non-empty set as their precondition, so neither scan answers an empty one.
        [[nodiscard]] constexpr auto front() const noexcept
                -> const_reference
        {
                XSTD_BITS_ASSERT(not empty());
                return {&bits(), is_descending ? bits().find_back() : bits().find_front()};
        }

        [[nodiscard]] constexpr auto back() const noexcept
                -> const_reference
        {
                XSTD_BITS_ASSERT(not empty());
                return {&bits(), is_descending ? bits().find_front() : bits().find_back()};
        }

        // modifiers; each writes through the storage, so each exists exactly where the storage lets this handle write.
        template<class... Args>
        constexpr auto emplace(this non_volatile auto&& self, Args&&... args)
                -> std::pair<iterator, bool>
                requires (sizeof...(args) <= 1) and requires { self.bits().growing_insert(KeyMapping::to_index(value_type(std::forward<Args>(args)...))); }
        {
                return self.do_insert(KeyMapping::to_index(value_type(std::forward<Args>(args)...)));
        }

        template<class... Args>
        constexpr auto emplace_hint(this non_volatile auto&& self, const_iterator position, Args&&... args)
                -> iterator
                requires (sizeof...(args) <= 1) and requires { self.bits().growing_insert(KeyMapping::to_index(value_type(std::forward<Args>(args)...))); }
        {
                return self.do_insert(position, KeyMapping::to_index(value_type(std::forward<Args>(args)...)));
        }

        // [set]'s two overloads by value: a key is kept only as its position, so there is nothing to move.
        constexpr auto insert(this non_volatile auto&& self, value_type x)
                -> std::pair<iterator, bool>
                requires requires { self.bits().growing_insert(KeyMapping::to_index(x)); }
        {
                return self.do_insert(KeyMapping::to_index(x));
        }

        constexpr auto insert(this non_volatile auto&& self, const_iterator position, value_type x)
                -> iterator
                requires requires { self.bits().growing_insert(KeyMapping::to_index(x)); }
        {
                return self.do_insert(position, KeyMapping::to_index(x));
        }

        template<class I, class S>
        constexpr auto insert(this non_volatile auto&& self, I first, S last)
                -> void
                requires bits::detail::input_iterator_pair<I, S> and std::constructible_from<value_type, std::iter_reference_t<I>> and requires { self.bits().growing_insert(KeyMapping::to_index(static_cast<value_type>(*first))); }
        {
                for (; first != last; ++first) {
                        auto const x = KeyMapping::to_index(static_cast<value_type>(*first));
                        self.guard_key(x);
                        self.bits().growing_insert(x);
                }
        }

        // Ranged insertion has tiers, as the sequence reading's append_range does.
        template<std::ranges::input_range R>
        constexpr auto insert_range(this non_volatile auto&& self, R&& rg)
                -> void
                requires std::constructible_from<value_type, std::ranges::range_reference_t<R>> and requires { self.bits().growing_insert(KeyMapping::to_index(static_cast<value_type>(*std::ranges::begin(rg)))); }
        {
                if constexpr (requires { self |= rg; }) {
                        // Tier one: another set over the same storage, which is a union done block-wise.
                        self |= rg;
                } else if constexpr (xstd::specialization_of<std::remove_cvref_t<R>, std::ranges::iota_view> and std::same_as<KeyMapping, bit_key_mapping<std::size_t>> and requires (std::size_t pos, std::size_t len) { self.bits().set(pos, len, true); }) {
                        // Tier two: consecutive identity keys, the first and last blocks masked, the rest whole.
                        if (not std::ranges::empty(rg)) {
                                auto const lo  = static_cast<value_type>(*std::ranges::begin(rg));
                                auto const len = static_cast<std::size_t>(std::ranges::distance(rg));
                                // The last position first, so a growable storage is wide enough.
                                auto const hi = bits_type::width_sum(lo, len - 1UZ);
                                self.guard_key(hi);
                                self.bits().growing_insert(hi);
                                self.bits().set(lo, len, true);
                        }
                } else {
                        self.insert(std::ranges::begin(rg), std::ranges::end(rg));
                }
        }

        constexpr auto insert(this non_volatile auto&& self, std::initializer_list<value_type> ilist)
                -> void
                requires requires { self.bits().growing_insert(KeyMapping::to_index(*ilist.begin())); }
        {
                self.insert(ilist.begin(), ilist.end());
        }

        // The successor first: exclusive_find_next never reads the position it steps from.
        constexpr auto erase(this non_volatile auto&& self, const_iterator position) noexcept
                -> iterator
                requires requires (std::size_t pos) { self.bits().assign(pos, false); }
        {
                XSTD_BITS_ASSERT(position != self.end());
                auto nrv = position;
                ++nrv;
                self.bits().assign(KeyMapping::to_index(*position), false);
                return nrv;
        }

        // Total over key_type, as std::set's is: a value that is no key ranks past the width, where nothing is stored.
        constexpr auto erase(this non_volatile auto&& self, key_type const& x) noexcept
                -> size_type
                requires requires { self.bits().erase(KeyMapping::to_index(x)); }
        {
                if (not detail::is_key<KeyMapping>(x)) {
                        return 0UZ;
                }
                auto const pos = KeyMapping::to_index(x);
                if (pos >= self.bits().size()) {
                        return 0UZ;
                }
                return static_cast<size_type>(self.bits().erase(pos));
        }

        constexpr auto erase(this non_volatile auto&& self, const_iterator first, const_iterator last) noexcept
                -> iterator
                requires requires (std::size_t pos, std::size_t len) { self.bits().set(pos, len, false); }
        {
                // A range, not two positions: reversed, the span between them runs backwards.
                assert(is_descending ? (last == self.end() or KeyMapping::to_index(*last) <= KeyMapping::to_index(*first)) : KeyMapping::to_index(*first) <= KeyMapping::to_index(*last));
                if (first != last) {
                        // Its keys are the set positions between its ends, so the span clears a block at a time.
                        auto const lo = is_descending ? (last == self.end() ? 0UZ : last.m_idx + 1UZ) : first.m_idx;
                        auto const hi = is_descending ? first.m_idx + 1UZ : std::ranges::min(last.m_idx, self.bits().size());
                        self.bits().set(lo, hi - lo, false);
                }
                return last;
        }

        // The blocks a from_blocks constructor takes, and what an owner's replace and extract trade in.
        using block_container_type = Bits::block_container_type;

        constexpr auto clear(this non_volatile auto&& self) noexcept
                -> void
                requires requires { self.bits().fill(false); }
        {
                self.bits().fill(false);
        }

        // Bulk on the storage's spelling; union and symmetric difference grow, the other two do not.
        constexpr auto operator&=(set_adaptor const& other) noexcept
                -> derived_type&
                requires is_owner and requires (Bits& b, bits_type const& o) { b &= o; }
        {
                bits() &= other.bits();
                return self();
        }

        // A view's take and return the view by value, as std::span is passed: they write through it, not to it.
        friend constexpr auto operator&=(std::same_as<derived_type> auto view, set_adaptor const& other) noexcept
                -> derived_type
                requires (not is_owner) and requires (Bits& b, bits_type const& o) { b &= o; }
        {
                view.bits() &= other.bits();
                return view;
        }

        constexpr auto operator|=(set_adaptor const& other) noexcept(has_static_width)
                -> derived_type&
                requires is_owner and requires (Bits& b, bits_type const& o) { b.grow_to_admit(o); b |= o; }
        {
                bits().grow_to_admit(other.bits());
                bits() |= other.bits();
                return self();
        }

        friend constexpr auto operator|=(std::same_as<derived_type> auto view, set_adaptor const& other) noexcept(has_static_width)
                -> derived_type
                requires (not is_owner) and requires (Bits& b, bits_type const& o) { b.grow_to_admit(o); b |= o; }
        {
                view.bits().grow_to_admit(other.bits());
                view.bits() |= other.bits();
                return view;
        }

        constexpr auto operator^=(set_adaptor const& other) noexcept(has_static_width)
                -> derived_type&
                requires is_owner and requires (Bits& b, bits_type const& o) { b.grow_to_admit(o); b ^= o; }
        {
                bits().grow_to_admit(other.bits());
                bits() ^= other.bits();
                return self();
        }

        friend constexpr auto operator^=(std::same_as<derived_type> auto view, set_adaptor const& other) noexcept(has_static_width)
                -> derived_type
                requires (not is_owner) and requires (Bits& b, bits_type const& o) { b.grow_to_admit(o); b ^= o; }
        {
                view.bits().grow_to_admit(other.bits());
                view.bits() ^= other.bits();
                return view;
        }

        constexpr auto operator-=(set_adaptor const& other) noexcept
                -> derived_type&
                requires is_owner and requires (Bits& b, bits_type const& o) { b -= o; }
        {
                bits() -= other.bits();
                return self();
        }

        friend constexpr auto operator-=(std::same_as<derived_type> auto view, set_adaptor const& other) noexcept
                -> derived_type
                requires (not is_owner) and requires (Bits& b, bits_type const& o) { b -= o; }
        {
                view.bits() -= other.bits();
                return view;
        }

        // A view of ours takes any other set over this storage and keys, owner or view, by the storage's spelling.
        template<class OtherBits, storage OtherStore, class OtherDerived>
        friend constexpr auto operator&=(std::same_as<derived_type> auto view, set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare> const& other) noexcept
                -> derived_type
                requires (not is_owner) and std::same_as<std::remove_const_t<OtherBits>, std::remove_const_t<Bits>> and (not std::same_as<set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare>, set_adaptor>) and requires (Bits& b, bits_type const& o) { b &= o; }
        {
                view.bits() &= storage_access::bits(other);
                return view;
        }

        template<class OtherBits, storage OtherStore, class OtherDerived>
        friend constexpr auto operator|=(std::same_as<derived_type> auto view, set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare> const& other) noexcept(has_static_width)
                -> derived_type
                requires (not is_owner) and std::same_as<std::remove_const_t<OtherBits>, std::remove_const_t<Bits>> and (not std::same_as<set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare>, set_adaptor>) and requires (Bits& b, bits_type const& o) { b.grow_to_admit(o); b |= o; }
        {
                view.bits().grow_to_admit(storage_access::bits(other));
                view.bits() |= storage_access::bits(other);
                return view;
        }

        template<class OtherBits, storage OtherStore, class OtherDerived>
        friend constexpr auto operator^=(std::same_as<derived_type> auto view, set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare> const& other) noexcept(has_static_width)
                -> derived_type
                requires (not is_owner) and std::same_as<std::remove_const_t<OtherBits>, std::remove_const_t<Bits>> and (not std::same_as<set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare>, set_adaptor>) and requires (Bits& b, bits_type const& o) { b.grow_to_admit(o); b ^= o; }
        {
                view.bits().grow_to_admit(storage_access::bits(other));
                view.bits() ^= storage_access::bits(other);
                return view;
        }

        template<class OtherBits, storage OtherStore, class OtherDerived>
        friend constexpr auto operator-=(std::same_as<derived_type> auto view, set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare> const& other) noexcept
                -> derived_type
                requires (not is_owner) and std::same_as<std::remove_const_t<OtherBits>, std::remove_const_t<Bits>> and (not std::same_as<set_adaptor<OtherBits, OtherStore, OtherDerived, Key, KeyMapping, Compare>, set_adaptor>) and requires (Bits& b, bits_type const& o) { b -= o; }
        {
                view.bits() -= storage_access::bits(other);
                return view;
        }

        // A key is the one-element set holding it, so it meets a set without an operator on the key's type.
        constexpr auto operator&=(key_type x) noexcept
                -> derived_type&
                requires is_owner and value_is_one_key and requires (Bits& b) { b.fill(false); b.assign(KeyMapping::to_index(x), true); }
        {
                intersect_key(*this, x);
                return self();
        }

        friend constexpr auto operator&=(std::same_as<derived_type> auto view, key_type x) noexcept
                -> derived_type
                requires (not is_owner) and value_is_one_key and requires (Bits& b) { b.fill(false); b.assign(KeyMapping::to_index(x), true); }
        {
                intersect_key(view, x);
                return view;
        }

        // The operators with a key are the unchecked doors, as std::bitset's operator[] is beside set(pos).
        constexpr auto operator|=(key_type x) noexcept(has_static_width)
                -> derived_type&
                requires is_owner and value_is_one_key and requires (Bits& b) { b.growing_insert(KeyMapping::to_index(x)); }
        {
                unite_key(*this, x);
                return self();
        }

        friend constexpr auto operator|=(std::same_as<derived_type> auto view, key_type x) noexcept(has_static_width)
                -> derived_type
                requires (not is_owner) and value_is_one_key and requires (Bits& b) { b.growing_insert(KeyMapping::to_index(x)); }
        {
                unite_key(view, x);
                return view;
        }

        constexpr auto operator^=(key_type x) noexcept(has_static_width)
                -> derived_type&
                requires is_owner and value_is_one_key and requires (Bits& b) { b.assign(KeyMapping::to_index(x), true); }
        {
                complement(x);
                return self();
        }

        friend constexpr auto operator^=(std::same_as<derived_type> auto view, key_type x) noexcept(has_static_width)
                -> derived_type
                requires (not is_owner) and value_is_one_key and requires (Bits& b) { b.assign(KeyMapping::to_index(x), true); }
        {
                view.complement(x);
                return view;
        }

        constexpr auto operator-=(key_type x) noexcept
                -> derived_type&
                requires is_owner and value_is_one_key and requires (Bits& b) { b.reset(KeyMapping::to_index(x)); }
        {
                subtract_key(*this, x);
                return self();
        }

        friend constexpr auto operator-=(std::same_as<derived_type> auto view, key_type x) noexcept
                -> derived_type
                requires (not is_owner) and value_is_one_key and requires (Bits& b) { b.reset(KeyMapping::to_index(x)); }
        {
                subtract_key(view, x);
                return view;
        }

        // Hidden friends, so two keys never reach them; they copy, and so are the owner's alone.
        [[nodiscard]] friend constexpr auto operator&(set_adaptor const& lhs, key_type rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                auto nrv = static_cast<derived_type const&>(lhs);
                nrv &= rhs;
                return nrv;
        }

        [[nodiscard]] friend constexpr auto operator&(key_type lhs, set_adaptor const& rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                return rhs & lhs;
        }

        [[nodiscard]] friend constexpr auto operator|(set_adaptor const& lhs, key_type rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                auto nrv = static_cast<derived_type const&>(lhs);
                nrv |= rhs;
                return nrv;
        }

        [[nodiscard]] friend constexpr auto operator|(key_type lhs, set_adaptor const& rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                return rhs | lhs;
        }

        [[nodiscard]] friend constexpr auto operator^(set_adaptor const& lhs, key_type rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                auto nrv = static_cast<derived_type const&>(lhs);
                nrv ^= rhs;
                return nrv;
        }

        [[nodiscard]] friend constexpr auto operator^(key_type lhs, set_adaptor const& rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                return rhs ^ lhs;
        }

        [[nodiscard]] friend constexpr auto operator-(set_adaptor const& lhs, key_type rhs) noexcept(has_static_width)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                auto nrv = static_cast<derived_type const&>(lhs);
                nrv -= rhs;
                return nrv;
        }

        // The one-element set less the other: toggling the key in a copy, then keeping only it.
        [[nodiscard]] friend constexpr auto operator-(key_type lhs, set_adaptor const& rhs)
                -> derived_type
                requires is_owner and value_is_one_key
        {
                auto nrv = static_cast<derived_type const&>(rhs);
                nrv ^= lhs;
                nrv &= lhs;
                return nrv;
        }

        // A shift moves each key k to k + n, n < max_size() its precondition, so a key that takes no count has none.
        constexpr auto operator<<=(this non_volatile auto&& self, std::size_t n) noexcept(noexcept(self.move_up(n)))
                -> auto&
                requires set::advances_by_count<Key> and requires { self.move_up(n); }
        {
                self.move_up(n);
                return self;
        }

        constexpr auto operator>>=(this non_volatile auto&& self, std::size_t n) noexcept
                -> auto&
                requires set::advances_by_count<Key> and requires { self.move_down(n); }
        {
                self.move_down(n);
                return self;
        }

        // observers
        [[nodiscard]] constexpr auto key_comp() const noexcept
                -> key_compare
        {
                return {};
        }

        [[nodiscard]] constexpr auto value_comp() const noexcept
                -> value_compare
        {
                return {};
        }

        // The unchecked lookup beside contains, as std::bitset's operator[] is beside test(pos).
        [[nodiscard]] constexpr auto operator[](key_type const& x) const noexcept
                -> bool
        {
                auto const pos = KeyMapping::to_index(x);
                if constexpr (has_static_width) {
                        XSTD_BITS_ASSERT(pos < bits().size());
                        return bits().test(pos);
                } else {
                        XSTD_BITS_ASSERT(pos < max_size());
                        return pos < bits().size() and bits().test(pos);
                }
        }

        // set operations, total over key_type as std::set's are; is_key and the width are the guards, test() the read.
        [[nodiscard]] constexpr auto contains(key_type const& x) const noexcept
                -> bool
        {
                if (not detail::is_key<KeyMapping>(x)) {
                        return false;
                }
                auto const pos = KeyMapping::to_index(x);
                return pos < bits().size() and bits().test(pos);
        }

        [[nodiscard]] constexpr auto count(key_type const& x) const noexcept
                -> size_type
        {
                return contains(x);
        }

        [[nodiscard]] constexpr auto find(key_type const& x) const noexcept
                -> const_iterator
        {
                return contains(x) ? const_iterator{&bits(), KeyMapping::to_index(x)} : end();
        }

        // The first element key_compare puts no earlier than x; ascending, stepping from x - 1 would underflow at zero.
        [[nodiscard]] constexpr auto lower_bound(key_type const& x) const noexcept
                -> const_iterator
        {
                if constexpr (orders_non_keys) {
                        if (not detail::is_key<KeyMapping>(x)) {
                                return bound_between(x);
                        }
                }
                if constexpr (is_descending) {
                        // The highest position not above x's, which is the scan below the one past it.
                        auto const pos = KeyMapping::to_index(x);
                        return iterator_at(bits().total_find_prev(pos < bits().size() ? pos + 1UZ : bits().size()));
                } else {
                        // One scan from x's position, which answers x itself when it is present.
                        auto const pos = KeyMapping::to_index(x);
                        if (pos >= bits().size()) {
                                return end();
                        }
                        return iterator_at(bits().inclusive_find_next(pos));
                }
        }

        [[nodiscard]] constexpr auto upper_bound(key_type const& x) const noexcept
                -> const_iterator
        {
                if constexpr (orders_non_keys) {
                        if (not detail::is_key<KeyMapping>(x)) {
                                return bound_between(x);
                        }
                }
                auto const pos = KeyMapping::to_index(x);
                if constexpr (is_descending) {
                        return iterator_at(bits().total_find_prev(std::ranges::min(pos, bits().size())));
                } else {
                        if (pos >= bits().size()) {
                                return end();
                        }
                        return iterator_at(bits().exclusive_find_next(pos));
                }
        }

        [[nodiscard]] constexpr auto equal_range(key_type const& x) const noexcept
                -> std::pair<const_iterator, const_iterator>
        {
                return {lower_bound(x), upper_bound(x)};
        }

        // The heterogeneous forms, over the positions whose keys are equivalent to x under key_compare.
        template<class K>
                requires set::transparent<key_compare>
        [[nodiscard]] constexpr auto contains(K const& x) const
                -> bool
        {
                auto const [lo, hi] = equivalent_positions(x);
                return bits().inclusive_find_next(lo) < hi;
        }

        template<class K>
                requires set::transparent<key_compare>
        [[nodiscard]] constexpr auto count(K const& x) const
                -> size_type
        {
                auto const [lo, hi] = equivalent_positions(x);
                auto n              = 0UZ;
                for (auto pos = bits().inclusive_find_next(lo); pos < hi; pos = bits().exclusive_find_next(pos)) {
                        ++n;
                }
                return n;
        }

        template<class K>
                requires set::transparent<key_compare>
        [[nodiscard]] constexpr auto find(K const& x) const
                -> const_iterator
        {
                auto const [lo, hi] = equivalent_positions(x);
                auto const pos      = bits().inclusive_find_next(lo);
                return pos < hi ? const_iterator{&bits(), pos} : end();
        }

        template<class K>
                requires set::transparent<key_compare>
        [[nodiscard]] constexpr auto lower_bound(K const& x) const
                -> const_iterator
        {
                auto const [lo, hi] = equivalent_positions(x);
                if constexpr (is_descending) {
                        return iterator_at(bits().total_find_prev(hi));
                } else {
                        return iterator_at(bits().inclusive_find_next(lo));
                }
        }

        template<class K>
                requires set::transparent<key_compare>
        [[nodiscard]] constexpr auto upper_bound(K const& x) const
                -> const_iterator
        {
                auto const [lo, hi] = equivalent_positions(x);
                if constexpr (is_descending) {
                        return iterator_at(bits().total_find_prev(lo));
                } else {
                        return iterator_at(bits().inclusive_find_next(hi));
                }
        }

        template<class K>
                requires set::transparent<key_compare>
        [[nodiscard]] constexpr auto equal_range(K const& x) const
                -> std::pair<const_iterator, const_iterator>
        {
                return {lower_bound(x), upper_bound(x)};
        }

        // [associative.reqmts.general]/122; a key_type is left to its own overload, which MSVC cannot rank above this.
        template<class K>
                requires set::transparent<key_compare> and (not std::same_as<std::remove_cvref_t<K>, key_type>) and (not std::convertible_to<K &&, iterator>) and (not std::convertible_to<K &&, const_iterator>)
                                                                                                                                                          constexpr auto erase(this non_volatile auto&& self, K&& x) -> size_type
                                 requires requires (std::size_t pos, std::size_t len) { self.bits().set(pos, len, false); }
        {
                auto const erased   = self.count(x);
                auto const [lo, hi] = self.equivalent_positions(x);
                self.bits().set(lo, hi - lo, false);
                return erased;
        }

private:
        // Toggling one key, growing where insert grows: the storage's flip inside the width.
        constexpr auto complement(this non_volatile auto&& self, value_type x) noexcept(has_static_width)
                -> void
                requires requires { self.bits().assign(KeyMapping::to_index(x), true); }
        {
                auto const pos = KeyMapping::to_index(x);
                self.require_key(pos);
                if constexpr (not has_static_width and requires { self.bits().growing_insert(pos); }) {
                        if (pos >= self.bits().size()) {
                                static_cast<void>(self.bits().growing_insert(pos));
                                return;
                        }
                }
                assert(pos < self.bits().size());
                self.bits().flip(pos);
        }

        // The whole-set complement, at a static width alone: complementing needs a universe, which N is.
        constexpr auto complement(this non_volatile auto&& self) noexcept
                -> void
                requires has_static_width and requires { self.bits().flip(); }
        {
                self.bits().flip();
        }

        // A key type with no order of its own, a std::bitset, has no place between two keys for a value that is no key.
        static constexpr bool orders_non_keys = std::totally_ordered<key_type>;

        // A value that is no key falls between two keys, where both its bounds are, bisected under key_compare.
        [[nodiscard]] constexpr auto bound_between(key_type const& x) const
                -> const_iterator
        {
                auto const lo = equivalent_positions(x).first;
                if constexpr (is_descending) {
                        return iterator_at(bits().total_find_prev(lo));
                } else {
                        return iterator_at(bits().inclusive_find_next(lo));
                }
        }

        // The positions to bisect: up to the highest key where the blocks are the width, as their rest may be no key.
        [[nodiscard]] constexpr auto bisected_width() const noexcept
                -> std::size_t
        {
                if constexpr (bits_type::is_trimmed) {
                        return empty() ? 0UZ : bits().find_back() + 1UZ;
                } else {
                        return bits().size();
                }
        }

        // The positions whose keys are equivalent to x, bisected under key_compare, the keys being in position order.
        template<class K>
        [[nodiscard]] constexpr auto equivalent_positions(K const& x) const
                -> std::pair<std::size_t, std::size_t>
        {
                auto const comp      = key_compare();
                auto const positions = std::views::iota(0UZ, bisected_width());
                // Descending, a key orders before x exactly where comp(x, key) holds.
                auto const below = [&](std::size_t pos) -> bool {
                        if constexpr (is_descending) {
                                return comp(x, KeyMapping::from_index(pos));
                        } else {
                                return comp(KeyMapping::from_index(pos), x);
                        }
                };
                auto const not_above = [&](std::size_t pos) -> bool {
                        if constexpr (is_descending) {
                                return not comp(KeyMapping::from_index(pos), x);
                        } else {
                                return not comp(x, KeyMapping::from_index(pos));
                        }
                };
                auto const first = std::ranges::begin(positions);
                auto const lo    = std::ranges::partition_point(positions, below);
                auto const hi    = std::ranges::partition_point(std::ranges::subrange(lo, std::ranges::end(positions)), not_above);
                return {static_cast<std::size_t>(lo - first), static_cast<std::size_t>(hi - first)};
        }

        // The container built on this vehicle, which is what its value-returning operators hand back.
        [[nodiscard]] constexpr auto self() noexcept
                -> derived_type&
        {
                return static_cast<derived_type&>(*this);
        }

        [[nodiscard]] constexpr auto self() const noexcept
                -> derived_type const&
        {
                return static_cast<derived_type const&>(*this);
        }

        // The key operators' bodies, shared by an owner and its views.
        static constexpr auto intersect_key(auto& self, key_type x) noexcept
                -> void
        {
                auto const pos = KeyMapping::to_index(x);
                if constexpr (has_static_width and std::default_initializable<bits_type>) {
                        // The storage's own &= with the one-position mask: a test and an assign fold to a cmov instead.
                        XSTD_BITS_ASSERT(pos < self.bits().size());
                        auto mask = bits_type();
                        mask.reset().set(pos);
                        self.bits() &= mask;
                } else {
                        XSTD_BITS_ASSERT(pos < self.max_size());
                        auto const kept = pos < self.bits().size() and self.bits().test(pos);
                        self.clear();
                        if (kept) {
                                // Into the capacity just cleared, so this allocates nothing.
                                self.bits().growing_insert(pos);
                        }
                }
        }

        static constexpr auto unite_key(auto& self, key_type x) noexcept(has_static_width)
                -> void
        {
                auto const pos = KeyMapping::to_index(x);
                self.require_key(pos);
                if constexpr (not has_static_width) {
                        if (pos >= self.bits().size()) {
                                static_cast<void>(self.bits().growing_insert(pos));
                                return;
                        }
                }
                self.bits().set(pos);
        }

        static constexpr auto subtract_key(auto& self, key_type x) noexcept
                -> void
        {
                auto const pos = KeyMapping::to_index(x);
                if constexpr (has_static_width) {
                        XSTD_BITS_ASSERT(pos < self.bits().size());
                        self.bits().reset(pos);
                } else {
                        XSTD_BITS_ASSERT(pos < self.max_size());
                        if (pos < self.bits().size()) {
                                self.bits().reset(pos);
                        }
                }
        }

        // Where a named write refuses a key: past a closed universe at any width, and past what storage can hold.
        constexpr auto guard_key(std::size_t x) const
                -> void
        {
                if constexpr (has_static_width) {
                        if (x >= max_size()) {
                                throw_out_of_range(x);
                        }
                } else {
                        // A value that is no key ranks at or past the universe's size, as at a static width.
                        if constexpr (sized_bit_index_mapping<KeyMapping, Key>) {
                                if (x >= static_cast<std::size_t>(KeyMapping::size)) {
                                        throw_out_of_range(x);
                                }
                        }
                        // Past what a heap can count is length_error here, and past a capacity bad_alloc on growth.
                        static_cast<void>(bits_type::check_width(bits_type::width_sum(x, 1UZ)));
                }
        }

        [[noreturn]] XSTD_BITS_COLD constexpr auto throw_out_of_range(std::size_t x, std::source_location const& loc = std::source_location::current()) const
                -> void
        {
                bits::detail::throw_exception(
                        std::out_of_range(
                                bits::detail::refusal_message(loc, "argument ‘x‘ is no key this set can hold", x, ">=", max_size())
                        )
                );
        }

        // The operators' key: past a closed universe or a fixed width a precondition, as an index past std::array's.
        constexpr auto require_key(std::size_t x) const noexcept(has_closed_width)
                -> void
        {
                // A value that is no key ranks at or past the universe's size.
                if constexpr (sized_bit_index_mapping<KeyMapping, Key>) {
                        XSTD_BITS_ASSERT(x < static_cast<std::size_t>(KeyMapping::size));
                }
                if constexpr (has_closed_width) {
                        XSTD_BITS_ASSERT(x < max_size());
                } else {
                        // Past what a heap can count is length_error.
                        static_cast<void>(bits_type::check_width(bits_type::width_sum(x, 1UZ)));
                }
        }

        // growing_insert reports whether the bit was new, so one walk answers where two did.
        constexpr auto do_insert(this non_volatile auto&& self, std::size_t x)
                -> std::pair<iterator, bool>
        {
                self.guard_key(x);
                auto const inserted = self.bits().growing_insert(x);
                return {{&self.bits(), x}, inserted};
        }

        constexpr auto do_insert(this non_volatile auto&& self, const_iterator, std::size_t x)
                -> iterator
        {
                self.guard_key(x);
                self.bits().growing_insert(x);
                return {&self.bits(), x};
        }
};

// The key at a position, arriving by conversion; & hands the iterator back, so the pair round-trips.
template<auto Owner, class Value>
class set_reference
{
public:
        using value_type   = Value;
        using adaptor_type = decltype(Owner)::type;
        using iterator     = adaptor_type::template basic_iterator<Value>;

private:
        // Value exists only to put the key's namespaces among the associated ones: it is no second axis.
        static_assert(std::same_as<Value, typename adaptor_type::key_type>);

        storage_ptr_t<typename adaptor_type::bits_type const> m_ptr;
        std::size_t m_idx;

        friend adaptor_type;

        friend iterator;

        [[nodiscard]] constexpr set_reference(storage_ptr_t<typename adaptor_type::bits_type const> ptr, std::size_t idx) noexcept
                : m_ptr(ptr)
                , m_idx(idx)
        {
                // GCC's -fsanitize=null makes an inline variable's address non-constant against nullptr
                if !consteval {
                        assert(m_ptr != nullptr);
                }
        }

public:
        // A value, not a handle to rebind: trivially copyable, never assignable, as a reference to a key is.
        set_reference(set_reference const&)                    = default;
        auto operator=(set_reference const&) -> set_reference& = delete;

        [[nodiscard]] constexpr auto operator&() const noexcept
                -> iterator
        {
                return {m_ptr, m_idx};
        }

        // The one conversion: comparisons are the key's own through it.
        [[nodiscard]] constexpr explicit(false) operator value_type() const noexcept // NOLINT(misc-explicit-constructor)
        {
                return adaptor_type::key_at(m_idx);
        }

        // What this proxy prints as, said once: our std::formatter calls it unqualified, fmt finds it by ADL.
        [[nodiscard]] friend constexpr auto format_as(set_reference ref) noexcept
                -> value_type
        {
                return ref;
        }
};

// What a set owner wraps, so that a view over it names the same storage and reading.
template<class Bits, class Derived, class Key, class KeyMapping, class Compare>
struct owned_storage<set_adaptor<Bits, storage::owned, Derived, Key, KeyMapping, Compare>>
{
        using bits_type = Bits;
};

// NOLINTBEGIN(readability-redundant-parentheses): a call is no primary expression, so the clause needs them.

// The non-member forms copy, so they are the owner's alone: a copied view would write through.
template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator~(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width and requires (Bits b) { b.flip(); }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        storage_access::bits(nrv).flip();
        return nrv;
}

// The keys at the first n positions that x does not hold: a set of a run-time width has no universe but the one named.
template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto complement(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& x, std::size_t n) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store))
{
        XSTD_BITS_ASSERT(n <= x.max_size());
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(x);
        storage_access::bits(nrv).complement(n);
        return nrv;
}

// An inplace set's universe is its capacity, which its type names as a fixed set's does its width.
template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator~(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& x)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and (not set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width) and (Bits::has_static_capacity)
{
        return complement(x, x.max_size());
}

template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator&(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs, set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& rhs) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and requires (set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> c) { c &= c; }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        nrv &= rhs;
        return nrv;
}

template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator|(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs, set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& rhs) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and requires (set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> c) { c |= c; }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        nrv |= rhs;
        return nrv;
}

template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator^(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs, set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& rhs) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and requires (set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> c) { c ^= c; }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        nrv ^= rhs;
        return nrv;
}

template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator-(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs, set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& rhs) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and requires (set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> c) { c -= c; }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        nrv -= rhs;
        return nrv;
}

template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator<<(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs, std::size_t n) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and requires (set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> c) { c <<= n; }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        nrv <<= n;
        return nrv;
}

template<class Bits, storage Store, class Derived, class Key, class KeyMapping, class Compare>
[[nodiscard]] constexpr auto operator>>(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> const& lhs, std::size_t n) noexcept(set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::has_static_width)
        -> set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type
        requires (owns(Store)) and requires (set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare> c) { c >>= n; }
{
        auto nrv = static_cast<set_adaptor<Bits, Store, Derived, Key, KeyMapping, Compare>::derived_type const&>(lhs);
        nrv >>= n;
        return nrv;
}

// NOLINTEND(readability-redundant-parentheses)

} // namespace xstd::bits::detail

// NOLINTBEGIN(bugprone-std-namespace-modification): [namespace.std]/2 admits specializing for a program-defined type.

namespace std {

// std::format over the containers, which prints the key as the key's own formatter does.
template<auto Owner, class Value, class CharT>
struct formatter<xstd::bits::detail::set_reference<Owner, Value>, CharT> : formatter<Value, CharT>
{
        template<class Context>
        [[nodiscard]] constexpr auto format(xstd::bits::detail::set_reference<Owner, Value> ref, Context& ctx) const
        {
                // Unqualified, so ADL finds the proxy's own hidden friend.
                return formatter<Value, CharT>::format(format_as(ref), ctx);
        }
};

#if defined(__cpp_lib_print) && __cpp_lib_print >= 202403L
// [format.formatter.locking]: the key's formatter, so a key whose own formatter locks makes the proxy lock too.
template<auto Owner, class Value>
constexpr bool enable_nonlocking_formatter_optimization<xstd::bits::detail::set_reference<Owner, Value>> = enable_nonlocking_formatter_optimization<Value>;
#endif

} // namespace std

// NOLINTEND(bugprone-std-namespace-modification)

// NOLINTBEGIN(bugprone-std-namespace-modification): [range.view] and [range.range] invite the opt-in.

namespace std::ranges {

// A view is a std::ranges::view outright and borrowed, its iterators pointing at the storage.
template<class Bits>
inline constexpr bool enable_view<xstd::bits::detail::set_adaptor<Bits, xstd::bits::detail::storage::borrowed>> = true;

template<class Bits>
inline constexpr bool enable_borrowed_range<xstd::bits::detail::set_adaptor<Bits, xstd::bits::detail::storage::borrowed>> = true;

} // namespace std::ranges

// NOLINTEND(bugprone-std-namespace-modification)

#endif // XSTD_BITS_BIT_SET_DETAIL_SET_ADAPTOR_HPP
