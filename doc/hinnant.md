# Hinnant's benchmark

In [On `vector<bool>`](https://howardhinnant.github.io/onvectorbool.html) (2012), Howard Hinnant argued that a packed
sequence of bits is a fine data structure, and that what makes it fast or slow is whether the algorithms over it work
a word at a time. He timed seven algorithms three ways: over an unpacked sequence of `bool`, which he normalized to
1, and over a packed one with the algorithms adapted to it and without. This page runs his seven tests over this
library.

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
| unpacked | `boost::container::vector<bool>`, one `bool` a byte | `std::` |
| `bit_` algorithm | `xstd::bit_vector` | `xstd::bit_find` and the rest, in the classic shape his tests call |
| std algorithm on `bit_vector` | `xstd::bit_vector` | `std::`, a proxy at a time through its iterators |
| `std::vector<bool>` | `std::vector<bool>` | `std::`, as the standard library ships them |

Boost.Container does not specialize `vector<bool>`, so its `vector<bool>` is the unpacked sequence Hinnant had to
call hypothetical. The last column is what a user of the standard library has: libc++ adapts several of these
algorithms to `vector<bool>`'s words, following Hinnant's own work, and libstdc++ adapts fewer.

Each cell is the median time over ten repetitions divided by the unpacked column's, so below 1 is faster than the
unpacked sequence. Hinnant's two packed columns stand beside ours.

## Results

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
