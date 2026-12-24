# Every algorithm, timed

[Hinnant's benchmark](hinnant.md) times seven algorithms. This page times all 101 `bit_` algorithms, each against the
fastest other way to do the same work, and shows where this library is ahead and where it is not.

## What is timed

Each `bit_` algorithm runs over an `xstd::bit_vector`, or a `bit_set` for the set operations, beside its rivals:

| Rival | Algorithms |
| :-- | :-- |
| `std::vector<unsigned char>`, one byte a position | `std::ranges::` |
| `std::vector<bool>`, packed | `std::ranges::`, as the standard library ships them |
| `xstd::bit_vector` | `std::ranges::`, a proxy at a time through its iterators |
| `boost::dynamic_bitset<>`, packed | its own member, where it has one that does the same work |

Each runs over 64, 1,000 and 100,000 positions, from the start of a block and from three bits into one, under GCC with
libstdc++ and under Clang with libc++. The last tables time an `xstd::bit_array` of 64 and 128 bits beside a
`std::array<unsigned char, N>` of the same length, whose width the compiler knows.

A cell is the fastest rival's time divided by the `bit_` form's, for the worse of the two starting positions: `12×`
runs twelve times as fast as the best alternative, and `0.8×` takes a quarter longer. The rival is chosen anew for each
cell, so a column is a harder test than any one container sets.

## Where it is behind

- **A few nanoseconds at 64 bits.** A `bit_vector` learns its length and its first bit's offset at run time, and masks
  the blocks at either end. Over one block of 64 that costs more than a byte loop, and over 1,000 bits it still shows
  in the algorithms that take 10 to 30 ns. A `bit_array` knows both when it is compiled and pays neither.
- **The set operations.** A `bit_set` stores its count, so `size()` takes no time, and each operation ends by counting
  the bits it wrote. `dynamic_bitset` does not count until it is asked.
- **A function that costs nothing.** `for_each` hands every bool to a function, and `generate` takes every bool from
  one. Where that function only adds to a sum or a counter, the compiler vectorizes it over bytes, while bits must
  first be shifted out of a block or into one. With a function that does any work, such as the xorshift timed as
  `generate`, the two tie; `for_each` sums its bools, and `generate_counter` counts by threes.
- **`push_heap`.** It reads one position and mostly stops there, and reading a bit takes a shift and a mask.

## The results

<!-- tables from tools/sweep-table.py go here -->

## Running it

The benchmarks are the four `benchmark/src/sequence/sweep_*.cpp`, built with `-march=broadwell`. Build them in Release,
with GCC against libstdc++ and with Clang against libc++, run each with JSON output, and render the tables:

```sh
cmake --preset ... -DCMAKE_BUILD_TYPE=Release -DXSTD_BITS_BUILD_BENCHMARKS=ON
cmake --build build --target benchmark.sequence.sweep_{nonmodifying,modifying,sorting,sets}
for family in nonmodifying modifying sorting sets; do
        build/benchmark/benchmark.sequence.sweep_$family --benchmark_repetitions=3 --benchmark_out=gcc-$family.json --benchmark_out_format=json
done
# the same again with Clang and -DCMAKE_CXX_FLAGS=-stdlib=libc++, writing clang-*.json
python3 tools/sweep-table.py GCC=gcc-{nonmodifying,modifying,sorting,sets}.json \
        Clang=clang-{nonmodifying,modifying,sorting,sets}.json
```

`--behind` lists each timing that trails its fastest rival instead. Run it on an idle machine: most of these tests take
nanoseconds, and a build alongside them moves every number in the tables.
