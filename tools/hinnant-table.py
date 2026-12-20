#!/usr/bin/env python3
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

"""Render Hinnant's benchmark JSON as the Markdown tables doc/hinnant.md shows.

Each argument is LABEL=PATH,PATH: a toolchain's label, then the JSON that benchmark.sequence.hinnant_baseline and
benchmark.sequence.hinnant wrote with --benchmark_format=json, in either order. Each toolchain gets a table of median
times in nanoseconds. One whose label names libc++, whose vector<bool> carries Hinnant's word-wise algorithms, also
gets a second that sets his 2012 ratios beside today's, normalized to the baseline's column as his were.
"""

import json
import sys

ALGORITHMS = ["find", "count", "fill", "copy", "swap_ranges", "rotate", "equal"]

# Hinnant's 2012 ratios to his unpacked baseline: his bit_vector through generic algorithms, then word-wise ones.
HINNANT = {
    "find": (1.6, 0.013),
    "count": (1.02, 0.044),
    "fill": (38, 0.40),
    "copy": (34, 0.36),
    "swap_ranges": (4.0, 0.065),
    "rotate": (17.9, 0.59),
    "equal": (3.33, 0.016),
}

# The measured columns, each by its benchmark name.
COLUMNS = [
    ("`vector<unsigned char>`, x86-64", "bytes_x86_64"),
    ("`vector<unsigned char>`, native", "bytes_std"),
    ("Boost `vector<bool>`", "unpacked_std"),
    ("`std::vector<bool>`", "vector_bool_std"),
    ("Boost `dynamic_bitset`", "dynamic_bitset_own"),
    ("`std::` on `bit_vector`", "bit_vector_std"),
    ("`bit_` on `bit_vector`", "bit_vector_bit"),
]

# Hinnant's 2012 ratios beside today's: libc++'s vector<bool> carries his word-wise algorithms, and so measures them.
COMPARED = [
    ("Hinnant 2012, generic", 0),
    ("`std::` on `bit_vector`", "bit_vector_std"),
    ("Hinnant 2012, word-wise", 1),
    ("`std::vector<bool>`", "vector_bool_std"),
    ("`bit_` on `bit_vector`", "bit_vector_bit"),
]


def times(path: str) -> dict[tuple[str, str], float]:
    with open(path, encoding="utf-8") as f:
        runs = json.load(f)["benchmarks"]
    medians = [r for r in runs if r.get("aggregate_name") == "median"]
    chosen = medians or [r for r in runs if r.get("run_type", "iteration") == "iteration"]
    result = {}
    for r in chosen:
        name = r.get("run_name", r["name"])
        algorithm, column = name.removeprefix("bm_").removesuffix(">").split("<")
        result[(algorithm, column)] = r["real_time"] * {"ns": 1.0, "us": 1e3, "ms": 1e6}[r["time_unit"]]
    return result


def nanoseconds(x: float) -> str:
    return f"{x:,.0f}" if x >= 100 else f"{x:.1f}"


def ratio(x: float) -> str:
    return f"{x:#.2g}" if x < 1 else f"{x:.2f}" if x < 10 else f"{x:.1f}"


def row(cells: list[str]) -> str:
    return "| " + " | ".join(cells) + " |"


def main() -> int:
    toolchains = [arg.split("=", 1) for arg in sys.argv[1:]]
    if not toolchains or any(len(t) != 2 for t in toolchains):
        print(__doc__, file=sys.stderr)
        return 2
    for label, paths in toolchains:
        t = {k: v for path in paths.split(",") for k, v in times(path).items()}
        print(f"#### {label}, ns\n")
        print(row(["Algorithm"] + [name for name, _ in COLUMNS]))
        print("| :-- |" + " --: |" * len(COLUMNS))
        for a in ALGORITHMS:
            print(row([f"`{a}`"] + [nanoseconds(t[(a, key)]) for _, key in COLUMNS]))
        if "libc++" not in label:
            print()
            continue
        print(f"\n#### {label}, ratios to the first column\n")
        print(row(["Algorithm"] + [name for name, _ in COMPARED]))
        print("| :-- |" + " --: |" * len(COMPARED))
        for a in ALGORITHMS:
            base = t[(a, COLUMNS[0][1])]
            print(row([f"`{a}`"] + [ratio(HINNANT[a][key] if isinstance(key, int) else t[(a, key)] / base) for _, key in COMPARED]))
        print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
