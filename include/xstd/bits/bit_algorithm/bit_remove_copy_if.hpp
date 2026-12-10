//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_COPY_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_COPY_IF_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/bit_algorithm/detail/select.hpp>          // keep_bools, kept_by
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <algorithm>                                          // remove_copy_if_result
#include <concepts>                                           // predicate
#include <cstddef>                                            // ptrdiff_t
#include <functional>                                         // not_fn
#include <ranges>                                             // borrowed_iterator_t, end
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::remove_copy_if(r, out, pred), copy_if with pred negated: a copy, a fill or nothing.
template<bits::detail::reads_bools R, bits::detail::bool_output_iterator O, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_remove_copy_if(R&& r, O out, Pred pred)
        -> std::ranges::remove_copy_if_result<std::ranges::borrowed_iterator_t<R>, O>
{
        using bits::detail::storage_access;
        auto const kept = bits::detail::keep_bools(r, storage_access::iterated_bits(out), storage_access::position(out), bits::detail::kept_by(r, std::not_fn(pred)));
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), out + static_cast<std::ptrdiff_t>(kept)};
}

// std::ranges::remove_copy_if(first, last, out, pred), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, bits::detail::bool_output_iterator O, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_remove_copy_if(I first, S last, O out, Pred pred)
        -> std::ranges::remove_copy_if_result<I, O>
{
        auto w               = bits::detail::iterator_window(first, last);
        auto const [in, end] = xstd::ranges::bit_remove_copy_if(w, out, std::move(pred));
        return {bits::detail::rebased(first, in), end};
}

} // namespace xstd::ranges

namespace xstd {

// std::remove_copy_if(first, last, out, pred): the end of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O, class Pred>
        requires std::predicate<Pred&, bool>
constexpr auto bit_remove_copy_if(I first, I last, O out, Pred pred)
        -> O
{
        return xstd::ranges::bit_remove_copy_if(first, last, out, std::move(pred)).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_COPY_IF_HPP
