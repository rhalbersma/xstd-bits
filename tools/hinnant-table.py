#!/usr/bin/env python3
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

"""Render Hinnant's benchmark JSON as the Markdown tables doc/hinnant.md shows.

usage: hinnant-table.py LABEL=PATH... [--claims STDCXX_V2 STDCXX_V4 LIBCXX_V2 LIBCXX_V4]

Each LABEL=PATH is a toolchain's label and the JSON that benchmark.sequence.hinnant wrote with
--benchmark_format=json, rendered as a table of median times in nanoseconds. --claims takes the JSON of
benchmark.sequence.hinnant_2012 (x86-64-v2) and of benchmark.sequence.hinnant (x86-64-v4), built against libstdc++
and against libc++, and renders Hinnant's two claims at each level: times, each packed one also as a ratio to its own
library's unpacked one, beside his 2012 ratios.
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

# The main tables' columns, each by its benchmark name.
COLUMNS = [
    ("`vector<unsigned char>`", "bytes_std"),
    ("Boost `vector<bool>`", "unpacked_std"),
    ("`std::vector<bool>`", "vector_bool_std"),
    ("Boost `dynamic_bitset`", "dynamic_bitset_own"),
    ("`std::` on `bit_vector`", "bit_vector_std"),
    ("`bit_` on `bit_vector`", "bit_vector_bit"),
]

# The claims' columns by level: bytes and vector<bool> through the standard algorithms, bit_vector through both.
CLAIMS = {
    "x86-64-v2": ("bytes_x86_64_v2", "vector_bool_x86_64_v2", "bit_vector_std_x86_64_v2", "bit_vector_bit_x86_64_v2"),
    "x86-64-v4": ("bytes_std", "vector_bool_std", "bit_vector_std", "bit_vector_bit"),
}

LIBRARIES = ["libstdc++", "libc++"]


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


def table(title: str, header: list[str], rows: list[list[str]]) -> None:
    print(f"#### {title}\n")
    print("| " + " | ".join(["Algorithm", *header]) + " |")
    print("| :-- |" + " --: |" * len(header))
    for a, cells in zip(ALGORITHMS, rows, strict=True):
        print("| " + " | ".join([f"`{a}`", *cells]) + " |")
    print()


def claims(paths: list[str]) -> None:
    runs = dict(zip([(library, level) for library in LIBRARIES for level in CLAIMS], map(times, paths), strict=True))
    for level, (bytes_key, bools_key, std_key, bit_key) in CLAIMS.items():
        libstdcxx, libcxx = runs[("libstdc++", level)], runs[("libc++", level)]
        rows = []
        for a in ALGORITHMS:
            base, base_prime = libcxx[(a, bytes_key)], libstdcxx[(a, bytes_key)]
            packed, generic = libcxx[(a, bools_key)], libstdcxx[(a, bools_key)]
            rows.append([
                f"{nanoseconds(base)} (1.0)",
                f"{nanoseconds(base_prime)} (1.0)",
                f"{nanoseconds(packed)} ({ratio(packed / base)})",
                f"{nanoseconds(generic)} ({ratio(generic / base_prime)})",
                ratio(HINNANT[a][1]),
                ratio(HINNANT[a][0]),
            ])
        table(
            f"Hinnant's claims, {level}, ns (ratio)",
            ["A: libc++ `vector<unsigned char>`", "A′: libstdc++ `vector<unsigned char>`", "B: libc++ `vector<bool>`",
             "C: libstdc++ `vector<bool>`", "Hinnant 2012, B", "Hinnant 2012, C"],
            rows,
        )
        rows = []
        for a in ALGORITHMS:
            base, base_prime = libcxx[(a, bytes_key)], libstdcxx[(a, bytes_key)]
            cells = []
            for key in (std_key, bit_key):
                for run, unpacked in ((libcxx, base), (libstdcxx, base_prime)):
                    cells.append(f"{nanoseconds(run[(a, key)])} ({ratio(run[(a, key)] / unpacked)})")
            rows.append(cells)
        table(
            f"`bit_vector`, {level}, ns (ratio to A or A′)",
            ["D: `std::`, libc++", "D′: `std::`, libstdc++", "E: `bit_`, libc++", "E′: `bit_`, libstdc++"],
            rows,
        )


def main() -> int:
    args = sys.argv[1:]
    claim_paths: list[str] = []
    if "--claims" in args:
        i = args.index("--claims")
        claim_paths, args = args[i + 1 : i + 5], args[:i] + args[i + 5 :]
    toolchains = [arg.split("=", 1) for arg in args]
    if (not toolchains and not claim_paths) or any(len(t) != 2 for t in toolchains) or len(claim_paths) not in (0, 4):
        print(__doc__, file=sys.stderr)
        return 2
    for label, path in toolchains:
        t = times(path)
        table(f"{label}, ns", [name for name, _ in COLUMNS], [[nanoseconds(t[(a, key)]) for _, key in COLUMNS] for a in ALGORITHMS])
    if claim_paths:
        claims(claim_paths)
    return 0


if __name__ == "__main__":
    sys.exit(main())
