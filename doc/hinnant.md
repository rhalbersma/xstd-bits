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

#### GCC 15, libstdc++, ns

| Algorithm | `vector<unsigned char>` | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 911 | 1,059 | 57,123 | 1,463 | 47,927 | 169 |
| `count` | 5,643 | 28,231 | 75,886 | 591 | 58,749 | 612 |
| `fill` | 1,629 | 1,709 | 63.0 | 68.0 | 118,757 | 75.3 |
| `copy` | 2,211 | 2,232 | 192,154 | 82.2 | 118,745 | 85.5 |
| `swap_ranges` | 3,627 | 3,575 | 190,975 | 200,415 | 216,528 | 228 |
| `rotate` | 2,321 | 2,318 | 183,964 | 1,411 | 174,662 | 1,056 |
| `equal` | 1,967 | 30,191 | 138,839 | 179 | 94,449 | 142 |

#### Clang 22, libc++, ns

| Algorithm | `vector<unsigned char>` | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 830 | 846 | 257 | 274 | 60,434 | 130 |
| `count` | 7,796 | 6,976 | 304 | 303 | 12,080 | 281 |
| `fill` | 1,798 | 1,642 | 66.6 | 64.5 | 17,828 | 61.6 |
| `copy` | 2,197 | 2,266 | 89.9 | 90.2 | 120,136 | 86.6 |
| `swap_ranges` | 3,410 | 3,311 | 355 | 204,424 | 201,559 | 154 |
| `rotate` | 2,432 | 2,268 | 2,189 | 1,442 | 147,832 | 1,554 |
| `equal` | 2,156 | 1,784 | 331 | 125 | 94,340 | 116 |

#### Hinnant's claims, x86-64-v2, ns (ratio)

| Algorithm | A: libc++ `vector<unsigned char>` | A′: libstdc++ `vector<unsigned char>` | B: libc++ `vector<bool>` | C: libstdc++ `vector<bool>` | Hinnant 2012, B | Hinnant 2012, C |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 836 (1.0) | 860 (1.0) | 319 (0.38) | 92,669 (107.8) | 0.013 | 1.60 |
| `count` | 24,886 (1.0) | 17,496 (1.0) | 521 (0.021) | 76,946 (4.40) | 0.044 | 1.02 |
| `fill` | 1,654 (1.0) | 1,714 (1.0) | 63.9 (0.039) | 63.5 (0.037) | 0.40 | 38.0 |
| `copy` | 2,255 (1.0) | 2,132 (1.0) | 78.1 (0.035) | 160,971 (75.5) | 0.36 | 34.0 |
| `swap_ranges` | 3,347 (1.0) | 4,202 (1.0) | 302 (0.090) | 196,018 (46.6) | 0.065 | 4.00 |
| `rotate` | 2,722 (1.0) | 4,233 (1.0) | 2,487 (0.91) | 190,224 (44.9) | 0.59 | 17.9 |
| `equal` | 2,169 (1.0) | 1,753 (1.0) | 424 (0.20) | 114,346 (65.2) | 0.016 | 3.33 |

#### `bit_vector`, x86-64-v2, ns (ratio to A or A′)

| Algorithm | D: `std::`, libc++ | D′: `std::`, libstdc++ | E: `bit_`, libc++ | E′: `bit_`, libstdc++ |
| :-- | --: | --: | --: | --: |
| `find` | 50,201 (60.1) | 51,662 (60.1) | 208 (0.25) | 175 (0.20) |
| `count` | 55,811 (2.24) | 67,852 (3.88) | 412 (0.017) | 499 (0.029) |
| `fill` | 69,662 (42.1) | 144,913 (84.5) | 62.3 (0.038) | 68.9 (0.040) |
| `copy` | 138,951 (61.6) | 141,022 (66.1) | 90.2 (0.040) | 174 (0.081) |
| `swap_ranges` | 325,008 (97.1) | 249,466 (59.4) | 318 (0.095) | 543 (0.13) |
| `rotate` | 163,916 (60.2) | 150,652 (35.6) | 1,460 (0.54) | 2,412 (0.57) |
| `equal` | 104,245 (48.1) | 80,113 (45.7) | 123 (0.057) | 113 (0.064) |

#### Hinnant's claims, x86-64-v4, ns (ratio)

| Algorithm | A: libc++ `vector<unsigned char>` | A′: libstdc++ `vector<unsigned char>` | B: libc++ `vector<bool>` | C: libstdc++ `vector<bool>` | Hinnant 2012, B | Hinnant 2012, C |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 830 (1.0) | 911 (1.0) | 257 (0.31) | 57,123 (62.7) | 0.013 | 1.60 |
| `count` | 7,796 (1.0) | 5,643 (1.0) | 304 (0.039) | 75,886 (13.4) | 0.044 | 1.02 |
| `fill` | 1,798 (1.0) | 1,629 (1.0) | 66.6 (0.037) | 63.0 (0.039) | 0.40 | 38.0 |
| `copy` | 2,197 (1.0) | 2,211 (1.0) | 89.9 (0.041) | 192,154 (86.9) | 0.36 | 34.0 |
| `swap_ranges` | 3,410 (1.0) | 3,627 (1.0) | 355 (0.10) | 190,975 (52.6) | 0.065 | 4.00 |
| `rotate` | 2,432 (1.0) | 2,321 (1.0) | 2,189 (0.90) | 183,964 (79.3) | 0.59 | 17.9 |
| `equal` | 2,156 (1.0) | 1,967 (1.0) | 331 (0.15) | 138,839 (70.6) | 0.016 | 3.33 |

#### `bit_vector`, x86-64-v4, ns (ratio to A or A′)

| Algorithm | D: `std::`, libc++ | D′: `std::`, libstdc++ | E: `bit_`, libc++ | E′: `bit_`, libstdc++ |
| :-- | --: | --: | --: | --: |
| `find` | 60,434 (72.8) | 47,927 (52.6) | 130 (0.16) | 169 (0.19) |
| `count` | 12,080 (1.55) | 58,749 (10.4) | 281 (0.036) | 612 (0.11) |
| `fill` | 17,828 (9.92) | 118,757 (72.9) | 61.6 (0.034) | 75.3 (0.046) |
| `copy` | 120,136 (54.7) | 118,745 (53.7) | 86.6 (0.039) | 85.5 (0.039) |
| `swap_ranges` | 201,559 (59.1) | 216,528 (59.7) | 154 (0.045) | 228 (0.063) |
| `rotate` | 147,832 (60.8) | 174,662 (75.2) | 1,554 (0.64) | 1,056 (0.45) |
| `equal` | 94,340 (43.8) | 94,449 (48.0) | 116 (0.054) | 142 (0.072) |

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
