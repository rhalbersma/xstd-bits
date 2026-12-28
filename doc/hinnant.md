# Hinnant's benchmark

In [On `vector<bool>`](https://howardhinnant.github.io/onvectorbool.html) (2012), Howard Hinnant argued that a packed
sequence of bits is a fine data structure, and that what makes it fast or slow is whether the algorithms over it work
a word at a time. He timed seven algorithms three ways: over a hypothetical non-specialized `vector<bool>`, one
`bool` a position, which he normalized to 1, and over a hypothetical packed `bit_vector<>` with generic algorithms and
with ones that work a word at a time. This page runs his seven tests over this library.

## The tests

Each test is his, over 100,000 positions:

| Algorithm | Test |
| :-- | :-- |
| `find` | `c[95000] = true`, then `find(c.begin(), c.end(), true)` |
| `count` | `c[95000] = true`, then `count(c.begin(), c.end(), true)` |
| `fill` | `fill(c.begin(), c.end(), true)` |
| `copy` | `copy(c1.begin(), c1.end(), c2.begin())` |
| `swap_ranges` | `swap_ranges(c1.begin(), c1.end(), c2.begin())` |
| `rotate` | `rotate(c.begin(), c.begin() + c.size() / 4, c.end())` |
| `equal` | `equal(c1.begin(), c1.end(), c2.begin())`, over two equal sequences |

## The columns

| Column | Container | Algorithms |
| :-- | :-- | :-- |
| `vector<unsigned char>` | `std::vector<unsigned char>`, one byte a position | `std::` |
| Boost `vector<bool>` | `boost::container::vector<bool>`, one `bool` a byte | `std::` |
| `std::vector<bool>` | `std::vector<bool>`, packed | `std::`, as the standard library ships them |
| Boost `dynamic_bitset` | `boost::dynamic_bitset<>`, packed | its own members, as translated below |
| `std::` on `bit_vector` | `xstd::bit_vector` | `std::`, a proxy at a time through its iterators |
| `bit_` on `bit_vector` | `xstd::bit_vector` | `xstd::bit_find` and the rest, in the classic shape his tests call |

The first two columns are unpacked. `vector<unsigned char>` is the non-specialized sequence Hinnant normalized to, and
Boost.Container, which does not specialize `vector<bool>`, gives the same layout under the name he had to call
hypothetical. `std::vector<bool>` is what a user of the standard library has: libc++ adapts several of these algorithms
to its words, following Hinnant's own work, and libstdc++ adapts only `fill`. Boost.DynamicBitset is the packed
alternative most users reach for, and its word-wise operations are members rather than algorithms. The last two run the
same packed container through the standard algorithms and through this library's.

Each cell is the median time of one call, in nanoseconds, over ten repetitions. Each standard library is built by its
own compiler, libstdc++ by GCC and libc++ by Clang, as their users build them.

## Hinnant's claims

His tables make two claims: the generic standard algorithms pessimize a packed `vector<bool>`, and algorithms adapted
to its words exploit it. The first is libstdc++'s `vector<bool>` against its `vector<unsigned char>`, as libstdc++
runs the generic algorithms over it, `fill` alone excepted. The second is libc++'s, which carries his own word-wise
algorithms. Each `vector<bool>` is timed beside its own library's `vector<unsigned char>`: A is libc++'s and A′
libstdc++'s, each 1.0, B is libc++'s `vector<bool>` with its ratio to A, and C libstdc++'s with its ratio to A′, as
Hinnant divided by his unpacked sequence. His 2012 ratios stand beside them. D and E run this library's `bit_vector`
through the standard algorithms and through its own, each divided by the same A or A′.

Both claims hold, and the first more strongly than in 2012. The generic algorithms still step a packed sequence a
proxy at a time, a dependent test, shift and carry for each bit that no compiler vectorizes, while the unpacked bytes
they are divided by run through `memchr`, `memmove`, `memset` and `memcmp`, which glibc dispatches to AVX2 or AVX-512
whatever `-march` says, or through loops the compiler vectorizes even at x86-64-v2. The byte side gained what SIMD
gives and the proxy side did not, so C's ratios grow well past Hinnant's, and B's word-wise lead narrows for the same
reason: its words gained less from SIMD than the bytes it is divided by.

### x86-64-v2 and x86-64-v4

Hinnant timed "an Intel Core i5 in 64 bit mode", and said no more. Any Core i5 of 2012 had SSE4.2 and none had AVX2,
which puts his machine at x86-64-v2 at least and below x86-64-v3, two of the four levels of the x86-64 psABI. The
claims are timed on both: at x86-64-v2 by `benchmark.sequence.hinnant_2012`, an executable of its own built with
`-march=x86-64-v2`, and at x86-64-v4, which adds AVX2 and AVX-512, by the main benchmark. Every column of the main
tables is built with `-march=x86-64-v4`, so that they compare across machines that have it rather than following
whichever processor runs them. Neither level sets `-mtune`, which `-march=native` would, and x86-64-v4 lacks AVX-512's
vector population count, which leaves every packed `count` to scalar `popcnt`.

The levels bind what the compiler emits, not the C library: `find`, `fill`, `copy` and `equal` over bytes go through
glibc's `memchr`, `memset`, `memmove` and `memcmp`, which pick their own versions at run time at either level. MSVC
takes neither flag, and builds both executables for its x64 default.

### Translating the tests to `dynamic_bitset`

Its members work on the whole bitset, which is what Hinnant's tests ask for, so each test takes the member that does
the same work. Where none does, the column moves one bit at a time.

| Algorithm | `dynamic_bitset` | Word-wise |
| :-- | :-- | :-- |
| `find` | `c.find_first()` | yes |
| `count` | `c.count()` | yes |
| `fill` | `c.set()` | yes |
| `copy` | `c2 = c1` | yes |
| `swap_ranges` | a loop swapping `c1[i]` and `c2[i]` | no: its `swap` exchanges the two buffers in constant time, which moves no bits, and `std::swap_ranges` does not compile, as its bit reference has no `swap` |
| `rotate` | `c = (c >> c.size() / 4) \| (c << (c.size() - c.size() / 4))` | yes, through two temporaries |
| `equal` | `c1 == c2` | yes |

None of these members takes a subrange: `find_first` and `find_next` search from a position to the end, and `count`,
assignment and `==` take the whole bitset. The other columns' algorithms take any window, as the standard ones do.

## Results

Times for GCC with libstdc++ and Clang with libc++, then Hinnant's claims. MSVC, with its own standard library, follows
from a CI run, as no Windows machine runs here.

The `bit_` algorithms are first or within 4% of first in every row. The rows they do not win outright are over whole
sequences that take one pass of `memset`, `memmove`, `memcmp` or `popcnt`, where `dynamic_bitset` makes the same pass.

#### GCC 15, libstdc++, ns

| Algorithm | `vector<unsigned char>` | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 998 | 1,206 | 74,057 | 939 | 47,990 | 113 |
| `count` | 6,625 | 31,191 | 75,679 | 693 | 64,835 | 699 |
| `fill` | 1,934 | 1,951 | 69.6 | 72.9 | 119,307 | 68.8 |
| `copy` | 2,335 | 2,330 | 188,045 | 91.8 | 137,913 | 91.0 |
| `swap_ranges` | 3,846 | 3,821 | 199,113 | 212,565 | 230,395 | 300 |
| `rotate` | 2,467 | 2,476 | 222,639 | 1,476 | 179,167 | 844 |
| `equal` | 2,066 | 31,111 | 119,653 | 129 | 92,962 | 132 |

#### Clang 22, libc++, ns

| Algorithm | `vector<unsigned char>` | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 1,001 | 998 | 263 | 253 | 59,022 | 131 |
| `count` | 9,154 | 7,767 | 332 | 330 | 13,567 | 331 |
| `fill` | 1,924 | 1,921 | 72.6 | 71.4 | 21,092 | 72.7 |
| `copy` | 2,338 | 2,334 | 93.0 | 91.0 | 136,846 | 92.2 |
| `swap_ranges` | 3,801 | 3,821 | 188 | 237,680 | 238,994 | 156 |
| `rotate` | 3,000 | 3,003 | 2,237 | 1,415 | 165,946 | 652 |
| `equal` | 2,074 | 2,069 | 426 | 130 | 46,571 | 135 |

#### Hinnant's claims, x86-64-v2, ns (ratio)

| Algorithm | A: libc++ `vector<unsigned char>` | A′: libstdc++ `vector<unsigned char>` | B: libc++ `vector<bool>` | C: libstdc++ `vector<bool>` | Hinnant 2012, B | Hinnant 2012, C |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 1,005 (1.0) | 996 (1.0) | 378 (0.38) | 73,903 (74.2) | 0.013 | 1.60 |
| `count` | 28,941 (1.0) | 20,969 (1.0) | 610 (0.021) | 92,764 (4.42) | 0.044 | 1.02 |
| `fill` | 1,927 (1.0) | 1,924 (1.0) | 73.1 (0.038) | 64.8 (0.034) | 0.40 | 38.0 |
| `copy` | 2,339 (1.0) | 2,325 (1.0) | 93.1 (0.040) | 194,582 (83.7) | 0.36 | 34.0 |
| `swap_ranges` | 3,733 (1.0) | 4,874 (1.0) | 257 (0.069) | 207,152 (42.5) | 0.065 | 4.00 |
| `rotate` | 3,249 (1.0) | 4,106 (1.0) | 2,299 (0.71) | 214,893 (52.3) | 0.59 | 17.9 |
| `equal` | 2,065 (1.0) | 2,054 (1.0) | 377 (0.18) | 138,207 (67.3) | 0.016 | 3.33 |

#### `bit_vector`, x86-64-v2, ns (ratio to A or A′)

| Algorithm | D: `std::`, libc++ | D′: `std::`, libstdc++ | E: `bit_`, libc++ | E′: `bit_`, libstdc++ |
| :-- | --: | --: | --: | --: |
| `find` | 59,024 (58.7) | 47,646 (47.9) | 186 (0.19) | 123 (0.12) |
| `count` | 57,626 (1.99) | 64,207 (3.06) | 485 (0.017) | 685 (0.033) |
| `fill` | 60,505 (31.4) | 125,409 (65.2) | 72.5 (0.038) | 68.7 (0.036) |
| `copy` | 140,388 (60.0) | 152,940 (65.8) | 91.9 (0.039) | 97.9 (0.042) |
| `swap_ranges` | 384,995 (103.1) | 354,752 (72.8) | 258 (0.069) | 485 (0.099) |
| `rotate` | 163,451 (50.3) | 182,423 (44.4) | 839 (0.26) | 1,279 (0.31) |
| `equal` | 70,356 (34.1) | 99,574 (48.5) | 135 (0.065) | 132 (0.064) |

#### Hinnant's claims, x86-64-v4, ns (ratio)

| Algorithm | A: libc++ `vector<unsigned char>` | A′: libstdc++ `vector<unsigned char>` | B: libc++ `vector<bool>` | C: libstdc++ `vector<bool>` | Hinnant 2012, B | Hinnant 2012, C |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 1,001 (1.0) | 998 (1.0) | 263 (0.26) | 74,057 (74.2) | 0.013 | 1.60 |
| `count` | 9,154 (1.0) | 6,625 (1.0) | 332 (0.036) | 75,679 (11.4) | 0.044 | 1.02 |
| `fill` | 1,924 (1.0) | 1,934 (1.0) | 72.6 (0.038) | 69.6 (0.036) | 0.40 | 38.0 |
| `copy` | 2,338 (1.0) | 2,335 (1.0) | 93.0 (0.040) | 188,045 (80.5) | 0.36 | 34.0 |
| `swap_ranges` | 3,801 (1.0) | 3,846 (1.0) | 188 (0.049) | 199,113 (51.8) | 0.065 | 4.00 |
| `rotate` | 3,000 (1.0) | 2,467 (1.0) | 2,237 (0.75) | 222,639 (90.3) | 0.59 | 17.9 |
| `equal` | 2,074 (1.0) | 2,066 (1.0) | 426 (0.21) | 119,653 (57.9) | 0.016 | 3.33 |

#### `bit_vector`, x86-64-v4, ns (ratio to A or A′)

| Algorithm | D: `std::`, libc++ | D′: `std::`, libstdc++ | E: `bit_`, libc++ | E′: `bit_`, libstdc++ |
| :-- | --: | --: | --: | --: |
| `find` | 59,022 (58.9) | 47,990 (48.1) | 131 (0.13) | 113 (0.11) |
| `count` | 13,567 (1.48) | 64,835 (9.79) | 331 (0.036) | 699 (0.11) |
| `fill` | 21,092 (11.0) | 119,307 (61.7) | 72.7 (0.038) | 68.8 (0.036) |
| `copy` | 136,846 (58.5) | 137,913 (59.1) | 92.2 (0.039) | 91.0 (0.039) |
| `swap_ranges` | 238,994 (62.9) | 230,395 (59.9) | 156 (0.041) | 300 (0.078) |
| `rotate` | 165,946 (55.3) | 179,167 (72.6) | 652 (0.22) | 844 (0.34) |
| `equal` | 46,571 (22.5) | 92,962 (45.0) | 135 (0.065) | 132 (0.064) |

## Running it

The benchmark is `benchmark/src/sequence/hinnant.cpp`, with the claims at x86-64-v2 in `hinnant_2012.cpp`. Build both
in Release, with GCC against libstdc++ and with Clang against libc++, run each with JSON output, and render the tables:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.hinnant benchmark.sequence.hinnant_2012
build/benchmark/benchmark.sequence.hinnant_2012 --benchmark_repetitions=10 --benchmark_out=stdcxx-v2.json --benchmark_out_format=json
build/benchmark/benchmark.sequence.hinnant --benchmark_repetitions=10 --benchmark_out=stdcxx-v4.json --benchmark_out_format=json
# the same again with Clang and -DCMAKE_CXX_FLAGS=-stdlib=libc++, writing libcxx-v2.json and libcxx-v4.json
python3 tools/hinnant-table.py "GCC 15, libstdc++=stdcxx-v4.json" "Clang 22, libc++=libcxx-v4.json" \
        --claims stdcxx-v2.json stdcxx-v4.json libcxx-v2.json libcxx-v4.json
```

Run it on an idle machine: the tests take microseconds, and a build alongside them moves every number in the tables.
