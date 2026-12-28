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
| `find` | 870 | 1,023 | 53,817 | 800 | 41,651 | 119 |
| `count` | 5,615 | 26,885 | 72,465 | 590 | 54,887 | 540 |
| `fill` | 1,650 | 1,651 | 61.3 | 62.0 | 111,493 | 61.3 |
| `copy` | 2,212 | 2,208 | 162,064 | 77.6 | 117,798 | 80.7 |
| `swap_ranges` | 3,637 | 3,697 | 196,954 | 178,665 | 217,806 | 203 |
| `rotate` | 2,449 | 2,443 | 184,053 | 1,406 | 148,380 | 710 |
| `equal` | 1,765 | 26,536 | 104,041 | 111 | 78,828 | 121 |

#### Clang 22, libc++, ns

| Algorithm | `vector<unsigned char>` | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 1,022 | 838 | 225 | 232 | 52,028 | 140 |
| `count` | 7,860 | 6,934 | 288 | 283 | 11,596 | 287 |
| `fill` | 1,650 | 1,641 | 64.2 | 65.2 | 18,910 | 64.4 |
| `copy` | 2,204 | 2,218 | 86.5 | 80.2 | 119,893 | 89.9 |
| `swap_ranges` | 3,447 | 3,222 | 352 | 209,446 | 212,942 | 363 |
| `rotate` | 2,547 | 2,390 | 1,911 | 1,274 | 146,036 | 580 |
| `equal` | 1,772 | 1,824 | 423 | 110 | 82,708 | 122 |

#### Hinnant's claims, x86-64-v2, ns (ratio)

| Algorithm | A: libc++ `vector<unsigned char>` | A′: libstdc++ `vector<unsigned char>` | B: libc++ `vector<bool>` | C: libstdc++ `vector<bool>` | Hinnant 2012, B | Hinnant 2012, C |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 892 (1.0) | 845 (1.0) | 387 (0.43) | 64,128 (75.9) | 0.013 | 1.60 |
| `count` | 24,484 (1.0) | 21,298 (1.0) | 544 (0.022) | 83,882 (3.94) | 0.044 | 1.02 |
| `fill` | 1,706 (1.0) | 1,647 (1.0) | 62.9 (0.037) | 61.3 (0.037) | 0.40 | 38.0 |
| `copy` | 2,209 (1.0) | 2,197 (1.0) | 77.2 (0.035) | 173,784 (79.1) | 0.36 | 34.0 |
| `swap_ranges` | 3,208 (1.0) | 4,273 (1.0) | 311 (0.097) | 180,790 (42.3) | 0.065 | 4.00 |
| `rotate` | 2,760 (1.0) | 3,637 (1.0) | 1,977 (0.72) | 183,303 (50.4) | 0.59 | 17.9 |
| `equal` | 1,753 (1.0) | 1,830 (1.0) | 433 (0.25) | 118,771 (64.9) | 0.016 | 3.33 |

#### `bit_vector`, x86-64-v2, ns (ratio to A or A′)

| Algorithm | D: `std::`, libc++ | D′: `std::`, libstdc++ | E: `bit_`, libc++ | E′: `bit_`, libstdc++ |
| :-- | --: | --: | --: | --: |
| `find` | 50,024 (56.1) | 42,382 (50.1) | 182 (0.20) | 142 (0.17) |
| `count` | 49,655 (2.03) | 56,897 (2.67) | 420 (0.017) | 444 (0.021) |
| `fill` | 56,339 (33.0) | 109,953 (66.8) | 68.3 (0.040) | 61.2 (0.037) |
| `copy` | 123,476 (55.9) | 126,378 (57.5) | 82.2 (0.037) | 88.9 (0.040) |
| `swap_ranges` | 332,191 (103.5) | 203,030 (47.5) | 315 (0.098) | 424 (0.099) |
| `rotate` | 138,111 (50.0) | 159,024 (43.7) | 718 (0.26) | 1,151 (0.32) |
| `equal` | 102,093 (58.2) | 93,188 (50.9) | 114 (0.065) | 123 (0.067) |

#### Hinnant's claims, x86-64-v4, ns (ratio)

| Algorithm | A: libc++ `vector<unsigned char>` | A′: libstdc++ `vector<unsigned char>` | B: libc++ `vector<bool>` | C: libstdc++ `vector<bool>` | Hinnant 2012, B | Hinnant 2012, C |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 1,022 (1.0) | 870 (1.0) | 225 (0.22) | 53,817 (61.9) | 0.013 | 1.60 |
| `count` | 7,860 (1.0) | 5,615 (1.0) | 288 (0.037) | 72,465 (12.9) | 0.044 | 1.02 |
| `fill` | 1,650 (1.0) | 1,650 (1.0) | 64.2 (0.039) | 61.3 (0.037) | 0.40 | 38.0 |
| `copy` | 2,204 (1.0) | 2,212 (1.0) | 86.5 (0.039) | 162,064 (73.3) | 0.36 | 34.0 |
| `swap_ranges` | 3,447 (1.0) | 3,637 (1.0) | 352 (0.10) | 196,954 (54.2) | 0.065 | 4.00 |
| `rotate` | 2,547 (1.0) | 2,449 (1.0) | 1,911 (0.75) | 184,053 (75.2) | 0.59 | 17.9 |
| `equal` | 1,772 (1.0) | 1,765 (1.0) | 423 (0.24) | 104,041 (58.9) | 0.016 | 3.33 |

#### `bit_vector`, x86-64-v4, ns (ratio to A or A′)

| Algorithm | D: `std::`, libc++ | D′: `std::`, libstdc++ | E: `bit_`, libc++ | E′: `bit_`, libstdc++ |
| :-- | --: | --: | --: | --: |
| `find` | 52,028 (50.9) | 41,651 (47.9) | 140 (0.14) | 119 (0.14) |
| `count` | 11,596 (1.48) | 54,887 (9.77) | 287 (0.036) | 540 (0.096) |
| `fill` | 18,910 (11.5) | 111,493 (67.6) | 64.4 (0.039) | 61.3 (0.037) |
| `copy` | 119,893 (54.4) | 117,798 (53.3) | 89.9 (0.041) | 80.7 (0.036) |
| `swap_ranges` | 212,942 (61.8) | 217,806 (59.9) | 363 (0.11) | 203 (0.056) |
| `rotate` | 146,036 (57.3) | 148,380 (60.6) | 580 (0.23) | 710 (0.29) |
| `equal` | 82,708 (46.7) | 78,828 (44.7) | 122 (0.069) | 121 (0.069) |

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
