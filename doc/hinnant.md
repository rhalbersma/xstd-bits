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
| `vector<unsigned char>`, x86-64 | `std::vector<unsigned char>`, one byte a position | `std::`, built for plain x86-64, as described below |
| `vector<unsigned char>`, native | `std::vector<unsigned char>`, one byte a position | `std::`, built for the host, as every other column is |
| Boost `vector<bool>` | `boost::container::vector<bool>`, one `bool` a byte | `std::` |
| `std::vector<bool>` | `std::vector<bool>`, packed | `std::`, as the standard library ships them |
| Boost `dynamic_bitset` | `boost::dynamic_bitset<>`, packed | its own members, as translated below |
| `std::` on `bit_vector` | `xstd::bit_vector` | `std::`, a proxy at a time through its iterators |
| `bit_` on `bit_vector` | `xstd::bit_vector` | `xstd::bit_find` and the rest, in the classic shape his tests call |

The first three columns are unpacked. The first is Hinnant's baseline, the same standard algorithms over bytes run
on the kind of machine he timed in 2012, and the second runs them on the host, as a user builds the sequence today. Boost.Container, which does not specialize
`vector<bool>`, gives the same layout under the name Hinnant had to call hypothetical. `std::vector<bool>` is what a
user of the standard library has: libc++ adapts several of these algorithms to its words, following Hinnant's own
work, and libstdc++ adapts only `fill`. Boost.DynamicBitset is the packed alternative most users reach for, and its
word-wise operations are members rather than algorithms. The last two run the same packed container through the
standard algorithms and through this library's.

Each cell is the median time of one call, in nanoseconds, over ten repetitions.

Hinnant published ratios to his unpacked baseline rather than times, so a second table per toolchain divides ours by
the first column's, as he divided his, and sets his 2012 ratios beside them. His word-wise algorithms went into libc++,
so on Clang with libc++ the `std::vector<bool>` column is his own code measured today: his two 2012 columns, generic
and word-wise, stand beside their 2026 counterparts, `std::` on `bit_vector` and libc++'s `std::vector<bool>`, with
`bit_` on `bit_vector` last.

### x86-64

Hinnant timed a 2012 Core i5. The baseline stands in for it: the standard algorithms over `std::vector<unsigned char>`,
in an executable of its own, `benchmark.sequence.hinnant_baseline`, built with `-march=x86-64`, the SSE2 floor every
x86-64 processor has, rather than the host's `-march=native` that every other column is built with. The compiler
still vectorizes, sixteen bytes at a time, and `find`, `fill`, `copy` and `equal` still go through the C library's
`memchr`, `memset`, `memmove` and `memcmp`, which pick their own versions at run time. MSVC builds for x64 at that
floor by default, so its two columns differ only in what its standard library picks at run time.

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

Two tables per toolchain: GCC with libstdc++, Clang with libc++, and MSVC with its own standard library.

#### GCC 15, libstdc++, ns

| Algorithm | `vector<unsigned char>`, x86-64 | `vector<unsigned char>`, native | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: | --: |
| `find` | 1,317 | 859 | 2,488 | 78,026 | 1,176 | 45,086 | 145 |
| `count` | 28,416 | 42,753 | 33,520 | 94,626 | 117 | 59,217 | 120 |
| `fill` | 1,841 | 1,639 | 1,631 | 61.6 | 70.2 | 105,128 | 63.1 |
| `copy` | 2,319 | 2,213 | 2,212 | 157,761 | 79.7 | 124,013 | 80.0 |
| `swap_ranges` | 5,385 | 3,285 | 3,231 | 200,743 | 185,658 | 199,944 | 309 |
| `rotate` | 4,844 | 2,885 | 2,286 | 189,222 | 1,263 | 180,126 | 1,267 |
| `equal` | 1,968 | 1,924 | 26,568 | 106,199 | 131 | 81,226 | 110 |

#### GCC 15, libstdc++, ratios to the first column

| Algorithm | Hinnant 2012, generic | `std::` on `bit_vector` | Hinnant 2012, word-wise | `std::vector<bool>` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: |
| `find` | 1.60 | 34.2 | 0.013 | 59.2 | 0.11 |
| `count` | 1.02 | 2.08 | 0.044 | 3.33 | 0.0042 |
| `fill` | 38.0 | 57.1 | 0.40 | 0.033 | 0.034 |
| `copy` | 34.0 | 53.5 | 0.36 | 68.0 | 0.034 |
| `swap_ranges` | 4.00 | 37.1 | 0.065 | 37.3 | 0.057 |
| `rotate` | 17.9 | 37.2 | 0.59 | 39.1 | 0.26 |
| `equal` | 3.33 | 41.3 | 0.016 | 54.0 | 0.056 |

#### Clang 22, libc++, ns

| Algorithm | `vector<unsigned char>`, x86-64 | `vector<unsigned char>`, native | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: | --: | --: |
| `find` | 869 | 969 | 1,162 | 312 | 219 | 50,618 | 132 |
| `count` | 42,980 | 7,951 | 7,768 | 118 | 114 | 11,665 | 104 |
| `fill` | 1,734 | 1,641 | 1,681 | 77.6 | 80.1 | 27,528 | 69.3 |
| `copy` | 2,191 | 2,739 | 2,203 | 82.0 | 85.0 | 114,983 | 99.3 |
| `swap_ranges` | 3,294 | 3,318 | 3,910 | 380 | 265,034 | 215,035 | 199 |
| `rotate` | 2,779 | 2,303 | 2,490 | 2,080 | 1,274 | 142,422 | 1,033 |
| `equal` | 1,824 | 1,765 | 1,761 | 323 | 109 | 86,021 | 151 |

#### Clang 22, libc++, ratios to the first column

| Algorithm | Hinnant 2012, generic | `std::` on `bit_vector` | Hinnant 2012, word-wise | `std::vector<bool>` | `bit_` on `bit_vector` |
| :-- | --: | --: | --: | --: | --: |
| `find` | 1.60 | 58.2 | 0.013 | 0.36 | 0.15 |
| `count` | 1.02 | 0.27 | 0.044 | 0.0027 | 0.0024 |
| `fill` | 38.0 | 15.9 | 0.40 | 0.045 | 0.040 |
| `copy` | 34.0 | 52.5 | 0.36 | 0.037 | 0.045 |
| `swap_ranges` | 4.00 | 65.3 | 0.065 | 0.12 | 0.061 |
| `rotate` | 17.9 | 51.2 | 0.59 | 0.75 | 0.37 |
| `equal` | 3.33 | 47.2 | 0.016 | 0.18 | 0.083 |

MSVC follows from a CI run, as no Windows machine runs here.

## Running it

The benchmark is `benchmark/src/sequence/hinnant.cpp`, with its baseline in `hinnant_baseline.cpp`. Build both in
Release, run each with JSON output, and render the table from the two:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.hinnant benchmark.sequence.hinnant_baseline
build/benchmark/benchmark.sequence.hinnant_baseline --benchmark_repetitions=10 --benchmark_out=baseline.json --benchmark_out_format=json
build/benchmark/benchmark.sequence.hinnant --benchmark_repetitions=10 --benchmark_out=hinnant.json --benchmark_out_format=json
python3 tools/hinnant-table.py "GCC 15, libstdc++=baseline.json,hinnant.json"
```

Run it on an idle machine: the tests take microseconds, and a build alongside them moves every number in the tables.
