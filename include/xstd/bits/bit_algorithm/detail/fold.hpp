//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FOLD_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FOLD_HPP

#include <xstd/bits/bit_algorithm/detail/count.hpp> // count_true
#include <xstd/bits/bit_algorithm/detail/walk.hpp>  // walk, walk_after_first
#include <xstd/bits/detail/ownership.hpp>           // reads_bools
#include <concepts>                                 // assignable_from, convertible_to, copy_constructible, integral, invocable, movable, same_as
#include <functional>                               // bit_xor, invoke, plus
#include <iterator>                                 // prev
#include <optional>                                 // nullopt, optional
#include <ranges>                                   // begin, empty, end, range_value_t
#include <type_traits>                              // decay_t, invoke_result_t
#include <utility>                                  // move

namespace xstd::bits::detail {

// [alg.fold]'s indirectly-binary-left-foldable, with the element V taken by value rather than through a reference.
template<class F, class T, class V, class U = std::decay_t<std::invoke_result_t<F&, T, V>>>
concept left_foldable = std::copy_constructible<F> and std::invocable<F&, T, V> and std::movable<U> and std::convertible_to<T, U> and std::invocable<F&, U, V> and std::assignable_from<U&, std::invoke_result_t<F&, U, V>>;

// [alg.fold]'s indirectly-binary-right-foldable: the same, with f taking the element first and the fold second.
template<class F, class T, class V, class U = std::decay_t<std::invoke_result_t<F&, V, T>>>
concept right_foldable = std::copy_constructible<F> and std::invocable<F&, V, T> and std::movable<U> and std::convertible_to<T, U> and std::invocable<F&, V, U> and std::assignable_from<U&, std::invoke_result_t<F&, V, U>>;

template<class F, class T, class V>
using left_fold_t = std::decay_t<std::invoke_result_t<F&, T, V>>;

template<class F, class T, class V>
using right_fold_t = std::decay_t<std::invoke_result_t<F&, V, T>>;

// Folds of bools that a count answers: a sum adds one for every true, and an exclusive or flips with each.
template<class R, class U, class F>
concept folds_by_count = reads_bools<R const&> and std::integral<U> and (std::same_as<F, std::plus<>> or std::same_as<F, std::bit_xor<>>);

// f folded from init over r's elements by value, in r's order, or Reverse against it with f's arguments swapped.
template<bool Reverse, class U, class R, class T, class F>
[[nodiscard]] constexpr auto fold(R const& r, T init, F& f)
        -> U
{
        if constexpr (std::integral<T> and folds_by_count<R, U, F>) {
                auto const count = count_true(r);
                return static_cast<U>(f(static_cast<U>(init), static_cast<U>(std::same_as<F, std::plus<>> ? count : count % 2UZ)));
        }
        U acc  = std::move(init);
        auto g = [&](auto x) -> void {
                if constexpr (Reverse) {
                        acc = std::invoke(f, x, std::move(acc));
                } else {
                        acc = std::invoke(f, std::move(acc), x);
                }
        };
        walk<Reverse>(r, g);
        return acc;
}

// The element a walk over a non-empty r meets first, by value: r's first, or Reverse its last.
template<bool Reverse, class R>
[[nodiscard]] constexpr auto first_walked(R const& r)
        -> std::ranges::range_value_t<R const>
{
        if constexpr (Reverse) {
                return *std::ranges::prev(std::ranges::end(r));
        } else {
                return *std::ranges::begin(r);
        }
}

// The same fold from the first element walked, or nothing over an empty range.
template<bool Reverse, class U, class R, class F>
[[nodiscard]] constexpr auto fold_first(R const& r, F& f)
        -> std::optional<U>
{
        if (std::ranges::empty(r)) {
                return std::nullopt;
        }
        if constexpr (folds_by_count<R, U, F>) {
                return std::optional<U>(fold<Reverse, U>(r, U{}, f));
        }
        U acc  = first_walked<Reverse>(r);
        auto g = [&](auto x) -> void {
                if constexpr (Reverse) {
                        acc = std::invoke(f, x, std::move(acc));
                } else {
                        acc = std::invoke(f, std::move(acc), x);
                }
        };
        walk_after_first<Reverse>(r, g);
        return std::optional<U>(std::move(acc));
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FOLD_HPP
