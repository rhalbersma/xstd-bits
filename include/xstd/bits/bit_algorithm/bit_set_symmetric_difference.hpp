//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_SET_SYMMETRIC_DIFFERENCE_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_SET_SYMMETRIC_DIFFERENCE_HPP

#include <xstd/bits/bit_algorithm/detail/key_window.hpp> // bounds_of, key_adaptor_t, key_sentinel_for, same_key_iterators, write_keys
#include <xstd/bits/detail/iterator_concepts.hpp>        // key_iterator
#include <xstd/bits/detail/key_order.hpp>                // descends, same_keys
#include <xstd/bits/detail/ownership.hpp>                // reads_keys, storage_access
#include <algorithm>                                     // set_symmetric_difference_result
#include <concepts>                                      // same_as
#include <cstdint>                                       // uint64_t
#include <iterator>                                      // iter_value_t, output_iterator
#include <ranges>                                        // borrowed_iterator_t, end
#include <type_traits>                                   // remove_cvref_t, type_identity_t
#include <utility>                                       // declval, move

namespace xstd::ranges {

// std::ranges::set_symmetric_difference(s1, s2) as a set, which s1 ^ s2 spells; s2 converts to s1's type.
template<bits::detail::reads_keys S>
        requires requires (S const& s) { { s ^ s } -> std::same_as<S>; }
[[nodiscard]] constexpr auto bit_set_symmetric_difference(S const& s1, std::type_identity_t<S> const& s2) noexcept(noexcept(std::declval<S const&>() ^ std::declval<S const&>()))
        -> S
{
        return s1 ^ s2;
}

// std::ranges::set_symmetric_difference(first1, last1, first2, last2, out), a word at a time: each key written once, in the order the ranges share.
template<bits::detail::key_iterator I1, bits::detail::key_sentinel_for<I1> S1, bits::detail::key_iterator I2, bits::detail::key_sentinel_for<I2> S2, std::output_iterator<std::iter_value_t<I1>> O>
        requires bits::detail::same_key_iterators<I1, I2>
constexpr auto bit_set_symmetric_difference(I1 first1, S1 last1, I2 first2, S2 last2, O out)
        -> std::ranges::set_symmetric_difference_result<I1, I2, O>
{
        using adaptor_type = bits::detail::key_adaptor_t<I1>;
        decltype(auto) x   = bits::detail::storage_access::iterated_bits(first1);
        decltype(auto) y   = bits::detail::storage_access::iterated_bits(first2);
        out                = bits::detail::write_keys<bits::detail::descends<adaptor_type>, typename adaptor_type::key_type, typename adaptor_type::key_mapping_type>(x, bits::detail::bounds_of(first1, last1), y, bits::detail::bounds_of(first2, last2), [](std::uint64_t xw, std::uint64_t yw) -> std::uint64_t { return xw ^ yw; }, std::move(out));
        return {std::move(last1), std::move(last2), std::move(out)};
}

// std::ranges::set_symmetric_difference(r1, r2, out) over two sets, of any storages whose keys mean the same positions in the same order.
template<bits::detail::reads_keys R1, bits::detail::reads_keys R2, std::output_iterator<typename std::remove_cvref_t<R1>::key_type> O>
        requires bits::detail::same_keys<R1, R2>
constexpr auto bit_set_symmetric_difference(R1&& r1, R2&& r2, O out)
        -> std::ranges::set_symmetric_difference_result<std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>, O>
{
        using set_type = std::remove_cvref_t<R1>;
        auto const& x  = bits::detail::storage_access::bits(r1);
        auto const& y  = bits::detail::storage_access::bits(r2);
        out            = bits::detail::write_keys<bits::detail::descends<set_type>, typename set_type::key_type, typename set_type::key_mapping_type>(x, bits::detail::bounds_of(x), y, bits::detail::bounds_of(y), [](std::uint64_t xw, std::uint64_t yw) -> std::uint64_t { return xw ^ yw; }, std::move(out));
        return {std::ranges::borrowed_iterator_t<R1>(std::ranges::end(r1)), std::ranges::borrowed_iterator_t<R2>(std::ranges::end(r2)), std::move(out)};
}

} // namespace xstd::ranges

namespace xstd {

// std::set_symmetric_difference(first1, last1, first2, last2, out) over two ranges of keys: out past the last key written.
template<bits::detail::key_iterator I1, bits::detail::key_iterator I2, std::output_iterator<std::iter_value_t<I1>> O>
        requires bits::detail::same_key_iterators<I1, I2>
constexpr auto bit_set_symmetric_difference(I1 first1, I1 last1, I2 first2, I2 last2, O out)
        -> O
{
        return xstd::ranges::bit_set_symmetric_difference(first1, last1, first2, last2, std::move(out)).out;
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_SET_SYMMETRIC_DIFFERENCE_HPP
