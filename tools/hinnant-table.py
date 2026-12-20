#!/usr/bin/env python3
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

"""Render benchmark.sequence.hinnant's JSON as the Markdown table doc/hinnant.md shows.

Each argument is LABEL=PATH, a toolchain's label and the JSON its run wrote with
--benchmark_format=json. Times are normalized to the vector<unsigned char> column, as Hinnant's were to his unpacked one, and
the median of the repetitions is taken where the run has them.
"""

import json
import sys

ALGORITHMS = ["find", "count", "fill", "copy", "swap_ranges", "rotate", "equal"]
COLUMNS = ["bytes_std", "unpacked_std", "vector_bool_std", "dynamic_bitset_own", "bit_vector_std", "bit_vector_bit"]

# Hinnant's 2012 ratios: a word at a time, then a bit at a time, against his unpacked baseline.
HINNANT = {
    "find": (0.013, 1.6),
    "count": (0.044, 1.02),
    "fill": (0.40, 38),
    "copy": (0.36, 34),
    "swap_ranges": (0.065, 4.0),
    "rotate": (0.59, 17.9),
    "equal": (0.016, 3.33),
}


def times(path: str) -> dict[tuple[str, str], float]:
    with open(path, encoding="utf-8") as f:
        runs = json.load(f)["benchmarks"]
    medians = [r for r in runs if r.get("aggregate_name") == "median"]
    chosen = medians or [r for r in runs if r.get("run_type", "iteration") == "iteration"]
    result = {}
    for r in chosen:
        name = r.get("run_name", r["name"])
        algorithm, column = name.removeprefix("bm_").removesuffix(">").split("<")
        result[(algorithm, column)] = r["real_time"] * {"ns": 1e-3, "us": 1.0, "ms": 1e3}[r["time_unit"]]
    return result


def ratio(x: float) -> str:
    return f"{x:.3f}" if x < 1 else f"{x:.2f}" if x < 10 else f"{x:.1f}"


def main() -> int:
    toolchains = [arg.split("=", 1) for arg in sys.argv[1:]]
    if not toolchains or any(len(t) != 2 for t in toolchains):
        print(__doc__, file=sys.stderr)
        return 2
    for label, path in toolchains:
        t = times(path)
        print(f"#### {label}\n")
        print("| Algorithm | `vector<unsigned char>`, µs | Boost `vector<bool>` | `std::vector<bool>` | Boost `dynamic_bitset` | `std::` on `bit_vector` | `bit_` on `bit_vector` | Hinnant 2012, word | Hinnant 2012, bit |")
        print("| :-- | --: | --: | --: | --: | --: | --: | --: | --: |")
        for a in ALGORITHMS:
            base = t[(a, COLUMNS[0])]
            cells = [f"`{a}`", f"{base:.1f}"] + [ratio(t[(a, c)] / base) for c in COLUMNS[1:]]
            cells += [ratio(h) for h in HINNANT[a]]
            print("| " + " | ".join(cells) + " |")
        print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
