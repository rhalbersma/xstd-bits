#!/usr/bin/env bash
#          Copyright Rein Halbersma 2014-2026.
# Distributed under the Boost Software License, Version 1.0.
#    (See accompanying file LICENSE_1_0.txt or copy at
#          http://www.boost.org/LICENSE_1_0.txt)

# Rendered by cpp-ci from .github/cpp-ci.toml: edit that, and run cpp-ci's stubs.py --write, rather than this file.
#
# Brings a fresh Ubuntu machine, such as a Claude Code cloud container, as close to the GitHub Actions runners as it
# gets, through cpp-ci's tools/setup-toolchain.sh at the pinned commit: every rung of the toolchain table with
# clang-tidy, libc++, GCC's 32-bit multilib, gcovr, actionlint and vcpkg, then this repository's hash-pinned
# requirements and Boost's container, dynamic_bitset, hash2, test, unordered from the release tarball into /usr/local,
# which tools/ci-local.sh builds against. --stable installs the stable rung alone, without Boost, for a CI job that
# builds there. It is idempotent.

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
case "${1:-}" in
        "") boost=(--boost container,dynamic_bitset,hash2,test,unordered) ;;
        --stable) boost=() ;;
        *) echo "usage: $0 [--stable]" >&2; exit 2 ;;
esac
cpp_ci="$("${root}/tools/cpp-ci.sh")"
exec "${cpp_ci}/tools/setup-toolchain.sh" "$@" \
        --requirements "${root}/tools/clang-format-requirements.txt" \
        --requirements "${root}/tools/cmake-requirements.txt" \
        --requirements "${root}/tools/filecheck-requirements.txt" \
        --apt librange-v3-dev,libbenchmark-dev \
        "${boost[@]}"
