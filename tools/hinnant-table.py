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
and against libc++, and renders Hinnant's two claims: their times, then their ratios beside his 2012 ones.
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

# The claims' columns by level: the unpacked bytes and the packed bools, each through the standard algorithms.
CLAIMS = {
    "x86-64-v2": ("bytes_x86_64_v2", "vector_bool_x86_64_v2"),
    "x86-64-v4": ("bytes_std", "vector_bool_std"),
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
    for level, (bytes_key, bools_key) in CLAIMS.items():
        columns = [(library, key, element) for key, element in ((bytes_key, "unsigned char"), (bools_key, "bool")) for library in LIBRARIES]
        table(
            f"Hinnant's claims, {level}, ns",
            [f"{library} `vector<{element}>`" for library, _, element in columns],
            [[nanoseconds(runs[(library, level)][(a, key)]) for library, key, _ in columns] for a in ALGORITHMS],
        )

    def packed_over_bytes(library: str, level: str, a: str) -> str:
        bytes_key, bools_key = CLAIMS[level]
        t = runs[(library, level)]
        return ratio(t[(a, bools_key)] / t[(a, bytes_key)])

    header = []
    for library, hinnant in zip(LIBRARIES, ("Hinnant 2012, generic", "Hinnant 2012, word-wise"), strict=True):
        header += [hinnant] + [f"{library}, {level}" for level in CLAIMS]
    rows = []
    for a in ALGORITHMS:
        cells = []
        for library, hinnant in zip(LIBRARIES, HINNANT[a], strict=True):
            cells += [ratio(hinnant)] + [packed_over_bytes(library, level, a) for level in CLAIMS]
        rows.append(cells)
    table("Hinnant's claims, `vector<bool>` over `vector<unsigned char>`", header, rows)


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
