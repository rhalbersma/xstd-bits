//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_OWNERSHIP_HPP
#define XSTD_BITS_DETAIL_OWNERSHIP_HPP

#include <algorithm>   // min
#include <concepts>    // derived_from, same_as
#include <cstddef>     // size_t
#include <type_traits> // conditional_t, is_const_v, is_volatile_v, remove_const_t, remove_cvref_t

namespace xstd::bits::detail {

// Named for what is owned rather than for the owner: borrowed is the word std::ranges::enable_borrowed_range uses.
enum class storage : bool
{
        owned,
        borrowed,
};

[[nodiscard]] constexpr auto owns(storage s) noexcept
        -> bool
{
        return s == storage::owned;
}

// Named for how much of the storage a view reaches: all of it, or the sub-range a subspan was cut down to.
enum class window : bool
{
        all,
        sub,
};

// The two ways the same blocks are read: as a set of keys, or as a sequence of bools.
struct set_reading_tag
{};

struct sequence_reading_tag
{};

// A sequence of bools whose operators act on every element at once, as std::valarray<bool>'s do.
struct valarray_reading_tag : sequence_reading_tag
{};

// What an owner wraps: declared, never defined, so a view over a type that owns nothing is unsatisfied.
template<class Owner>
struct owned_storage;

// A container answers as the vehicle it derives from, which is the one that knows what it wraps.
template<class Owner>
        requires (not std::same_as<Owner, typename Owner::adaptor_type>) and std::derived_from<Owner, typename Owner::adaptor_type> and requires { typename owned_storage<typename Owner::adaptor_type>::bits_type; }
struct owned_storage<Owner> : owned_storage<typename Owner::adaptor_type>
{};

// One of our owners, of any reading, const or not but never volatile: its storage is named by the owner protocol.
template<class T>
concept owner = (not std::is_volatile_v<T>) and requires { typename owned_storage<std::remove_const_t<T>>::bits_type; };

// One of our views, a window included and never volatile: built on an adaptor, over storage it does not own.
template<class T>
concept view = (not std::is_volatile_v<T>) and (not owner<T>) and requires { typename T::adapted_type; };

// The storage a view over an owner refers to, const where the owner is.
template<class Owner>
using owned_bits_t = std::conditional_t<std::is_const_v<Owner>, typename owned_storage<std::remove_const_t<Owner>>::bits_type const, typename owned_storage<std::remove_const_t<Owner>>::bits_type>;

// The storage under a reading, for the library's free functions: both adaptors befriend this, and nothing else does.
struct storage_access
{
        // Const where the bits are an owner's; a const view's bits stay writable, as a const span's elements do.
        template<class Reading>
        [[nodiscard]] static constexpr auto bits(Reading const& r) noexcept
                -> auto&&
        {
                return static_cast<Reading::adaptor_type const&>(r).bits();
        }

        template<class Reading>
        [[nodiscard]] static constexpr auto bits(Reading& r) noexcept
                -> auto&
        {
                return static_cast<Reading::adaptor_type&>(r).bits();
        }

        // Where a window's position zero sits in that storage.
        template<class Reading>
        [[nodiscard]] static constexpr auto offset(Reading const& r) noexcept
                -> std::size_t
        {
                return static_cast<Reading::adaptor_type const&>(r).offset();
        }

        // A set's positions moved by a count whatever its keys, where its own shifts ask that a key take the count.
        template<class Reading>
                requires requires (Reading& r, std::size_t n) { r.move_up(n); }
        static constexpr auto move_up(Reading& r, std::size_t n) noexcept(noexcept(r.move_up(n)))
                -> void
        {
                r.move_up(n);
        }

        template<class Reading>
                requires requires (Reading& r, std::size_t n) { r.move_down(n); }
        static constexpr auto move_down(Reading& r, std::size_t n) noexcept(noexcept(r.move_down(n)))
                -> void
        {
                r.move_down(n);
        }

        // A window of count positions from offset, through the sequence adaptor's constructor that only windows reach.
        template<class Window, class Bits>
        [[nodiscard]] static constexpr auto window(Bits* bits, std::size_t offset, std::size_t count) noexcept
                -> Window
        {
                return Window(bits, offset, count);
        }

        // The storage a set's iterator steps over: what it points to, or storage rebuilt over the blocks it holds.
        template<class Iterator>
        [[nodiscard]] static constexpr auto iterated_bits(Iterator const& it) noexcept
                -> decltype(auto)
        {
                return *it.m_ptr;
        }

        // Where an iterator stands in that storage, the width itself at the end.
        template<class Iterator>
        [[nodiscard]] static constexpr auto position(Iterator const& it) noexcept
                -> std::size_t
        {
                if constexpr (std::remove_cvref_t<decltype(*it.m_ptr)>::is_trimmed) {
                        return std::ranges::min(it.m_idx, it.m_ptr->size());
                } else {
                        return it.m_idx;
                }
        }

        // Moves an iterator to a position, the width again being the end.
        template<class Iterator>
        static constexpr auto reposition(Iterator& it, std::size_t n) noexcept
                -> void
        {
                if constexpr (std::remove_cvref_t<decltype(*it.m_ptr)>::is_trimmed) {
                        it.m_idx = it.m_ptr->position_or_end(n);
                } else {
                        it.m_idx = n;
                }
        }
};

// Whether a container, owner or view, reads its blocks as R: a refinement of R answers for R.
template<class T, class R>
concept reads = std::derived_from<typename std::remove_const_t<T>::reads_as, R>;

// Whether a view of reading R may refer into Owner.
template<class Owner, class R>
concept owner_reading = owner<Owner> and reads<Owner, R>;

// Whether a view of reading R over Bits can refer into Owner: same storage, const flowing owner to view.
template<class Owner, class Bits, class R>
concept owner_of =
        owner_reading<Owner, R> and
        std::same_as<typename owned_storage<std::remove_const_t<Owner>>::bits_type, std::remove_const_t<Bits>> and
        (std::is_const_v<Bits> or not std::is_const_v<Owner>);

// A container or view of this library that reads its blocks as bools.
template<class R>
concept reads_bools = reads<std::remove_cvref_t<R>, sequence_reading_tag>;

// One that reads them as keys.
template<class R>
concept reads_keys = reads<std::remove_cvref_t<R>, set_reading_tag>;

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_OWNERSHIP_HPP
