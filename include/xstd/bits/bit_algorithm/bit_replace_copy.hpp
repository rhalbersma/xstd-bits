//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_COPY_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_COPY_HPP

#include <xstd/bits/bit_algorithm/detail/blit.hpp>            // transform_bools
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, bool_output_iterator
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <algorithm>                                          // replace_copy_result
#include <cstddef>                                            // ptrdiff_t
#include <ranges>                                             // borrowed_iterator_t, end, size

namespace xstd::ranges {

// std::ranges::replace_copy(r, out, old_value, new_value), a block at a time through what replace does to one bool.
template<bits::detail::reads_bools R, bits::detail::bool_output_iterator O>
constexpr auto bit_replace_copy(R&& r, O out, bool old_value, bool new_value) noexcept
        -> std::ranges::replace_copy_result<std::ranges::borrowed_iterator_t<R>, O>
{
        using bits::detail::storage_access;
        auto const n = std::ranges::size(r);
        auto f       = [=](bool b) noexcept -> bool { return b == old_value ? new_value : b; };
        bits::detail::transform_bools(storage_access::iterated_bits(out), storage_access::position(out), storage_access::bits(r), bits::detail::first_position(r), n, f);
        return {std::ranges::borrowed_iterator_t<R>(std::ranges::end(r)), out + static_cast<std::ptrdiff_t>(n)};
}

// std::ranges::replace_copy(first, last, out, old_value, new_value), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, bits::detail::bool_output_iterator O>
constexpr auto bit_replace_copy(I first, S last, O out, bool old_value, bool new_value) noexcept
        -> std::ranges::replace_copy_result<I, O>
{
        auto w               = bits::detail::iterator_window(first, last);
        auto const [in, end] = xstd::ranges::bit_replace_copy(w, out, old_value, new_value);
        return {bits::detail::rebased(first, in), end};
}

} // namespace xstd::ranges

namespace xstd {

// std::replace_copy(first, last, out, old_value, new_value): the end of what was written.
template<bits::detail::bool_iterator I, bits::detail::bool_output_iterator O>
constexpr auto bit_replace_copy(I first, I last, O out, bool old_value, bool new_value) noexcept
        -> O
{
        return xstd::ranges::bit_replace_copy(first, last, out, old_value, new_value).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_REPLACE_COPY_HPP
