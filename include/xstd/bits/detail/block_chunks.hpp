//          Copyright Rein Halbersma 2014-2026.
// Distributed under the Boost Software License, Version 1.0.
//    (See accompanying file LICENSE_1_0.txt or copy at
//          http://www.boost.org/LICENSE_1_0.txt)

#ifndef XSTD_BITS_DETAIL_BLOCK_CHUNKS_HPP
#define XSTD_BITS_DETAIL_BLOCK_CHUNKS_HPP

#include <cstddef> // size_t

namespace xstd::bits::detail {

// The smaller of two counts: one comparison, which <algorithm> would cost every header including this one.
[[nodiscard]] constexpr auto min_count(std::size_t a, std::size_t b) noexcept
        -> std::size_t
{
        return b < a ? b : a;
}

// Whether pred(k, count) holds for a chunk of [n, n + len), lowest first: a head to a multiple of Digits, whole blocks.
template<std::size_t Digits, class Pred>
constexpr auto find_chunk(std::size_t n, std::size_t len, Pred pred)
        -> bool
{
        auto const head = min_count(len, (Digits - (n % Digits)) % Digits);
        if (head != 0UZ and pred(0UZ, head)) {
                return true;
        }
        auto const rest = (len - head) % Digits;
        auto const tail = len - rest;
        for (auto k = head; k < tail; k += Digits) {
                if (pred(k, Digits)) {
                        return true;
                }
        }
        return rest != 0UZ and pred(tail, rest);
}

// The mirror, highest first: what lies above the last multiple of Digits, whole blocks, then the head below the first.
template<std::size_t Digits, class Pred>
constexpr auto find_chunk_down(std::size_t n, std::size_t len, Pred pred)
        -> bool
{
        auto const head = min_count(len, (Digits - (n % Digits)) % Digits);
        auto const rest = (len - head) % Digits;
        auto const tail = len - rest;
        if (rest != 0UZ and pred(tail, rest)) {
                return true;
        }
        for (auto k = tail - Digits, m = (tail - head) / Digits; m != 0UZ; k -= Digits, --m) {
                if (pred(k, Digits)) {
                        return true;
                }
        }
        return head != 0UZ and pred(0UZ, head);
}

// f(k, count) for every chunk find_chunk walks, lowest first.
template<std::size_t Digits, class F>
constexpr auto for_each_chunk(std::size_t n, std::size_t len, F f)
        -> void
{
        find_chunk<Digits>(n, len, [&](std::size_t k, std::size_t count) -> bool {
                f(k, count);
                return false;
        });
}

// f(k, count) for every chunk find_chunk_down walks, highest first.
template<std::size_t Digits, class F>
constexpr auto for_each_chunk_down(std::size_t n, std::size_t len, F f)
        -> void
{
        find_chunk_down<Digits>(n, len, [&](std::size_t k, std::size_t count) -> bool {
                f(k, count);
                return false;
        });
}

} // namespace xstd::bits::detail

#endif // XSTD_BITS_DETAIL_BLOCK_CHUNKS_HPP
