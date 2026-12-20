#!/usr/bin/env python3
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

"""Render benchmark.sequence.hinnant's JSON as the Markdown table doc/hinnant.md shows.

Each argument is LABEL=PATH, a toolchain's label and the JSON its run wrote with
--benchmark_format=json. Times are normalized to the byte-a-step vector<unsigned char> column, as Hinnant's were to his unpacked one, and
the median of the repetitions is taken where the run has them.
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

# A measured column by its benchmark name, or Hinnant's by its index into HINNANT, beside its match.
COLUMNS = [
    ("`vector<unsigned char>`, a byte a step", "bytes_scalar"),
    ("`vector<unsigned char>`", "bytes_std"),
    ("Boost `vector<bool>`", "unpacked_std"),
    ("`std::vector<bool>`", "vector_bool_std"),
    ("Boost `dynamic_bitset`", "dynamic_bitset_own"),
    ("`std::` on `bit_vector`", "bit_vector_std"),
    ("Hinnant 2012, `std::` on `bit_vector`", 0),
    ("`bit_` on `bit_vector`", "bit_vector_bit"),
    ("Hinnant 2012, `bit_` on `bit_vector`", 1),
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
        result[(algorithm, column)] = r["real_time"] * {"ns": 1e-3, "us": 1.0, "ms": 1e3}[r["time_unit"]]
    return result


def ratio(x: float) -> str:
    return f"{x:#.2g}" if x < 1 else f"{x:.2f}" if x < 10 else f"{x:.1f}"


def main() -> int:
    toolchains = [arg.split("=", 1) for arg in sys.argv[1:]]
    if not toolchains or any(len(t) != 2 for t in toolchains):
        print(__doc__, file=sys.stderr)
        return 2
    for label, path in toolchains:
        t = times(path)
        print(f"#### {label}\n")
        print("| Algorithm | " + COLUMNS[0][0] + ", µs | " + " | ".join(label for label, _ in COLUMNS[1:]) + " |")
        print("| :-- |" + " --: |" * len(COLUMNS))
        for a in ALGORITHMS:
            base = t[(a, COLUMNS[0][1])]
            cells = [f"`{a}`", f"{base:.1f}"]
            cells += [ratio(HINNANT[a][key] if isinstance(key, int) else t[(a, key)] / base) for _, key in COLUMNS[1:]]
            print("| " + " | ".join(cells) + " |")
        print()
    return 0


if __name__ == "__main__":
    sys.exit(main())
