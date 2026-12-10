//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_BIT_ALGORITHM_BIT_FIND_IF_HPP
#define XSTD_BITS_BIT_ALGORITHM_BIT_FIND_IF_HPP

#include <xstd/bits/bit_algorithm/detail/find.hpp>            // find_value
#include <xstd/bits/bit_algorithm/detail/find_if.hpp>         // find_key_if
#include <xstd/bits/bit_algorithm/detail/iterator_window.hpp> // bool_sentinel_for, iterator_window, rebased
#include <xstd/bits/bit_algorithm/detail/key_window.hpp>      // bounds_of, find_position, key_adaptor_t, key_sentinel_for, window_word
#include <xstd/bits/detail/iterator_concepts.hpp>             // bool_iterator, key_iterator
#include <xstd/bits/detail/key_order.hpp>                     // descends
#include <xstd/bits/detail/ownership.hpp>                     // reads_bools, reads_keys, storage_access
#include <xstd/bits/detail/sequence_storage.hpp>              // first_position
#include <concepts>                                           // predicate
#include <cstddef>                                            // ptrdiff_t, size_t
#include <cstdint>                                            // uint64_t
#include <functional>                                         // invoke
#include <iterator>                                           // iter_value_t
#include <ranges>                                             // begin, borrowed_iterator_t, end, range_value_t, size
#include <utility>                                            // move

namespace xstd::ranges {

// std::ranges::find_if(r, pred), a block at a time: the first key or bool, in the order r iterates, that pred accepts.
template<class R, class Pred>
        requires (bits::detail::reads_keys<R> or bits::detail::reads_bools<R>) and std::predicate<Pred&, std::ranges::range_value_t<R>>
[[nodiscard]] constexpr auto bit_find_if(R&& r, Pred pred)
        -> std::ranges::borrowed_iterator_t<R>
{
        using result_type = std::ranges::borrowed_iterator_t<R>;
        if constexpr (bits::detail::reads_keys<R>) {
                auto const key = bits::detail::find_key_if(r, pred);
                return key ? result_type(r.find(*key)) : result_type(std::ranges::end(r));
        } else {
                // An equality-preserving pred answers each bool alike, so two calls decide what one per element would.
                auto const n = std::ranges::size(r);
                if (n < 2UZ) {
                        return n == 1UZ and std::invoke(pred, static_cast<bool>(*std::ranges::begin(r))) ? result_type(std::ranges::begin(r)) : result_type(std::ranges::end(r));
                }
                auto const on_false = static_cast<bool>(std::invoke(pred, false));
                auto const on_true  = static_cast<bool>(std::invoke(pred, true));
                // A conditional, not an if: a stateless pred makes both answers constant, which C4127 refuses in an if.
                return on_false != on_true ? result_type(std::ranges::begin(r) + static_cast<std::ptrdiff_t>(bits::detail::find_value(bits::detail::storage_access::bits(r), bits::detail::first_position(r), n, on_true))) : on_true ? result_type(std::ranges::begin(r))
                                                                                                                                                                                                                                      : result_type(std::ranges::end(r));
        }
}

// std::ranges::find_if(first, last, pred) over a range of keys, a word at a time: the first key pred accepts.
template<bits::detail::key_iterator I, bits::detail::key_sentinel_for<I> S, class Pred>
        requires std::predicate<Pred&, std::iter_value_t<I>>
[[nodiscard]] constexpr auto bit_find_if(I first, S last, Pred pred)
        -> I
{
        using adaptor_type = bits::detail::key_adaptor_t<I>;
        decltype(auto) c   = bits::detail::storage_access::iterated_bits(first);
        auto const b       = bits::detail::bounds_of(first, last);
        auto const word    = [&](std::size_t k) -> std::uint64_t { return bits::detail::window_word(c, k, b); };
        auto accepts       = [&](std::size_t p) -> bool { return static_cast<bool>(std::invoke(pred, adaptor_type::key_mapping_type::from_index(p))); };
        if (auto const p = bits::detail::find_position<bits::detail::descends<adaptor_type>>(b, word, accepts)) {
                bits::detail::storage_access::reposition(first, *p);
                return first;
        }
        return last;
}

// std::ranges::find_if(first, last, pred), over the positions [first, last) as a window.
template<bits::detail::bool_iterator I, bits::detail::bool_sentinel_for<I> S, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_find_if(I first, S last, Pred pred)
        -> I
{
        auto w = bits::detail::iterator_window(first, last);
        return bits::detail::rebased(first, xstd::ranges::bit_find_if(w, pred));
}

} // namespace xstd::ranges

namespace xstd {

// std::find_if(first, last, pred).
template<bits::detail::bool_iterator I, class Pred>
        requires std::predicate<Pred&, bool>
[[nodiscard]] constexpr auto bit_find_if(I first, I last, Pred pred)
        -> I
{
        return xstd::ranges::bit_find_if(first, last, std::move(pred));
}

// std::find_if(first, last, pred) over a range of keys.
template<bits::detail::key_iterator I, class Pred>
        requires std::predicate<Pred&, std::iter_value_t<I>>
[[nodiscard]] constexpr auto bit_find_if(I first, I last, Pred pred)
        -> I
{
        return xstd::ranges::bit_find_if(first, last, std::move(pred));
}

} // namespace xstd

#endif // XSTD_BITS_BIT_ALGORITHM_BIT_FIND_IF_HPP
