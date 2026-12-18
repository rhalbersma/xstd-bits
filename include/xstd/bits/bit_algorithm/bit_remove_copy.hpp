//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_COPY_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_COPY_HPP

#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/bit_algorithm/detail/select.hpp>          // keep_bools, kept_values
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <algorithm>                                          // remove_copy_result
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // borrowed_iterator_t, end

namespace xstd::ranges {

// std::ranges::remove_copy(r, out, value), the other value filled in, as many as r holds.
template<bits::detail::reads_bools R, bits::detail::bool_output_iterator O>
constexpr auto bit_remove_copy(R&& r, O out, bool value) noexcept
        -> std::ranges::remove_copy_result<std::ranges::borrowed_iterator_t<R>, O>
{
        using bits::detail::storage_access;
        auto const kept = bits::detail::keep_bools(r, storage_access::iterated_bits(out), storage_access::position(out), bits::detail::kept_values{.if_false = value, .if_true = not value});
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), out + static_cast<std::ptrdiff_t>(kept)};
}

// std::ranges::remove_copy(first, last, out, value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, bits::detail::bool_output_iterator O>
constexpr auto bit_remove_copy(I first, S last, O out, bool value) noexcept
        -> std::ranges::remove_copy_result<I, O>
{
        auto w               = bits::detail::iterator_window(first, last);
        auto const [in, end] = xstd::ranges::bit_remove_copy(w, out, value);
        return {bits::detail::rebased(first, in), end};
}

} // namespace xstd::ranges

namespace xstd {

// std::remove_copy(first, last, out, value): the end of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O>
constexpr auto bit_remove_copy(I first, I last, O out, bool value) noexcept
        -> O
{
        return xstd::ranges::bit_remove_copy(first, last, out, value).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REMOVE_COPY_HPP
