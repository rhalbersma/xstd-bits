#!/usr/bin/env python3
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

"""Render the sweep benchmarks' JSON as the Markdown tables doc/sweep.md shows.

usage: sweep-table.py LABEL=PATH... [--behind | --operators]

Each LABEL=PATH is a toolchain's label and a JSON file that a benchmark.sequence.sweep_* wrote with
--benchmark_format=json; a label may take several files. A cell is the fastest rival's time over the bit_ form's, the
worse of the two offsets timed, so above 1 the bit_ form is ahead. --behind lists each timing where it trails the
fastest rival by more than a tenth and more than 0.7 ns. --operators renders sweep_operators' output instead, in ns.
"""

import json
import sys
from collections import defaultdict

OURS = {"bit_vector_bit", "bit_set_bit"}
UNITS = {"ns": 1.0, "us": 1e3, "ms": 1e6}

Row = tuple[str, int, int]
Times = dict[str, dict[Row, dict[str, float]]]


def read(args: list[str]) -> Times:
    """The fastest repetition of each column, by toolchain and by (algorithm, width, offset)."""
    times: Times = defaultdict(lambda: defaultdict(dict))
    for arg in args:
        label, path = arg.split("=", 1)
        with open(path, encoding="utf-8") as f:
            runs = json.load(f)["benchmarks"]
        for r in runs:
            if r.get("run_type", "iteration") != "iteration":
                continue
            algorithm, column, width, offset = r["name"].split("/")[:4]
            cell = times[label][(algorithm, int(width), int(offset))]
            cell[column] = min(cell.get(column, float("inf")), r["real_time"] * UNITS[r["time_unit"]])
    return times


def versus(cell: dict[str, float]) -> tuple[float, str, float] | None:
    """The bit_ form's time, its fastest rival's name and time, or nothing where either is missing."""
    ours = [t for c, t in cell.items() if c in OURS]
    rivals = [(t, c) for c, t in cell.items() if c not in OURS]
    if not ours or not rivals:
        return None
    best, name = min(rivals)
    return min(ours), name, best


def ratio(x: float) -> str:
    return f"{x:,.0f}×" if x >= 10 else f"{x:.1f}×"


def table(times: Times, fixed: bool) -> None:
    rows = {r for cells in times.values() for r in cells if r[0].endswith("_fixed") == fixed}
    widths = sorted({r[1] for r in rows})
    header = [f"{label}, {width:,}" for label in times for width in widths]
    print("| Algorithm | " + " | ".join(header) + " |")
    print("| :-- |" + " --: |" * len(header))
    for algorithm in sorted({r[0] for r in rows}):
        line = []
        for cells in times.values():
            for width in widths:
                found = [versus(cells[r]) for r in cells if r[:2] == (algorithm, width)]
                gains = [v[2] / v[0] for v in found if v]
                line.append(ratio(min(gains)) if gains else "")
        if any(line):
            print(f"| `bit_{algorithm.removesuffix('_fixed')}` | " + " | ".join(line) + " |")
    print()


def behind(times: Times) -> None:
    won = lost = 0
    for label, cells in times.items():
        for (algorithm, width, offset), cell in sorted(cells.items()):
            v = versus(cell)
            if v is None:
                continue
            ours, name, best = v
            if ours > 1.1 * best and ours - best > 0.7:
                lost += 1
                print(f"{label:10} {algorithm:34} {width:>7}+{offset} {ours:12.1f} ns  {name:15} {best:12.1f} ns {ours / best:5.1f}x")
            else:
                won += 1
    print(f"{won} timings first or tied, {lost} behind")


def operators(args: list[str]) -> None:
    """Each type's nanoseconds by width: the slowest of |=, &= and ^=, each the fastest of its repetitions."""
    fastest: dict[tuple[str, str, str, str], float] = {}
    for arg in args:
        label, path = arg.split("=", 1)
        with open(path, encoding="utf-8") as f:
            runs = json.load(f)["benchmarks"]
        for r in runs:
            if r.get("run_type", "iteration") != "iteration":
                continue
            name, column, widths = r["name"].split("/")
            key = (label, name, column, widths)
            fastest[key] = min(fastest.get(key, float("inf")), r["real_time"] * UNITS[r["time_unit"]])
    cells: dict[tuple[str, bool, str, str], float] = {}
    for (label, name, column, widths), t in fastest.items():
        if "," not in widths:
            cell = (label, name.endswith("+count"), widths, column)
            cells[cell] = max(cells.get(cell, 0.0), t)
    labels = list(dict.fromkeys(c[0] for c in cells))
    rows = sorted({(c[1], int(c[2])) for c in cells})
    for title, columns in (("Any width", ("bit_set", "bit_valarray", "dynamic_bitset")), ("Fixed width", ("bit_fixed_set", "bitset"))):
        print(f"#### {title}\n")
        print("| Bits | " + " | ".join(f"{label}, `{c}`" for label in labels for c in columns) + " |")
        print("| :-- |" + " --: |" * (len(labels) * len(columns)))
        for counted, width in rows:
            found = [cells.get((label, counted, str(width), c)) for label in labels for c in columns]
            if any(t is not None for t in found):
                line = " | ".join("" if t is None else f"{t:,.1f}" for t in found)
                print(f"| {width:,}{' and the count' if counted else ''} | {line} |")
        print()


def main() -> int:
    args = sys.argv[1:]
    listing = "--behind" in args
    assignments = "--operators" in args
    args = [a for a in args if a not in ("--behind", "--operators")]
    if not args or any("=" not in a for a in args):
        print(__doc__, file=sys.stderr)
        return 2
    if assignments:
        operators(args)
        return 0
    times = read(args)
    if listing:
        behind(times)
        return 0
    print("#### Any width\n")
    table(times, fixed=False)
    print("#### `bit_array` beside `std::array<unsigned char, N>`\n")
    table(times, fixed=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
