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
| `vector<unsigned char>`, a byte a step | `std::vector<unsigned char>`, one byte a position | loops kept to one position a step, as described below |
| `vector<unsigned char>` | `std::vector<unsigned char>`, one byte a position | `std::` |
| Boost `vector<bool>` | `boost::container::vector<bool>`, one `bool` a byte | `std::` |
| `std::vector<bool>` | `std::vector<bool>`, packed | `std::`, as the standard library ships them |
| Boost `dynamic_bitset` | `boost::dynamic_bitset<>`, packed | its own members, as translated below |
| `std::` on `bit_vector` | `xstd::bit_vector` | `std::`, a proxy at a time through its iterators |
| `bit_` on `bit_vector` | `xstd::bit_vector` | `xstd::bit_find` and the rest, in the classic shape his tests call |

The first three columns are unpacked. The first is Hinnant's baseline: what a non-specialized sequence costs when
every algorithm steps one position at a time. The standard algorithms no longer step that way over bytes: the
libraries hand the work to vectorized routines such as `memchr` and `memmove`, or the compiler vectorizes the loop,
and the second column measures that, as a user writes the sequence today. Boost.Container, which does not specialize
`vector<bool>`, gives the same layout under the name Hinnant had to call hypothetical. `std::vector<bool>` is what a
user of the standard library has: libc++ adapts several of these algorithms to its words, following Hinnant's own
work, and libstdc++ adapts only `fill`. Boost.DynamicBitset is the packed alternative most users reach for, and its
word-wise operations are members rather than algorithms. The last two run the same packed container through the
standard algorithms and through this library's.

Each cell is the median time over ten repetitions divided by the first column's, so below 1 is faster than an
unpacked sequence a position at a time, the baseline Hinnant normalized to. His two packed columns stand beside the
two of ours that match them: his `bit_vector<>` through generic algorithms beside `std::` on `bit_vector`, and through
word-wise ones beside `bit_` on `bit_vector`.

### A byte a step

The baseline's loops are written out over indices, one per algorithm, and each compiler is told to leave them scalar:
no vectorizing, and no turning a loop into `memchr`, `memset`, `memmove` or `memcmp`. `rotate` is three reversals,
the rotation a generic algorithm performs without a buffer.

| Compiler | Kept scalar by |
| :-- | :-- |
| GCC | `optimize("no-tree-vectorize", "no-tree-loop-distribute-patterns")` on each function, `#pragma GCC novector` on each loop |
| Clang | `no_builtin` on each function, `#pragma clang loop vectorize(disable) interleave(disable)` on each loop |
| MSVC | `#pragma loop(no_vector)` on each loop |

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

One table per toolchain: GCC with libstdc++, Clang with libc++, and MSVC with its own standard library.

RESULTS

## Running it

The benchmark is `benchmark/src/sequence/hinnant.cpp`. Build it in Release, run it with JSON output, and render the
table:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.hinnant
build/benchmark/benchmark.sequence.hinnant --benchmark_repetitions=10 --benchmark_out=hinnant.json --benchmark_out_format=json
python3 tools/hinnant-table.py "GCC 15, libstdc++=hinnant.json"
```

Run it on an idle machine: the tests take microseconds, and a build alongside them moves every ratio.
