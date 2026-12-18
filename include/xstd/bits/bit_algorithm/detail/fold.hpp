//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_DETAIL_FOLD_HPP
#define XSTD_BITS_BIT_ALGORITHM_DETAIL_FOLD_HPP

#include <xstd/bits/bit_algorithm/detail/walk.hpp> // walk
#include <concepts>                                // assignable_from, convertible_to, copy_constructible, invocable, movable
#include <functional>                              // invoke
#include <optional>                                // optional
#include <type_traits>                             // decay_t, invoke_result_t
#include <utility>                                 // move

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

// f folded from init over r's elements by value, in r's order, or Reverse against it with f's arguments swapped.
template<bool Reverse, class U, class R, class T, class F>
[[nodiscard]] constexpr auto fold(R const& r, T init, F& f)
        -> U
{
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

// The same fold from the first element walked, or nothing over an empty range.
template<bool Reverse, class U, class R, class F>
[[nodiscard]] constexpr auto fold_first(R const& r, F& f)
        -> std::optional<U>
{
        auto acc = std::optional<U>();
        auto g   = [&](auto x) -> void {
                if (not acc) {
                        acc.emplace(x);
                } else if constexpr (Reverse) {
                        *acc = std::invoke(f, x, std::move(*acc));
                } else {
                        *acc = std::invoke(f, std::move(*acc), x);
                }
        };
        walk<Reverse>(r, g);
        return acc;
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_BIT_ALGORITHM_DETAIL_FOLD_HPP
