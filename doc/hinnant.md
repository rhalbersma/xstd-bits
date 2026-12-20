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

Each cell is the median time of one call, in nanoseconds, over ten repetitions. Every column is built by Clang, once
against libstdc++ and once against libc++, so that a difference between the two tables is the standard library's.

## Hinnant's claims

His tables make two claims: the generic standard algorithms pessimize a packed `vector<bool>`, and algorithms adapted
to its words exploit it. The first is libstdc++'s `vector<bool>` against its `vector<unsigned char>`, as libstdc++
runs the generic algorithms over it, `fill` alone excepted. The second is libc++'s, which carries his own word-wise
algorithms. He published ratios rather than times, so the claims' last table divides each `vector<bool>` by its own
library's `vector<unsigned char>`, as he divided by his unpacked one, and sets his 2012 ratios beside them.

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

Times for Clang with libstdc++ and with libc++, then Hinnant's claims. MSVC, with its own standard library, follows
from a CI run, as no Windows machine runs here.

#### Clang 22, libstdc++, ns

| Algorithm | `vector<unsigned char>` | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 864 | 1,314 | 96,549 | 349 | 39,566 | 167 |
| `count` | 8,898 | 7,337 | 123,460 | 494 | 12,191 | 285 |
| `fill` | 1,669 | 1,746 | 70.3 | 70.5 | 21,205 | 63.9 |
| `copy` | 2,239 | 2,213 | 199,221 | 83.9 | 127,478 | 85.2 |
| `swap_ranges` | 3,296 | 3,827 | 282,540 | 219,180 | 276,327 | 361 |
| `rotate` | 41,562 | 40,862 | 145,674 | 1,474 | 169,536 | 1,466 |
| `equal` | 1,969 | 37,351 | 165,226 | 112 | 78,641 | 112 |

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

#### Hinnant's claims, x86-64-v2, ns

| Algorithm | libstdc++ `vector<unsigned char>` | libc++ `vector<unsigned char>` | libstdc++ `vector<bool>` | libc++ `vector<bool>` |
| :-- | --: | --: | --: | --: |
| `find` | 855 | 1,096 | 71,990 | 305 |
| `count` | 24,705 | 26,905 | 123,852 | 449 |
| `fill` | 1,733 | 1,640 | 67.9 | 71.4 |
| `copy` | 2,167 | 2,232 | 167,559 | 81.0 |
| `swap_ranges` | 3,165 | 3,422 | 284,420 | 328 |
| `rotate` | 44,553 | 3,092 | 196,377 | 2,021 |
| `equal` | 2,113 | 1,787 | 163,665 | 323 |

#### Hinnant's claims, x86-64-v4, ns

| Algorithm | libstdc++ `vector<unsigned char>` | libc++ `vector<unsigned char>` | libstdc++ `vector<bool>` | libc++ `vector<bool>` |
| :-- | --: | --: | --: | --: |
| `find` | 864 | 830 | 96,549 | 257 |
| `count` | 8,898 | 7,796 | 123,460 | 304 |
| `fill` | 1,669 | 1,798 | 70.3 | 66.6 |
| `copy` | 2,239 | 2,197 | 199,221 | 89.9 |
| `swap_ranges` | 3,296 | 3,410 | 282,540 | 355 |
| `rotate` | 41,562 | 2,432 | 145,674 | 2,189 |
| `equal` | 1,969 | 2,156 | 165,226 | 331 |

#### Hinnant's claims, `vector<bool>` over `vector<unsigned char>`

| Algorithm | Hinnant 2012, generic | libstdc++, x86-64-v2 | libstdc++, x86-64-v4 | Hinnant 2012, word-wise | libc++, x86-64-v2 | libc++, x86-64-v4 |
| :-- | --: | --: | --: | --: | --: | --: |
| `find` | 1.60 | 84.2 | 111.7 | 0.013 | 0.28 | 0.31 |
| `count` | 1.02 | 5.01 | 13.9 | 0.044 | 0.017 | 0.039 |
| `fill` | 38.0 | 0.039 | 0.042 | 0.40 | 0.044 | 0.037 |
| `copy` | 34.0 | 77.3 | 89.0 | 0.36 | 0.036 | 0.041 |
| `swap_ranges` | 4.00 | 89.9 | 85.7 | 0.065 | 0.096 | 0.10 |
| `rotate` | 17.9 | 4.41 | 3.51 | 0.59 | 0.65 | 0.90 |
| `equal` | 3.33 | 77.5 | 83.9 | 0.016 | 0.18 | 0.15 |

## Running it

The benchmark is `benchmark/src/sequence/hinnant.cpp`, with the claims at x86-64-v2 in `hinnant_2012.cpp`. Build both
in Release, once against each standard library, run each with JSON output, and render the tables:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.hinnant benchmark.sequence.hinnant_2012
build/benchmark/benchmark.sequence.hinnant_2012 --benchmark_repetitions=10 --benchmark_out=stdcxx-v2.json --benchmark_out_format=json
build/benchmark/benchmark.sequence.hinnant --benchmark_repetitions=10 --benchmark_out=stdcxx-v4.json --benchmark_out_format=json
# the same again with -DCMAKE_CXX_FLAGS=-stdlib=libc++, writing libcxx-v2.json and libcxx-v4.json
python3 tools/hinnant-table.py "Clang 22, libstdc++=stdcxx-v4.json" "Clang 22, libc++=libcxx-v4.json" \
        --claims stdcxx-v2.json stdcxx-v4.json libcxx-v2.json libcxx-v4.json
```

Run it on an idle machine: the tests take microseconds, and a build alongside them moves every number in the tables.
